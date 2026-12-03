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

#include "berberis/backend/common/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir.h"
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

const MachineOpcode Copy::kOpcode = kMachineOpCopy;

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

const MachineOpcode PseudoDefReg::kOpcode = kMachineOpPseudoDefReg;

}  // namespace berberis
