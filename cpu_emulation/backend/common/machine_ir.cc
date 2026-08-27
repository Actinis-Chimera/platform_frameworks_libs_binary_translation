/*
 * Copyright (C) 2026 The Android Open Source Project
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

#include "berberis/backend/common/machine_ir.h"

#include <algorithm>

#include "berberis/base/arena_alloc.h"
#include "berberis/base/arena_map.h"
#include "berberis/base/arena_vector.h"

namespace berberis {

bool MachineInsn::operator==(const MachineInsn& other) const {
  if (this == &other) {
    return true;
  }
  if (opcode_ != other.opcode_) {
    return false;
  }
  if (num_reg_operands_ != other.num_reg_operands_) {
    return false;
  }
  if (kind_ != other.kind_) {
    return false;
  }
  if (recovery_info_.pc != other.recovery_info_.pc) {
    return false;
  }
  if (!AreBasicBlockIDsEqual(recovery_info_.bb, other.recovery_info_.bb)) {
    return false;
  }
  if ((reg_kinds_ == nullptr) != (other.reg_kinds_ == nullptr)) {
    return false;
  }
  for (int i = 0; i < num_reg_operands_; ++i) {
    if (regs_[i] != other.regs_[i]) {
      return false;
    }
    if (reg_kinds_ && reg_kinds_[i] != other.reg_kinds_[i]) {
      return false;
    }
  }
  return IsEqualSpecific(other);
}

Branch::Branch(const MachineBasicBlock* then_bb)
    : MachineInsn(kOpcode, 0, nullptr, nullptr, kMachineInsnSideEffects), then_bb_(then_bb) {}

MachineInsn* Branch::Clone(Arena* arena) const {
  return NewInArena<Branch, const Branch&>(arena, *this);
}

MachineInsnList Branch::Lower(Arena* arena) const {
  return {1, NewInArena<Branch, const Branch&>(arena, *this), arena};
}

bool Branch::IsEqualSpecific(const MachineInsn& other) const {
  const auto& other_branch = static_cast<const Branch&>(other);
  return AreBasicBlockIDsEqual(then_bb_, other_branch.then_bb_);
}

CondBranch::CondBranch(const CondBranch& other)
    : MachineInsn(other, &eflags_),
      cond_(other.cond_),
      then_bb_(other.then_bb_),
      else_bb_(other.else_bb_),
      eflags_(other.eflags_) {}

MachineInsn* CondBranch::Clone(Arena* arena) const {
  return NewInArena<CondBranch, const CondBranch&>(arena, *this);
}

MachineInsnList CondBranch::Lower(Arena* arena) const {
  return {1, NewInArena<CondBranch, const CondBranch&>(arena, *this), arena};
}

bool CondBranch::IsEqualSpecific(const MachineInsn& other) const {
  const auto& other_cond_branch = static_cast<const CondBranch&>(other);
  return cond_ == other_cond_branch.cond_ && eflags_ == other_cond_branch.eflags_ &&
         AreBasicBlockIDsEqual(then_bb_, other_cond_branch.then_bb_) &&
         AreBasicBlockIDsEqual(else_bb_, other_cond_branch.else_bb_);
}

Jump::Jump(const Jump& other)
    : MachineInsn(other, args_),
      target_(other.target_),
      kind_(other.kind_),
      return_address_(other.return_address_) {
  std::copy(std::begin(other.args_), std::end(other.args_), std::begin(args_));
}

MachineInsn* Jump::Clone(Arena* arena) const {
  return NewInArena<Jump, const Jump&>(arena, *this);
}

MachineInsnList Jump::Lower(Arena* arena) const {
  return {1, NewInArena<Jump, const Jump&>(arena, *this), arena};
}

bool Jump::IsEqualSpecific(const MachineInsn& other) const {
  const auto& other_jump = static_cast<const Jump&>(other);
  return target_ == other_jump.target_ && kind_ == other_jump.kind_ &&
         return_address_ == other_jump.return_address_;
}

IndirectJump::IndirectJump(const IndirectJump& insn)
    : MachineInsn(insn, regs_), kind_(insn.kind_), return_address_(insn.return_address_) {
  std::copy(std::begin(insn.regs_), std::end(insn.regs_), std::begin(regs_));
}

MachineInsn* IndirectJump::Clone(Arena* arena) const {
  return NewInArena<IndirectJump, const IndirectJump&>(arena, *this);
}

MachineInsnList IndirectJump::Lower(Arena* arena) const {
  return {1, NewInArena<IndirectJump, const IndirectJump&>(arena, *this), arena};
}

bool IndirectJump::IsEqualSpecific(const MachineInsn& other) const {
  const auto& other_indirect_jump = static_cast<const IndirectJump&>(other);
  return kind_ == other_indirect_jump.kind_ &&
         return_address_ == other_indirect_jump.return_address_;
}

Copy::Copy(MachineReg dst, MachineReg src, const MachineRegKind reg_info[2])
    : MachineInsn(kOpcode, 2, reg_info, regs_, kMachineInsnCopy), regs_{dst, src} {}

Copy::Copy(const Copy& insn) : MachineInsn(insn, regs_), regs_{insn.regs_[0], insn.regs_[1]} {}

MachineInsn* Copy::Clone(Arena* arena) const {
  return NewInArena<Copy, const Copy&>(arena, *this);
}

MachineInsnList Copy::Lower(Arena* arena) const {
  return {1, NewInArena<Copy, const Copy&>(arena, *this), arena};
}

PseudoDefReg::PseudoDefReg(MachineReg reg, const MachineRegKind reg_info[1])
    : MachineInsn(kOpcode, 1, reg_info, &reg_, kMachineInsnDefault), reg_{reg} {}

PseudoDefReg::PseudoDefReg(const PseudoDefReg& insn) : MachineInsn(insn, &reg_), reg_{insn.reg_} {}

MachineInsn* PseudoDefReg::Clone(Arena* arena) const {
  return NewInArena<PseudoDefReg, const PseudoDefReg&>(arena, *this);
}

MachineInsnList PseudoDefReg::Lower(Arena* arena) const {
  return {1, NewInArena<PseudoDefReg, const PseudoDefReg&>(arena, *this), arena};
}

namespace {

bool AreRegClassesEqual(const MachineRegClass* c1, const MachineRegClass* c2) {
  if (c1 == c2) {
    return true;
  }
  if (c1 == nullptr || c2 == nullptr) {
    return false;
  }
  return c1->RegSize() == c2->RegSize() && c1->HasSameRegs(c2);
}

}  // namespace

MachineBasicBlock* MachineBasicBlock::Clone(Arena* arena) const {
  auto* new_bb = NewInArena<MachineBasicBlock>(arena, arena, id_);
  new_bb->set_guest_addr(guest_addr_);
  new_bb->profile_counter_ = profile_counter_;
  new_bb->is_recovery_ = is_recovery_;
  new_bb->is_cold_ = is_cold_;
  new_bb->live_in_ = live_in_;
  new_bb->live_in_reg_classes_ = live_in_reg_classes_;
  new_bb->live_out_ = live_out_;

  for (const auto* insn : insn_list_) {
    new_bb->insn_list_.push_back(insn->Clone(arena));
  }
  return new_bb;
}

bool MachineBasicBlock::operator==(const MachineBasicBlock& other) const {
  if (this == &other) {
    return true;
  }
  if (id_ != other.id_ || guest_addr_ != other.guest_addr_ ||
      profile_counter_ != other.profile_counter_ || is_recovery_ != other.is_recovery_ ||
      is_cold_ != other.is_cold_) {
    return false;
  }
  if (live_in_ != other.live_in_ || live_out_ != other.live_out_) {
    return false;
  }
  if (!std::ranges::equal(live_in_reg_classes_, other.live_in_reg_classes_, AreRegClassesEqual)) {
    return false;
  }
  // Note: Edges are compared in-order using std::ranges::equal rather than
  // std::ranges::is_permutation. While CFG edges are logically an unordered set,
  // downstream passes (such as RemoveCriticalEdges and BuildSSA) traverse in-edges to
  // process predecessors and create new basic blocks in that order. Permuted edges would
  // cause basic block lists to diverge downstream anyway, so edge order must be preserved
  // and verified in-order.
  if (!std::ranges::equal(
          in_edges_, other.in_edges_, [](const auto* a, const auto* b) { return *a == *b; })) {
    return false;
  }
  if (!std::ranges::equal(
          out_edges_, other.out_edges_, [](const auto* a, const auto* b) { return *a == *b; })) {
    return false;
  }
  if (!std::ranges::equal(
          insn_list_, other.insn_list_, [](const auto* a, const auto* b) { return *a == *b; })) {
    return false;
  }
  return true;
}

MachineIR::MachineIR(Arena* arena, const MachineIR& other)
    : num_bb_(other.num_bb_),
      arena_(arena),
      num_vreg_(other.num_vreg_),
      num_arg_slots_(other.num_arg_slots_),
      num_spill_slots_(other.num_spill_slots_),
      bb_list_(arena),
      contains_calls_(other.contains_calls_) {
  if (other.bb_list().empty()) {
    return;
  }

  ArenaVector<MachineBasicBlock*> bb_map(other.num_bb_, nullptr, arena);

  for (const auto* src_bb : other.bb_list()) {
    auto* new_bb = src_bb->Clone(arena);
    bb_list_.push_back(new_bb);
    bb_map.at(src_bb->id()) = new_bb;
  }

  // Fix up basic block references in cloned branch and recovery instructions.
  for (auto* new_bb : bb_list_) {
    for (auto* new_insn : new_bb->insn_list()) {
      if (new_insn->opcode() == Branch::kOpcode) {
        auto* branch = static_cast<Branch*>(new_insn);
        if (branch->then_bb()) {
          branch->set_then_bb(bb_map.at(branch->then_bb()->id()));
        }
      } else if (new_insn->opcode() == CondBranch::kOpcode) {
        auto* cond_branch = static_cast<CondBranch*>(new_insn);
        if (cond_branch->then_bb()) {
          cond_branch->set_then_bb(bb_map.at(cond_branch->then_bb()->id()));
        }
        if (cond_branch->else_bb()) {
          cond_branch->set_else_bb(bb_map.at(cond_branch->else_bb()->id()));
        }
      }
      if (new_insn->recovery_bb()) {
        new_insn->set_recovery_bb(bb_map.at(new_insn->recovery_bb()->id()));
      }
    }
  }

  // Note: Using AddEdge() to connect cloned blocks results in in-edges being ordered by
  // predecessor block IDs rather than preserving the original in-edges order.
  // One might consider handling this in the IR comparator (e.g. using std::ranges::is_permutation),
  // but that would not help: downstream optimizations (such as RemoveCriticalEdges and BuildSSA)
  // process predecessor blocks according to in-edges order and create new basic blocks in that
  // order, which breaks the basic block list comparison downstream anyway.
  // We therefore preserve the exact in-edges order here by patching the edge links at low level,
  // which also allows MachineBasicBlock::operator== to compare edges in-order with
  // std::ranges::equal rather than permutation matching.
  ArenaMap<const MachineEdge*, MachineEdge*> edge_map(arena);

  // Clone out-edges.
  for (const auto* src_bb : other.bb_list()) {
    auto* new_src = bb_map.at(src_bb->id());
    for (const auto* src_edge : src_bb->out_edges()) {
      auto* new_dst = bb_map.at(src_edge->dst()->id());
      auto* new_edge = NewInArena<MachineEdge>(arena, new_src, new_dst);
      new_src->out_edges().push_back(new_edge);
      edge_map.insert({src_edge, new_edge});
    }
  }

  // Clone in-edges in the exact same order as in other.
  for (const auto* dst_bb : other.bb_list()) {
    auto* new_dst = bb_map.at(dst_bb->id());
    for (const auto* dst_edge : dst_bb->in_edges()) {
      new_dst->in_edges().push_back(edge_map.at(dst_edge));
    }
  }
}

bool MachineIR::operator==(const MachineIR& other) const {
  if (this == &other) {
    return true;
  }
  if (num_bb_ != other.num_bb_ || num_vreg_ != other.num_vreg_ ||
      num_arg_slots_ != other.num_arg_slots_ || num_spill_slots_ != other.num_spill_slots_ ||
      contains_calls_ != other.contains_calls_) {
    return false;
  }
  if (!std::ranges::equal(
          bb_list_, other.bb_list_, [](const auto* a, const auto* b) { return *a == *b; })) {
    return false;
  }
  return true;
}

}  // namespace berberis
