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

#include <algorithm>

#include "berberis/backend/common/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/checks.h"
#include "berberis/device_arch_info/x86_64/device_arch_info.h"
#include "berberis/guest_state/guest_addr.h"

namespace berberis {

namespace x86_64 {

namespace {

constexpr MachineInsnInfo<6> kEnterInfo = {
    kMachineOpEnter,
    6,
    {{
        {&kRegisterClass<device_arch_info::R8>, MachineRegKind::kDef},
        {&kRegisterClass<device_arch_info::R9>, MachineRegKind::kDef},
        {&kRegisterClass<device_arch_info::R10>, MachineRegKind::kDef},
        {&kRegisterClass<device_arch_info::R11>, MachineRegKind::kDef},
        {&kRegisterClass<device_arch_info::R12>, MachineRegKind::kDef},
        {&kRegisterClass<device_arch_info::R13>, MachineRegKind::kDef},
    }},
    // If all guest ABI registers are overwritten without a use in the region
    // Enter may became dead and can be removed.
    // TODO(b/363608817): Try removing side effects declaration.
    kMachineInsnSideEffects};

constexpr MachineRegKind kCondBranchInfo[] = {{&kFLAGS, MachineRegKind::kUse}};

constexpr MachineRegKind kJumpInfoOptimizedABI[] = {
    {&kRegisterClass<device_arch_info::R8>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R9>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R10>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R11>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R12>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R13>, MachineRegKind::kUse},
};

constexpr MachineRegKind kIndirectJumpInfo[] = {{&kGeneralReg64, MachineRegKind::kUse}};

constexpr MachineRegKind kIndirectJumpInfoOptimizedABI[] = {
    {&kGeneralReg64, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R8>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R9>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R10>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R11>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R12>, MachineRegKind::kUse},
    {&kRegisterClass<device_arch_info::R13>, MachineRegKind::kUse},
};

}  // namespace

Enter::Enter() : MachineInsnX86_64(&kEnterInfo, x86_64_insn_info_.regs_) {}

Enter::Enter(const Enter& other)
    : MachineInsnX86_64(other, x86_64_insn_info_.regs_),
      x86_64_insn_info_(other.x86_64_insn_info_) {}

berberis::MachineInsn* Enter::Clone(Arena* arena) const {
  return NewInArena<Enter, const Enter&>(arena, *this);
}

MachineInsnList Enter::Lower(Arena* arena) const {
  return {1, NewInArena<Enter, const Enter&>(arena, *this), arena};
}

bool MachineInsnX86_64::IsEqualSpecific(const MachineInsn& other) const {
  const auto& other_insn_x86_64 = static_cast<const MachineInsnX86_64&>(other);
  return x86_64_insn_info_.scale_ == other_insn_x86_64.x86_64_insn_info_.scale_ &&
         x86_64_insn_info_.scale2_ == other_insn_x86_64.x86_64_insn_info_.scale2_ &&
         x86_64_insn_info_.scale3_ == other_insn_x86_64.x86_64_insn_info_.scale3_ &&
         x86_64_insn_info_.cond_ == other_insn_x86_64.x86_64_insn_info_.cond_ &&
         x86_64_insn_info_.disp_ == other_insn_x86_64.x86_64_insn_info_.disp_ &&
         x86_64_insn_info_.disp2_ == other_insn_x86_64.x86_64_insn_info_.disp2_ &&
         x86_64_insn_info_.disp3_ == other_insn_x86_64.x86_64_insn_info_.disp3_ &&
         x86_64_insn_info_.imm_ == other_insn_x86_64.x86_64_insn_info_.imm_;
}

}  // namespace x86_64

const MachineOpcode Branch::kOpcode = kMachineOpBranch;
using Assembler = x86_64::Assembler;

Branch::Branch(const MachineBasicBlock* then_bb)
    : MachineInsn(kMachineOpBranch, 0, nullptr, nullptr, kMachineInsnSideEffects),
      then_bb_(then_bb) {}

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

const MachineOpcode CondBranch::kOpcode = kMachineOpCondBranch;

CondBranch::CondBranch(Assembler::Condition cond,
                       const MachineBasicBlock* then_bb,
                       const MachineBasicBlock* else_bb,
                       MachineReg eflags)
    : MachineInsn(kMachineOpCondBranch,
                  1,
                  x86_64::kCondBranchInfo,
                  &eflags_,
                  kMachineInsnSideEffects),
      cond_(cond),
      then_bb_(then_bb),
      else_bb_(else_bb),
      eflags_(eflags) {}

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

Jump::Jump(GuestAddr target, Kind kind, GuestAddr return_address)
    : MachineInsn(kMachineOpJump, 0, nullptr, nullptr, kMachineInsnSideEffects),
      target_(target),
      kind_(kind),
      return_address_(return_address) {
  CHECK(kind == Kind::kCall || return_address == kNullGuestAddr);
}

Jump::Jump(GuestAddr target, WithOptimizedABI, Kind kind, GuestAddr return_address)
    : MachineInsn(kMachineOpJump, 6, x86_64::kJumpInfoOptimizedABI, args_, kMachineInsnSideEffects),
      target_(target),
      kind_(kind),
      return_address_(return_address) {
  CHECK(kind == Kind::kCall || return_address == kNullGuestAddr);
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

IndirectJump::IndirectJump(MachineReg target, Kind kind, GuestAddr return_address)
    : MachineInsn(kMachineOpIndirectJump,
                  1,
                  x86_64::kIndirectJumpInfo,
                  regs_,
                  kMachineInsnSideEffects),
      kind_(kind),
      return_address_(return_address) {
  CHECK(kind == Kind::kCall || return_address == kNullGuestAddr);
  regs_[0] = target;
}

IndirectJump::IndirectJump(MachineReg target, WithOptimizedABI, Kind kind, GuestAddr return_address)
    : MachineInsn(kMachineOpIndirectJump,
                  1 + 6,
                  x86_64::kIndirectJumpInfoOptimizedABI,
                  regs_,
                  kMachineInsnSideEffects),
      kind_(kind),
      return_address_(return_address) {
  CHECK(kind == Kind::kCall || return_address == kNullGuestAddr);
  regs_[0] = target;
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

const MachineOpcode Copy::kOpcode = kMachineOpCopy;

// Reg class of correct size is essential for current spill/reload code!!!
Copy::Copy(MachineReg dst, MachineReg src, const MachineRegKind reg_info[2])
    : MachineInsn(kMachineOpCopy, 2, reg_info, regs_, kMachineInsnCopy), regs_{dst, src} {}

// Note: this logic have to match the logic of GetRegClassForCopy in
// berberis/backend/x86_64/machine_ir.h
const MachineRegKind* Copy::GetRegInfoByRegClass(const MachineRegClass* reg_class) {
  if (x86_64::IsGReg(reg_class)) {
    if (reg_class->reg_size <= int{sizeof(int32_t)}) {
      return kCopyRegInfo<&x86_64::kGeneralReg32>;
    } else {
      CHECK_EQ(reg_class->reg_size, int{sizeof(int64_t)});
      return kCopyRegInfo<&x86_64::kGeneralReg64>;
    }
  } else if (x86_64::IsXReg(reg_class)) {
    if (reg_class->reg_size > int{sizeof(int64_t)}) {
      CHECK_EQ(reg_class->reg_size, int{sizeof(__int128)});
      return kCopyRegInfo<&x86_64::kXmmReg>;
    } else if (reg_class->reg_size == int{sizeof(int64_t)}) {
      CHECK_EQ(reg_class->reg_size, int{sizeof(Float64)});
      return kCopyRegInfo<&x86_64::kFpReg64>;
    } else {
      CHECK_EQ(reg_class->reg_size, int{sizeof(Float32)});
      return kCopyRegInfo<&x86_64::kFpReg32>;
    }
  } else {
    CHECK_EQ(reg_class, &x86_64::kFLAGS);
    return kCopyRegInfo<&x86_64::kFLAGS>;
  }
}

Copy::Copy(MachineReg dst, MachineReg src, const MachineRegClass* reg_class)
    : MachineInsn(kMachineOpCopy, 2, GetRegInfoByRegClass(reg_class), regs_, kMachineInsnCopy),
      regs_{dst, src} {}

Copy::Copy(const Copy& insn)
    : MachineInsn(insn, regs_), regs_{insn.regs_[0], insn.regs_[1]} {}

MachineInsn* Copy::Clone(Arena* arena) const {
  return NewInArena<Copy, const Copy&>(arena, *this);
}

MachineInsnList Copy::Lower(Arena* arena) const {
  return {1, NewInArena<Copy, const Copy&>(arena, *this), arena};
}

const MachineOpcode PseudoDefReg::kOpcode = kMachineOpPseudoDefReg;

PseudoDefReg::PseudoDefReg(MachineReg reg, const MachineRegKind reg_info[1])
    : MachineInsn(kMachineOpPseudoDefReg, 1, reg_info, &reg_, kMachineInsnDefault), reg_{reg} {}

PseudoDefReg::PseudoDefReg(const PseudoDefReg& insn) : MachineInsn(insn, &reg_), reg_{insn.reg_} {}

MachineInsn* PseudoDefReg::Clone(Arena* arena) const {
  return NewInArena<PseudoDefReg, const PseudoDefReg&>(arena, *this);
}

MachineInsnList PseudoDefReg::Lower(Arena* arena) const {
  return {1, NewInArena<PseudoDefReg, const PseudoDefReg&>(arena, *this), arena};
}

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
  // Edges may appear in different order across different optimization pipelines,
  // so compare in_edges and out_edges as multisets.
  if (!std::ranges::is_permutation(
          in_edges_, other.in_edges_, [](const auto* a, const auto* b) { return *a == *b; })) {
    return false;
  }
  if (!std::ranges::is_permutation(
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
      if (new_insn->opcode() == kMachineOpBranch) {
        auto* branch = static_cast<Branch*>(new_insn);
        if (branch->then_bb()) {
          branch->set_then_bb(bb_map.at(branch->then_bb()->id()));
        }
      } else if (new_insn->opcode() == kMachineOpCondBranch) {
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

  // Clone edges.
  for (const auto* src_bb : other.bb_list()) {
    auto* new_src = bb_map.at(src_bb->id());
    for (const auto* src_edge : src_bb->out_edges()) {
      auto* new_dst = bb_map.at(src_edge->dst()->id());
      AddEdge(new_src, new_dst);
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
