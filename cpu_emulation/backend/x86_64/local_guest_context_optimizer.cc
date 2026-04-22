/*
 * Copyright (C) 2023 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "berberis/backend/x86_64/local_guest_context_optimizer.h"

#include <bitset>
#include <cstddef>
#include <limits>
#include <optional>
#include <utility>
#include <variant>

#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/backend/x86_64/machine_ir_opt.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/arena_vector.h"

namespace berberis::x86_64 {

using OffsetCounterMap = ArenaVector<std::pair<size_t, int>>;

void LocalGuestContextOptimizer::UnmapOlderThan(size_t pos, RegType reg_type_to_unmap) {
  MemRegUsageMap& mem_reg_map = context_map_.mem_reg_map;
  RegLifetimeCounter& reg_counter = context_map_.reg_counter;
  for (auto& mapping : mem_reg_map) {
    if (!mapping.has_value()) {
      continue;
    }
    auto reg_usage = mapping.value();
    // Ignore immediates.
    if (std::holds_alternative<uint64_t>(reg_usage.value)) {
      continue;
    } else if (std::holds_alternative<PredecessorReg>(reg_usage.value)) {
      mapping = std::nullopt;
      continue;
    }

    MachineReg mapped_reg = std::get<MachineReg>(reg_usage.value);
    const auto& mapped_lifetime = reg_counter.GetLifetimeAt(mapped_reg);
    if (mapped_lifetime.reg_type != reg_type_to_unmap) {
      continue;
    }

    if (mapped_lifetime.end_pos <= pos) {
      mapping = std::nullopt;
    }
  }
}

void LocalGuestContextOptimizer::RemoveLocalGuestContextAccesses() {
  MachineBasicBlockList nonloop_nodes(machine_ir_->arena());
  // We need reverse post order for global guest context optimization.
  ReorderBasicBlocksInReversePostOrder(machine_ir_);
  nonloop_nodes = FindNonloopNodes(machine_ir_);

  PopulateOffsetsUsed(nonloop_nodes);

  for (auto* bb : machine_ir_->bb_list()) {
    MemRegUsageMap& mem_reg_map = context_map_.mem_reg_map;
    std::fill(mem_reg_map.begin(), mem_reg_map.end(), std::nullopt);
    InitMemRegMapFromPreds(bb);
    RegLifetimeCounter& reg_counter = context_map_.reg_counter;
    reg_counter.Count(bb);

    size_t pos = 0;
    for (auto insn_it = bb->insn_list().begin(); insn_it != bb->insn_list().end();
         insn_it++, pos++) {
      // If the register pressure at the current instruction is too big, then cancel
      // active mappings with lifetimes which end before current instruction.
      if (reg_counter.RegCountAt(pos, RegType::kGeneral) >= params_.general_reg_limit) {
        UnmapOlderThan(pos, RegType::kGeneral);
      }
      if (reg_counter.RegCountAt(pos, RegType::kXmm) >= params_.simd_reg_limit) {
        UnmapOlderThan(pos, RegType::kXmm);
      }

      if (machine_ir_->IsCPUStateGet(*insn_it) || machine_ir_->IsCPUStatePut(*insn_it)) {
        auto* insn = AsMachineInsnX86_64(*insn_it);

        if (machine_ir_->IsCPUStatePut(insn)) {
          // Replacing PUT doesn't prolong the lifetime of its argument. It will
          // only be prolonged if we optimize next GET.
          ReplacePutAndUpdateMap(bb, insn_it);
        } else if (machine_ir_->IsCPUStateGet(insn)) {
          std::optional<MachineReg> src_reg_opt = ReplaceGetAndUpdateMap(bb, insn_it);
          if (!src_reg_opt.has_value()) {
            continue;
          }

          // If GET replacement is successful, it means there was an allowed
          // active mapping, the lifetime for which is now prolonged, which
          // we need to reflect in reg_lifetimes_counter_.
          auto src_reg = src_reg_opt.value();
          const auto& lifetime = reg_counter.GetLifetimeAt(src_reg);
          if (lifetime.reg_type == RegType::kUnknown) {
            continue;
          }
          UpdateRegLastUse(src_reg, pos + 1, AsMachineInsnX86_64(insn)->disp());
        }
      }
    }

    PrepareGlobalMappingsForSuccessors(bb);
  }
}

bool LocalGuestContextOptimizer::EligibleForGlobalOpt(const MachineBasicBlockList& nonloop_nodes,
                                                      MachineBasicBlock* bb) {
  if (!Contains(nonloop_nodes, bb)) {
    return false;
  }
  for (auto in_edge : bb->in_edges()) {
    MachineBasicBlock* pred = in_edge->src();
    if (!Contains(nonloop_nodes, pred)) {
      return false;
    }
  }
  return true;
}

LocalGuestContextOptimizer::DispRegMapping* LocalGuestContextOptimizer::FindGlobalMappingWithOffset(
    MachineBasicBlock* bb,
    uint32_t offset) {
  auto& pred_mappings = global_mappings_.at(bb->id());
  for (auto& m : pred_mappings) {
    if (m.disp == offset) {
      return &m;
    }
  }
  return nullptr;
}

void LocalGuestContextOptimizer::InitMemRegMapFromPreds(MachineBasicBlock* bb) {
  MemRegUsageMap& mem_reg_map = context_map_.mem_reg_map;
  if (bb->in_edges().size() == 1) {
    auto* pred_bb = bb->in_edges().front()->src();
    for (const auto& m : global_mappings_.at(pred_bb->id())) {
      if (std::holds_alternative<uint64_t>(m.value)) {
        mem_reg_map.at(m.disp) =
            MappedRegUsage{.value = std::get<uint64_t>(m.value), .last_store = std::nullopt};
      } else {
        CHECK(std::holds_alternative<MachineReg>(m.value) ||
              std::holds_alternative<PredecessorReg>(m.value));
        // MachineReg is converted to predecessor reg here so we know that we need to
        // add it to live_in/out later if we use it.
        mem_reg_map.at(m.disp) =
            MappedRegUsage{.value = PredecessorReg{}, .last_store = std::nullopt};
      }
    }
  } else if (bb->in_edges().size() > 1) {
    std::bitset<sizeof(CPUState)> offsets_with_mappings;
    for (auto* edge : bb->in_edges()) {
      for (const auto& m : global_mappings_.at(edge->src()->id())) {
        offsets_with_mappings.set(m.disp);
      }
    }
    std::bitset<sizeof(CPUState)> offsets_used_bitset;
    for (const auto& [_, offset] : offsets_used_.at(bb->id())) {
      offsets_used_bitset.set(offset);
    }
    offsets_with_mappings &= offsets_used_bitset;

    for (size_t i = 0; i < offsets_with_mappings.size(); i++) {
      if (offsets_with_mappings.test(i)) {
        mem_reg_map.at(i) = MappedRegUsage{.value = PredecessorReg{}, .last_store = std::nullopt};
      }
    }
  }
}

void LocalGuestContextOptimizer::AddOffsetIfNotIgnored(
    std::bitset<sizeof(CPUState)>& ignored,
    ArenaVector<std::pair<uint32_t, uint16_t>>& offsets,
    size_t& gen_regs_added,
    size_t& simd_regs_added,
    size_t pos,
    uint32_t disp) {
  CHECK_LT(disp, ignored.size());
  if (ignored[disp]) {
    return;
  }
  ignored.set(disp);

  if (IsSimdOffset(disp)) {
    if (simd_regs_added < params_.simd_reg_limit) {
      offsets.push_back({pos, disp});
      ++simd_regs_added;
    }
  } else if (gen_regs_added < params_.general_reg_limit) {
    offsets.push_back({pos, disp});
    ++gen_regs_added;
  }
}

void LocalGuestContextOptimizer::PopulateOffsetsUsed(const MachineBasicBlockList& nonloop_nodes) {
  CHECK(machine_ir_->bb_order() == MachineIR::BasicBlockOrder::kReversePostOrder);

  for (auto it = machine_ir_->bb_list().rbegin(); it != machine_ir_->bb_list().rend(); it++) {
    MachineBasicBlock* bb = *it;
    if (!EligibleForGlobalOpt(nonloop_nodes, bb)) {
      continue;
    }

    auto& offsets = offsets_used_.at(bb->id());
    size_t gen_regs_added = 0;
    size_t simd_regs_added = 0;

    size_t pos = 0;
    // Keep track of registers we PUT to and those we have already seen as they should be ignored.
    std::bitset<sizeof(CPUState)> ignored;
    for (auto* insn : bb->insn_list()) {
      if (machine_ir_->IsCPUStatePut(insn)) {
        ignored.set(AsMachineInsnX86_64(insn)->disp());
      } else if (machine_ir_->IsCPUStateGet(insn)) {
        auto disp = AsMachineInsnX86_64(insn)->disp();
        AddOffsetIfNotIgnored(ignored, offsets, gen_regs_added, simd_regs_added, pos, disp);
      }
      ++pos;
    }

    // Add offsets from successors.
    if (bb->out_edges().size() == 1) {
      for (const auto& [succ_pos, succ_offset] :
           offsets_used_.at(bb->out_edges().front()->dst()->id())) {
        AddOffsetIfNotIgnored(
            ignored, offsets, gen_regs_added, simd_regs_added, pos + succ_pos, succ_offset);
      }
    } else if (bb->out_edges().size() == 2) {
      auto edge_it = bb->out_edges().begin();
      auto& offsets_used_left = offsets_used_.at((*edge_it++)->dst()->id());
      auto& offsets_used_right = offsets_used_.at((*edge_it)->dst()->id());

      auto it_left = offsets_used_left.begin();
      auto it_right = offsets_used_right.begin();

      // Add offsets ordered by position.
      while (it_left != offsets_used_left.end() || it_right != offsets_used_right.end()) {
        int32_t left_pos, left_offset, right_pos, right_offset;
        left_pos = left_offset = right_pos = right_offset = std::numeric_limits<int32_t>::max();

        if (it_right != offsets_used_right.end()) {
          right_pos = (*it_right).first;
          right_offset = (*it_right).second;
        }
        if (it_left != offsets_used_left.end()) {
          left_pos = (*it_left).first;
          left_offset = (*it_left).second;
        }

        if (it_right == offsets_used_right.end() || left_pos < right_pos) {
          AddOffsetIfNotIgnored(
              ignored, offsets, gen_regs_added, simd_regs_added, pos + left_pos, left_offset);
          it_left++;
        } else {
          AddOffsetIfNotIgnored(
              ignored, offsets, gen_regs_added, simd_regs_added, pos + right_pos, right_offset);
          it_right++;
        }
      }
    } else {
      CHECK(bb->out_edges().empty());
    }
  }
}

MachineReg LocalGuestContextOptimizer::PropagatePredecessorReg(MachineBasicBlock* bb,
                                                               uint32_t disp,
                                                               const MachineRegClass* reg_class) {
  if (bb->in_edges().size() == 1) {
    MachineBasicBlock* pred_bb = bb->in_edges().front()->src();

    auto* pred_mapping = FindGlobalMappingWithOffset(pred_bb, disp);
    CHECK(pred_mapping != nullptr);
    if (std::holds_alternative<PredecessorReg>(pred_mapping->value)) {
      pred_mapping->value = PropagatePredecessorReg(pred_bb, disp, reg_class);
    }
    MachineReg reg = std::get<MachineReg>(pred_mapping->value);

    if (!Contains(bb->live_in(), reg)) {
      bb->live_in().push_back(reg);
      context_map_.reg_counter.AddLiveInLifetime(
          reg, IsSimdOffset(disp) ? RegType::kXmm : RegType::kGeneral);
    }
    if (!Contains(pred_bb->live_out(), reg)) {
      pred_bb->live_out().push_back(reg);
    }

    return reg;
  }
  CHECK_GT(bb->in_edges().size(), 1);
  MachineReg dst_reg = machine_ir_->AllocVReg();

  // Set up predecessors with COPY dst_reg src_reg and add dst_reg to live_out.
  for (auto* in_edge : bb->in_edges()) {
    MachineBasicBlock* pred_bb = in_edge->src();
    auto* pred_mapping = FindGlobalMappingWithOffset(pred_bb, disp);
    auto pos = std::prev(pred_bb->insn_list().end());

    // If the parent doesn't have it we insert a GET. This happens when only a
    // subset of predecessors contain mapping for an offset.
    if (pred_mapping == nullptr) {
      if (IsSimdOffset(disp)) {
        pred_bb->insn_list().insert(
            pos,
            machine_ir_->NewInsn<MovdqaXRegOp>(
                dst_reg, {.base = x86_64::kMachineRegRBP, .disp = static_cast<int32_t>(disp)}));
      } else {
        pred_bb->insn_list().insert(
            pos,
            machine_ir_->NewInsn<MovqRegOp>(
                dst_reg, {.base = x86_64::kMachineRegRBP, .disp = static_cast<int32_t>(disp)}));
      }
    } else {
      if (std::holds_alternative<uint64_t>(pred_mapping->value)) {
        pred_bb->insn_list().insert(
            pos,
            machine_ir_->NewInsn<MovqRegImm>(dst_reg, std::get<uint64_t>(pred_mapping->value)));
      } else {
        // If it's a PredecessorReg convert to MachineReg first.
        if (std::holds_alternative<PredecessorReg>(pred_mapping->value)) {
          pred_mapping->value = PropagatePredecessorReg(pred_bb, disp, reg_class);
        }

        pred_bb->insn_list().insert(
            pos,
            machine_ir_->NewInsn<Copy>(
                dst_reg, std::get<MachineReg>(pred_mapping->value), reg_class));
      }
    }
    pred_bb->live_out().push_back(dst_reg);
  }

  bb->live_in().push_back(dst_reg);
  context_map_.reg_counter.AddLiveInLifetime(
      dst_reg, IsSimdOffset(disp) ? RegType::kXmm : RegType::kGeneral);
  return dst_reg;
}

// Optimizes a GET instruction if possible by replacing with COPY, while
// also setting up the mapping for future optimizations. On successful
// optimization, returns the source register we made a copy from.
std::optional<MachineReg> LocalGuestContextOptimizer::ReplaceGetAndUpdateMap(
    MachineBasicBlock* bb,
    const MachineInsnList::iterator insn_it) {
  auto* insn = AsMachineInsnX86_64(*insn_it);
  auto dst = insn->RegAt(0);
  auto disp = insn->disp();
  auto& mem_reg_map = context_map_.mem_reg_map;

  // We only need to keep this load instruction if this is the first access to
  // the guest context at disp.
  if (!mem_reg_map[disp].has_value()) {
    mem_reg_map[disp] = {dst, {}};
    return std::nullopt;
  }

  // If it's a predecessor reg, replace with MachineReg and update live_in/outs.
  if (std::holds_alternative<PredecessorReg>(mem_reg_map[disp].value().value)) {
    MachineReg reg = PropagatePredecessorReg(bb, disp, insn->RegKindAt(0).RegClass());
    mem_reg_map[disp].value().value = reg;
  }

  if (std::holds_alternative<MachineReg>(mem_reg_map[disp].value().value)) {
    MachineReg ret = std::get<MachineReg>(mem_reg_map[disp].value().value);
    *insn_it = machine_ir_->NewInsn<Copy>(dst, ret, insn->RegKindAt(0).RegClass());
    return ret;
  } else {
    CHECK(insn->opcode() != kMachineOpMovdqaXRegMemBaseDisp &&
          insn->opcode() != kMachineOpMovsdXRegMemBaseDisp);
    *insn_it =
        machine_ir_->NewInsn<MovqRegImm>(dst, std::get<uint64_t>(mem_reg_map[disp].value().value));
  }
  return std::nullopt;
}

void LocalGuestContextOptimizer::ReplacePutAndUpdateMap(MachineBasicBlock* bb,
                                                        const MachineInsnList::iterator insn_it) {
  auto* insn = AsMachineInsnX86_64(*insn_it);
  auto disp = insn->disp();
  auto& mem_reg_map = context_map_.mem_reg_map;

  if (mem_reg_map[disp].has_value() && mem_reg_map[disp].value().last_store.has_value()) {
    // Remove the last store instruction.
    auto last_store_it = mem_reg_map[disp].value().last_store.value();
    bb->insn_list().erase(last_store_it);
  }

  MappedValue new_value;
  if (insn->opcode() == kMachineOpMovqMemBaseDispImm) {
    new_value = insn->imm();
  } else {
    new_value = insn->RegAt(1);
  }
  mem_reg_map[disp] = {new_value, {insn_it}};
}

void LocalGuestContextOptimizer::PrepareGlobalMappingsForSuccessors(MachineBasicBlock* bb) {
  auto& used_offsets = offsets_reservation_;
  auto& mem_reg_map = context_map_.mem_reg_map;
  auto& reg_counter = context_map_.reg_counter;
  used_offsets.clear();
  // Get offsets used in successors.
  for (auto* edge : bb->out_edges()) {
    for (const auto& pos_offset : offsets_used_.at(edge->dst()->id())) {
      used_offsets.push_back(pos_offset);
    }
  }
  Sort(used_offsets);

  ArenaVector<DispRegMapping>& global_mappings = global_mappings_.at(bb->id());
  for (const auto& [_, offset] : used_offsets) {
    if (!mem_reg_map.at(offset).has_value()) {
      continue;
    }
    // Skip duplicates.
    if (ContainsIf(global_mappings, [&offset](const auto& drm) { return drm.disp == offset; })) {
      continue;
    }

    MappedValue mapped_val = mem_reg_map.at(offset).value().value;
    // For constants we can always reuse them.
    if (std::holds_alternative<uint64_t>(mapped_val)) {
      global_mappings.push_back(
          DispRegMapping{.disp = offset, .value = std::get<uint64_t>(mapped_val)});
    } else if (std::holds_alternative<MachineReg>(mapped_val)) {
      global_mappings.push_back(
          DispRegMapping{.disp = offset, .value = std::get<MachineReg>(mapped_val)});
      MachineReg reg = std::get<MachineReg>(mapped_val);
      // Note we do not push them to live_out until they're actually used.
      // Although we try our best to emulate the register lifetimes, it's not
      // exact so if we pushed it to live_out it's possible we would
      // unnecessarily cause register overuse as the registers aren't
      // guaranteed to be used in successors here.
      // Update register lifetimes and unmap if necessary.
      UpdateRegLastUse(reg, reg_counter.GetCounts().size(), offset);
    } else {
      CHECK(std::holds_alternative<PredecessorReg>(mapped_val));
      // We create a new reg here but it's not actually used - it's only used to
      // increase the register counts.
      MachineReg reg = machine_ir_->AllocVReg();
      global_mappings.push_back(DispRegMapping{.disp = offset, .value = PredecessorReg{}});

      reg_counter.AddLiveInLifetime(reg, IsSimdOffset(offset) ? RegType::kXmm : RegType::kGeneral);
      UpdateRegLastUse(reg, reg_counter.GetCounts().size(), offset);
    }
  }
}

void LocalGuestContextOptimizer::UpdateRegLastUse(MachineReg reg, size_t new_pos, uint32_t offset) {
  const size_t kLimit = IsSimdOffset(offset) ? params_.simd_reg_limit : params_.general_reg_limit;
  std::optional<size_t> pos_over_limit =
      context_map_.reg_counter.UpdateLastUse(reg, new_pos, kLimit);
  if (pos_over_limit.has_value()) {
    UnmapOlderThan(pos_over_limit.value(),
                   IsSimdOffset(offset) ? RegType::kXmm : RegType::kGeneral);
  }
}

void RemoveLocalGuestContextAccesses(x86_64::MachineIR* machine_ir,
                                     const OptimizeLocalParams& params) {
  LocalGuestContextOptimizer optimizer(machine_ir, params);
  optimizer.RemoveLocalGuestContextAccesses();
}

}  // namespace berberis::x86_64
