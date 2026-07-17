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

#include "gtest/gtest.h"

#include "berberis/backend/x86_64/ssa.h"

#include "berberis/backend/code_emitter.h"  // for CodeEmitter::Condition
#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_builder.h"
#include "berberis/backend/x86_64/machine_ir_check.h"
#include "berberis/base/arena_alloc.h"

namespace berberis::x86_64 {

namespace {

TEST(LowerSSAInstructionsTest, LowerAddqRegReg) {
  Arena arena;
  MachineIR machine_ir(&arena);
  auto* bb = machine_ir.NewBasicBlock();

  MachineIRBuilder builder(&machine_ir);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src1 = machine_ir.AllocVReg();
  MachineReg vreg_src2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);

  LowerSSAInstructions(&machine_ir);

  EXPECT_EQ(bb->insn_list().size(), 2UL);
  EXPECT_EQ(bb->insn_list().front()->opcode(), kMachineOpCopy);
  EXPECT_EQ(bb->insn_list().back()->opcode(), kMachineOpAddqRegReg);
}

TEST(LowerSSAInstructionsCheckTest, NonVReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  bb->live_in().push_back(MachineRegs::kRAX);
  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, HardRegInLiveIns) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg = machine_ir.AllocVReg();

  bb->live_in().push_back(vreg);
  EXPECT_TRUE(CheckSSA(&machine_ir, false));
  bb->live_in().push_back(vreg);
  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, UseDefReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<AddqRegReg, kNoSSA>(vreg_dest, vreg_src, flags);

  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, HardRegDefReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_src1 = machine_ir.AllocVReg();
  MachineReg vreg_src2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(MachineRegs::kRAX, vreg_src1, vreg_src2, flags);

  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, HardRegUseReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, MachineRegs::kRAX, vreg_src, flags);

  EXPECT_TRUE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, DoubleDefReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src1 = machine_ir.AllocVReg();
  MachineReg vreg_src2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);

  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, LiveInNotInPredLiveOut) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb2);

  builder.StartBasicBlock(bb1);
  auto vreg1 = machine_ir.AllocVReg();
  auto vreg2 = machine_ir.AllocVReg();
  builder.Gen<MovqRegImm>(vreg1, 10);
  bb1->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  bb2->live_in().push_back(vreg2);  // vreg2 is not in bb1->live_out()

  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, LiveInInPredLiveOutDifferentIndex) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb2);

  builder.StartBasicBlock(bb1);
  auto vreg1 = machine_ir.AllocVReg();
  auto vreg2 = machine_ir.AllocVReg();
  builder.Gen<MovqRegImm>(vreg1, 10);
  builder.Gen<MovqRegImm>(vreg2, 20);
  bb1->live_out().push_back(vreg1);
  bb1->live_out().push_back(vreg2);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  bb2->live_in().push_back(
      vreg2);  // vreg2 is at index 1 in bb1->live_out(), index 0 in bb2->live_in()

  EXPECT_TRUE(CheckSSA(&machine_ir, false));
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_InconsistentPhiState) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  auto vreg_phi = machine_ir.AllocVReg();
  auto vreg1 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg1, 1);
  bb1->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.Gen<Branch>(bb3);
  bb2->live_out().push_back(vreg_phi);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);

  EXPECT_FALSE(CheckSSA(&machine_ir, true));
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_NonPhiHasRegisterClass) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  auto vreg1 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg1, 1);
  bb1->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  bb2->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg1);

  EXPECT_FALSE(CheckSSA(&machine_ir, true));
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_PhiRegisterWrittenTwice) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  auto vreg_phi = machine_ir.AllocVReg();
  auto vreg1 = machine_ir.AllocVReg();
  auto vreg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg_phi, 10);  // Defines vreg_phi in bb1
  bb1->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegImm>(vreg2, 20);
  bb2->live_out().push_back(vreg2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);  // Defines vreg_phi via Phi function in bb3

  EXPECT_FALSE(CheckSSA(&machine_ir, true));
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_MixedPhi) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb_entry = machine_ir.NewBasicBlock();
  auto* bb_A = machine_ir.NewBasicBlock();
  auto* bb_B = machine_ir.NewBasicBlock();
  auto* bb_C = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_entry, bb_A);
  machine_ir.AddEdge(bb_entry, bb_B);
  machine_ir.AddEdge(bb_A, bb_C);
  machine_ir.AddEdge(bb_B, bb_C);
  machine_ir.AddEdge(bb_C, bb_C);

  MachineReg r_A = machine_ir.AllocVReg();
  MachineReg r_B = machine_ir.AllocVReg();
  MachineReg r_phi = machine_ir.AllocVReg();
  MachineReg use_C = machine_ir.AllocVReg();

  // entry: CondBranch to A or B
  builder.StartBasicBlock(bb_entry);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_A, bb_B, kMachineRegFLAGS);

  // A: defines r_A
  builder.StartBasicBlock(bb_A);
  builder.Gen<MovqRegImm>(r_A, 1);
  bb_A->live_out().push_back(r_A);
  builder.Gen<Branch>(bb_C);

  // B: defines r_B
  builder.StartBasicBlock(bb_B);
  builder.Gen<MovqRegImm>(r_B, 2);
  bb_B->live_out().push_back(r_B);
  builder.Gen<Branch>(bb_C);

  // C: live_in has r_phi
  // It uses r_phi
  // live_out has r_phi
  // Branch to C (backedge)
  builder.StartBasicBlock(bb_C);
  bb_C->live_in().push_back(r_phi);
  builder.Gen<MovqRegReg>(use_C, r_phi);
  bb_C->live_out().push_back(r_phi);
  builder.Gen<Branch>(bb_C);

  // Predecessors of C:
  // A: live_out has r_A (different from r_phi)
  // B: live_out has r_B (different from r_phi)
  // C: live_out has r_phi (same as r_phi)
  // This is a mixed Phi, which should be allowed in global SSA.
  EXPECT_TRUE(CheckSSA(&machine_ir, true));
}

TEST(LowerSSAInstructionsCheckTest, LiveOutNotFromLiveInOrDef) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg1 = machine_ir.AllocVReg();
  bb->live_out().push_back(vreg1);  // vreg1 is not in live_in and not defined in bb

  EXPECT_FALSE(CheckSSA(&machine_ir, false));
}

}  // namespace

}  // namespace berberis::x86_64
