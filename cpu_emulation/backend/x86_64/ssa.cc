/*
 * Copyright (C) 2025 The Android Open Source Project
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

#include "berberis/backend/x86_64/ssa.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>

#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/arena_vector.h"
#include "berberis/base/checks.h"
#include "berberis/base/tracing.h"

namespace berberis::x86_64 {

namespace {

bool IsLiveOutSameAsLiveIn(const MachineEdge* edge, size_t i) {
  return edge->src()->live_out().at(i) == edge->dst()->live_in().at(i);
}

bool IsSSADef(const auto* insn, int reg_idx) {
  const auto& reg_kind = insn->RegKindAt(reg_idx);
  return reg_kind.IsDef() && reg_kind.RegClass() != &x86_64::kFLAGS;
}

}  // namespace

bool CheckSSA(MachineIR* machine_ir, bool is_global_ssa) {
  // In local SSA mode (!kUseGlobalSSA), SSA is only enforced within each basic block (or region),
  // so set_registers is cleared at the start of every basic block.
  // In global SSA mode (kUseGlobalSSA), every virtual register across the entire machine_ir
  // can be written to at most once globally, so set_registers tracks definitions across
  // all blocks.
  ArenaVector<bool> set_registers(machine_ir->NumVReg(), false, machine_ir->arena());
  ArenaVector<bool> local_set_registers(
      is_global_ssa * machine_ir->NumVReg(), false, machine_ir->arena());
  for (auto* bb : machine_ir->bb_list()) {
    auto& locally_set_registers = is_global_ssa ? local_set_registers : set_registers;
    std::fill(begin(locally_set_registers), end(locally_set_registers), false);
    for (size_t i = 0; i < bb->live_in().size(); ++i) {
      auto reg = bb->live_in().at(i);
      if (!reg.IsVReg()) {
        TRACE("Non-vreg %s living-in before lowering", GetMachineRegDebugString(reg).c_str());
        return false;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (locally_set_registers.at(vreg_idx)) {
        return false;
      }
      locally_set_registers.at(vreg_idx) = true;

      // Check predecessor live_out compatibility for this live_in register.
      if (!is_global_ssa || bb->in_edges().size() <= 1) {
        // For non-SSA mode across all basic blocks (including merges), and for non-merge blocks
        // (<= 1 predecessor) in global SSA mode, ensure that each register in live_in is present
        // in live_out of every predecessor ("somewhere, maybe in a different place").
        for (auto* edge : bb->in_edges()) {
          if (!Contains(edge->src()->live_out(), reg)) {
            return false;
          }
        }
      } else {
        // Global SSA mode with merge block (in_edges().size() >= 2):
        // Verify whether slot `i` is a Phi function (`all live_in are different from live_out`)
        // or a regular forwarded register (`all live_in are the same as live_out across all
        // preds`).
        auto* first_edge = bb->in_edges().front();
        if (first_edge->src()->live_out().size() <= i) {
          return false;
        }
        bool is_phi = false;
        for (auto* edge : bb->in_edges()) {
          if (edge->src()->live_out().size() <= i) {
            return false;
          }
          if (!IsLiveOutSameAsLiveIn(edge, i)) {
            is_phi = true;
            break;
          }
        }
        const MachineRegClass* reg_class =
            (i < bb->live_in_reg_classes().size()) ? bb->live_in_reg_classes().at(i) : nullptr;
        if (is_phi) {
          if (reg_class == nullptr) {
            return false;
          }
          if (set_registers.at(vreg_idx)) {
            return false;
          }
          set_registers.at(vreg_idx) = true;
        } else if (reg_class != nullptr) {
          return false;
        }
      }
    }
    for (auto* insn : bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        auto& reg_kind = insn->RegKindAt(reg_idx);
        if (!reg_kind.IsDef()) {
          continue;
        }
        if (reg_kind.IsInput()) {
          return false;
        }
        auto reg = insn->RegAt(reg_idx);
        if (!reg.IsVReg()) {
          return false;
        }
        // For historical reasons, Berberis does not support copy operations with flags registers
        // and uses a singleton (kFLAGS) instead. We preserve that exception in both local and
        // global SSA modes.
        if (reg_kind.RegClass() == &x86_64::kFLAGS) {
          continue;
        }
        int vreg_idx = reg.GetVRegIndex();
        if (set_registers.at(vreg_idx)) {
          return false;
        }
        set_registers.at(vreg_idx) = true;
        if (is_global_ssa) {
          local_set_registers.at(vreg_idx) = true;
        }
      }
    }
    for (auto reg : bb->live_out()) {
      if (!reg.IsVReg()) {
        return false;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (!locally_set_registers.at(vreg_idx)) {
        return false;
      }
    }
  }
  return true;
}

namespace {

// Updates the register class for a basic block argument at `idx`.
// Setting the register class in live_in_reg_classes for the first time effectively creates
// and instantiates the Phi function at this basic block argument position.
bool UpdateLiveInRegClassAndReturnIfChanged(MachineBasicBlock* bb,
                                            size_t idx,
                                            const MachineRegClass* reg_class) {
  if (bb->live_in_reg_classes().size() < bb->live_in().size()) {
    bb->live_in_reg_classes().resize(bb->live_in().size(), nullptr);
  }
  auto& max_width_reg_class = bb->live_in_reg_classes().at(idx);
  if (max_width_reg_class == nullptr) {
    max_width_reg_class = reg_class;
    return true;
  }
  CHECK_EQ(IsGReg(max_width_reg_class), IsGReg(reg_class));
  CHECK_EQ(IsXReg(max_width_reg_class), IsXReg(reg_class));
  if (reg_class->RegSize() > max_width_reg_class->RegSize()) {
    max_width_reg_class = reg_class;
    return true;
  }
  return false;
}

struct ProcessMergePointJob {
  MachineBasicBlock* bb;
  size_t index;
  const MachineRegClass* reg_class;
};

bool AllPredecessorsPassRegAt(MachineBasicBlock* dst_bb, size_t reg_idx, MachineReg reg) {
  for (auto& in_edge : dst_bb->in_edges()) {
    if (in_edge->src()->live_out().at(reg_idx) != reg) {
      return false;
    }
  }
  return true;
}

// Helper to propagate a register rename (`from` -> `to`) across basic blocks.
// Propagation replaces `from` with `to` globally throughout the control flow graph as far as
// possible:
//
// 1. Phase 1 (Register Splitting): When an original register defined in multiple blocks is split
//    into unique virtual registers per definition block, propagation renames uses and live_outs.
//    At merge points, propagation stops if a predecessor already has a different register value
//    to avoid premature merge conflicts.
//
// 2. Phase 2 (Phi Placement): When a Phi function (basic block argument) is installed at a merge
// point
//    (replacing `from` with `to`), propagation replaces `from` with `to` in all downstream blocks.
//    In this phase, we accept both `from` and `to` on predecessor edges to handle loop backedges,
//    where a Phi function both produces and consumes the same register slot.
void PropagateRedefine(MachineBasicBlock* start_bb,
                       const MachineRegClass* reg_class,
                       MachineReg from,
                       MachineReg to,
                       ArenaVector<ProcessMergePointJob>* merge_point_jobs,
                       ArenaVector<MachineBasicBlock*>* blocks_to_process) {
  CHECK(blocks_to_process->empty());
  blocks_to_process->push_back(start_bb);
  while (!blocks_to_process->empty()) {
    MachineBasicBlock* curr_bb = blocks_to_process->back();
    blocks_to_process->pop_back();
    for (auto* insn : curr_bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        auto reg = insn->RegAt(reg_idx);
        if (reg == from) {
          insn->SetRegAt(reg_idx, to);
        }
      }
    }
    auto live_out_it = Find(curr_bb->live_out(), from);
    if (live_out_it == curr_bb->live_out().end()) {
      continue;
    }
    size_t reg_idx = std::distance(curr_bb->live_out().begin(), live_out_it);
    for (auto& edge : curr_bb->out_edges()) {
      MachineBasicBlock* dst_bb = edge->dst();
      bool propagate = true;
      ArenaVector<MachineReg>::iterator it;
      if (dst_bb->in_edges().size() > 1) {
        CHECK_LT(reg_idx, dst_bb->live_in().size());
        // We need to at least process reg_class at the merge point later, even if
        // there are no need to propagate register.
        merge_point_jobs->push_back({dst_bb, reg_idx, reg_class});
        propagate = AllPredecessorsPassRegAt(dst_bb, reg_idx, from);
        it = dst_bb->live_in().begin() + reg_idx;
      } else {
        it = Find(dst_bb->live_in(), from);
        if (it == dst_bb->live_in().end()) {
          continue;
        }
      }
      if (propagate) {
        *it = to;
        blocks_to_process->push_back(dst_bb);
      }
    }
    *live_out_it = to;
  }
}

// Helper to propagate a promoted register class across merge blocks without modifying virtual
// register numbers or instruction operands.
// When a Phi function's register class is promoted during Step 3 (`already_phi`), its existing
// virtual register is preserved. We only need to push the promoted register class to downstream
// merge points so that their Phi functions can also be promoted if necessary.
void PropagateRegClass(MachineBasicBlock* start_bb,
                       const MachineRegClass* reg_class,
                       MachineReg reg,
                       ArenaVector<ProcessMergePointJob>* merge_point_jobs,
                       ArenaVector<MachineBasicBlock*>* blocks_to_process) {
  CHECK(blocks_to_process->empty());
  blocks_to_process->push_back(start_bb);
  while (!blocks_to_process->empty()) {
    MachineBasicBlock* curr_bb = blocks_to_process->back();
    blocks_to_process->pop_back();
    auto live_out_it = Find(curr_bb->live_out(), reg);
    if (live_out_it == curr_bb->live_out().end()) {
      continue;
    }
    size_t reg_idx = std::distance(curr_bb->live_out().begin(), live_out_it);
    for (auto& edge : curr_bb->out_edges()) {
      MachineBasicBlock* dst_bb = edge->dst();
      bool propagate = true;
      if (dst_bb->in_edges().size() > 1) {
        // We need to at least process reg_class at the merge point later, even if
        // there are no need to propagate register.
        merge_point_jobs->push_back({dst_bb, reg_idx, reg_class});
        propagate = AllPredecessorsPassRegAt(dst_bb, reg_idx, reg);
      } else {
        auto it = Find(dst_bb->live_in(), reg);
        if (it == dst_bb->live_in().end()) {
          continue;
        }
      }
      if (propagate) {
        blocks_to_process->push_back(dst_bb);
      }
    }
  }
}

}  // namespace

// Build global SSA form where Phi functions across block boundaries are implicitly
// represented via basic block arguments (matching live_in and live_out vectors).
void BuildSSA(MachineIR* machine_ir) {
  // Pass 1: Count how many basic blocks define each virtual register (skipping kFLAGS).
  // If a register is defined in at most one basic block (defined_registers <= 1), it already
  // satisfies global SSA without needing any renaming or basic block arguments.
  ArenaVector<size_t> defined_registers(machine_ir->NumVReg(), 0, machine_ir->arena());
  for (auto* bb : machine_ir->bb_list()) {
    for (auto* insn : bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        if (!IsSSADef(insn, reg_idx)) {
          continue;
        }
        CHECK(!insn->RegKindAt(reg_idx).IsInput());
        auto reg = insn->RegAt(reg_idx);
        CHECK(reg.IsVReg());
        int vreg_idx = reg.GetVRegIndex();
        ++defined_registers.at(vreg_idx);
      }
    }
  }

  ArenaVector<ProcessMergePointJob> merge_point_jobs(machine_ir->arena());
  // Only used in PropagateRedefine to reuse allocations.
  ArenaVector<MachineBasicBlock*> preallocated_bb_vector(machine_ir->arena());

  // Step 2: process defines for original register and propagate them. Remember merge points.
  // Note that Step 2 doesn't set reg_classes (create Phis) yet; it only schedules them in merge
  // jobs so that Step 3 can set them later.
  // On merge points we propagate one of the renamed vregs from predecessors, so that the
  // original vreg is completely removed from the IR.
  for (auto* bb : machine_ir->bb_list()) {
    for (auto* insn : bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        if (!IsSSADef(insn, reg_idx)) {
          continue;
        }
        auto reg = insn->RegAt(reg_idx);
        auto* reg_class = insn->RegKindAt(reg_idx).RegClass();
        int vreg_idx = reg.GetVRegIndex();
        if (defined_registers.at(vreg_idx) <= 1) {
          continue;
        }
        auto to = machine_ir->AllocVReg();
        PropagateRedefine(bb, reg_class, reg, to, &merge_point_jobs, &preallocated_bb_vector);
      }
    }
  }

  // Step 3. Handle merge points.
  // We iteratively process candidate merge points where conflicting definitions might meet.
  // For each merge point, we check if predecessors actually pass different live-out values:
  // - If all predecessors match, no Phi function is needed.
  // - If predecessors differ, we check if a Phi with the required register class is already
  //   installed in `live_in_reg_classes()`. If it is (or if a wider class is already installed),
  //   no new Phi is needed. Otherwise, we install/promote the register class, allocate a new
  //   virtual register `phi_dst`, and propagate it downstream.
  while (!merge_point_jobs.empty()) {
    auto job = merge_point_jobs.back();
    merge_point_jobs.pop_back();
    // Because critical edges are eliminated, any predecessor of a merge block
    // has only one successor (the merge block itself). Therefore, the predecessor's
    // live_out is identical to the merge block's live_in, and their indices are aligned.
    bool has_different = false;
    for (auto& edge : job.bb->in_edges()) {
      if (edge->src()->live_out().at(job.index) != job.bb->live_in().at(job.index)) {
        has_different = true;
        break;
      }
    }
    if (has_different) {
      bool already_phi = job.index < job.bb->live_in_reg_classes().size() &&
                         job.bb->live_in_reg_classes().at(job.index);
      if (UpdateLiveInRegClassAndReturnIfChanged(job.bb, job.index, job.reg_class)) {
        // Setting the register class in live_in_reg_classes for the first time effectively creates
        // and instantiates the Phi function at this basic block argument position.
        auto prev_phi_dst = job.bb->live_in().at(job.index);
        if (already_phi) {
          PropagateRegClass(
              job.bb, job.reg_class, prev_phi_dst, &merge_point_jobs, &preallocated_bb_vector);
        } else {
          auto phi_dst = machine_ir->AllocVReg();
          job.bb->live_in().at(job.index) = phi_dst;
          PropagateRedefine(job.bb,
                            job.bb->live_in_reg_classes().at(job.index),
                            prev_phi_dst,
                            phi_dst,
                            &merge_point_jobs,
                            &preallocated_bb_vector);
        }
      }
    }
  }
}

// Converts SSA form with block arguments into directly emittable non-SSA form.
// For every basic block with a single outgoing edge, whenever live_out and successor live_in
// specify different registers, we insert a Copy in the predecessor block right before the branch.
void ConvertSSAToNonSSA(MachineIR* machine_ir) {
  for (auto* bb : machine_ir->bb_list()) {
    // Because critical edges were eliminated, basic blocks with multiple outgoing edges (splits)
    // only jump to single-predecessor blocks where live_out and live_in already match.
    if (bb->out_edges().size() != 1) {
      continue;
    }
    for (auto* edge : bb->out_edges()) {
      auto* succ_bb = edge->dst();
      const auto& live_out = bb->live_out();
      const auto& live_in = succ_bb->live_in();
      const auto& reg_classes = succ_bb->live_in_reg_classes();

      CHECK_EQ(live_out.size(), live_in.size());

      for (size_t i = 0; i < live_out.size(); ++i) {
        MachineReg pred_vreg = live_out.at(i);
        MachineReg succ_vreg = live_in.at(i);
        CHECK(pred_vreg.IsVReg());
        if (succ_vreg != pred_vreg) {
          CHECK(succ_bb->IsLiveInPhi(i));
          const MachineRegClass* reg_class = reg_classes.at(i);
          CHECK_NE(reg_class, &x86_64::kFLAGS);

          Copy* copy = machine_ir->NewInsn<Copy>(succ_vreg, pred_vreg, reg_class);
          CHECK(!bb->insn_list().empty());
          CHECK_EQ(bb->insn_list().back()->opcode(), Branch::kOpcode);
          bb->insn_list().insert(--bb->insn_list().end(), copy);
        }
      }
    }
  }
  ClearLiveInLiveOut(machine_ir);
}
void LowerSSAInstructions(MachineIR* machine_ir) {
  if (!IsConfigFlagSet(kOptimizedInterRegionABI)) {
    if (!CheckSSA(machine_ir, IsConfigFlagSet(kUseGlobalSSA))) {
      FATAL("Incorrect IR:\n%s", machine_ir->GetDebugString().c_str());
    }
  }
  for (auto* bb : machine_ir->bb_list()) {
    auto& insn_list = bb->insn_list();
    for (auto insn_it = insn_list.begin(); insn_it != insn_list.end();) {
      if (!((*insn_it)->opcode() & (1 << kSSAOpcodeBit))) {
        ++insn_it;
        continue;
      }
      auto new_insns = machine_ir->LowerInsn(*insn_it);
      insn_it = insn_list.erase(insn_it);
      insn_list.splice(insn_it, std::move(new_insns));
    }
  }
  if (IsConfigFlagSet(kUseGlobalSSA)) {
    ConvertSSAToNonSSA(machine_ir);
  }
}

}  // namespace berberis::x86_64
