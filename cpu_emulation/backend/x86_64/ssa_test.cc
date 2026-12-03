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
#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/backend/x86_64/machine_ir_builder.h"
#include "berberis/backend/x86_64/machine_ir_check.h"
#include "berberis/base/arena_alloc.h"
#include "berberis/guest_state/guest_addr.h"

namespace berberis::x86_64 {

namespace {

SSACheckStatus CheckLocalSSA(MachineIR* machine_ir) {
  return CheckSSA(machine_ir, /*is_global_ssa=*/false);
}

SSACheckStatus CheckGlobalSSA(MachineIR* machine_ir) {
  return CheckSSA(machine_ir, /*is_global_ssa=*/true);
}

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
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  bb->live_in().push_back(MachineRegs::kRAX);
  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSANonVRegInLiveIn);
}

TEST(LowerSSAInstructionsCheckTest, HardRegInLiveIns) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg = machine_ir.AllocVReg();

  bb->live_in().push_back(vreg);
  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSACheckSuccess);
  bb->live_in().push_back(vreg);
  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSADuplicateLiveIn);
}

TEST(LowerSSAInstructionsCheckTest, UseDefReg) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.Gen<AddqRegReg, kNoSSA>(vreg_dest, vreg_src, flags);

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSAUseDefReg);
}

TEST(LowerSSAInstructionsCheckTest, HardRegDefReg) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_src1 = machine_ir.AllocVReg();
  MachineReg vreg_src2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(MachineRegs::kRAX, vreg_src1, vreg_src2, flags);

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSANonVRegDef);
}

TEST(LowerSSAInstructionsCheckTest, HardRegUseReg) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, MachineRegs::kRAX, vreg_src, flags);

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSACheckSuccess);
}

TEST(LowerSSAInstructionsCheckTest, DoubleDefReg) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  MachineReg vreg_dest = machine_ir.AllocVReg();
  MachineReg vreg_src1 = machine_ir.AllocVReg();
  MachineReg vreg_src2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSADoubleDefReg);
}

TEST(LowerSSAInstructionsCheckTest, LiveInNotInPredLiveOut) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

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

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSALiveInNotInPredLiveOut);
}

TEST(LowerSSAInstructionsCheckTest, LiveInInPredLiveOutDifferentIndex) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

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

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSACheckSuccess);
}

// Verifies that a mixed Phi function state (where some incoming edges carry a different register
// and others pass through unchanged) is currently considered supported in global SSA.
// If we later decide to disallow mixed states and instead insert a dedicated basic block to carry
// the Phi-function for this corner case, this test documents the existing behavior that must be
// updated.
TEST(LowerSSAInstructionsCheckTest, GlobalSSA_InconsistentPhiState) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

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
  // Simulate an incoming definition for vreg_phi from an external predecessor reaching bb2.
  // We use live_in and pass it through to live_out rather than defining it in bb2 via an
  // instruction because in global SSA, a virtual register cannot be defined both by an instruction
  // (in bb2) and by a Phi node (at bb3's entry), which would trigger kSSAPhiRegisterWrittenTwice.
  // Passing it as a reaching definition allows us to test the mixed/inconsistent Phi state where
  // one predecessor (bb1) passes a distinct register (vreg1) while another predecessor (bb2)
  // already passes the Phi destination register (vreg_phi).
  bb2->live_in().push_back(vreg_phi);
  bb2->live_out().push_back(vreg_phi);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);
  bb3->live_in_reg_classes().push_back(&kGeneralReg64);

  EXPECT_EQ(CheckGlobalSSA(&machine_ir), kSSACheckSuccess);
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_PhiMissingRegisterClass) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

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
  builder.Gen<MovqRegImm>(vreg_phi, 2);
  bb2->live_out().push_back(vreg_phi);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);
  bb3->live_in_reg_classes().push_back(nullptr);  // Missing register class for Phi

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSAPhiMissingRegisterClass);
}

// Verifies that CheckSSA fails if a non-Phi live-in entry has a non-null register class.
// Non-Phi live-in entries represent simple live-in register propagation across control flow,
// so they should not have an associated Phi register class in live_in_reg_classes.
TEST(LowerSSAInstructionsCheckTest, GlobalSSA_NonPhiHasRegisterClass) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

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
  // Simulate an incoming definition for vreg1 from an external predecessor reaching bb2.
  // We use live_in and pass it through to live_out because defining it in bb2 via an instruction
  // would be a double definition (vreg1 is already defined in bb1).
  bb2->live_in().push_back(vreg1);
  bb2->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg1);
  bb3->live_in_reg_classes().push_back(&kGeneralReg64);  // Unexpected register class

  EXPECT_EQ(CheckGlobalSSA(&machine_ir), kSSANonPhiHasRegisterClass);
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_PhiRegisterWrittenTwice) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  auto vreg_phi = machine_ir.AllocVReg();
  auto vreg1 = machine_ir.AllocVReg();
  auto vreg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg1, 1);
  builder.Gen<MovqRegImm>(vreg_phi, 10);  // Defines vreg_phi in bb1
  bb1->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegImm>(vreg2, 20);
  bb2->live_out().push_back(vreg2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);  // Defines vreg_phi via Phi function in bb3
  bb3->live_in_reg_classes().push_back(&kGeneralReg64);

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSAPhiRegisterWrittenTwice);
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

  // C: live_in has r_phi (with reg class)
  // It uses r_phi
  // live_out has r_phi
  // Branch to C (backedge)
  builder.StartBasicBlock(bb_C);
  bb_C->live_in().push_back(r_phi);
  bb_C->live_in_reg_classes().push_back(&x86_64::kGeneralReg64);
  builder.Gen<MovqRegReg>(use_C, r_phi);
  bb_C->live_out().push_back(r_phi);
  builder.Gen<Branch>(bb_C);

  // Predecessors of C:
  // A: live_out has r_A (different from r_phi)
  // B: live_out has r_B (different from r_phi)
  // C: live_out has r_phi (same as r_phi)
  // This is a mixed Phi, which should be allowed in global SSA.
  EXPECT_EQ(CheckGlobalSSA(&machine_ir), kSSACheckSuccess);
}

TEST(LowerSSAInstructionsCheckTest, LocalSSA_LiveOutNotFromLiveInOrDef) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg1 = machine_ir.AllocVReg();
  bb->live_out().push_back(vreg1);  // vreg1 is not in live_in and not defined in bb

  EXPECT_EQ(CheckLocalSSA(&machine_ir), kSSALiveOutNotFromLiveInOrDef);
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_LiveOutNotFromLiveInOrDef) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg1 = machine_ir.AllocVReg();
  bb->live_out().push_back(vreg1);  // vreg1 is not in live_in and not defined in bb

  EXPECT_EQ(CheckGlobalSSA(&machine_ir), kSSALiveOutNotFromLiveInOrDef);
}

TEST(BuildSSATest, SingleDefNoRenaming) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb2);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(dest_vreg, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Because vreg is defined in only one basic block (defined_registers <= 1),
  // BuildSSA does no renaming and allocates no new registers.
  ASSERT_EQ(bb2->live_in().size(), 1U);
  EXPECT_EQ(bb2->live_in()[0], vreg);
  ASSERT_EQ(bb1->live_out().size(), 1U);
  EXPECT_EQ(bb1->live_out()[0], vreg);

  EXPECT_EQ(bb1->insn_list().front()->RegAt(0), vreg);
  EXPECT_EQ(bb2->insn_list().front()->RegAt(1), vreg);
}

TEST(BuildSSATest, SplitBlock_NoBlockArgumentsNeeded) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb0 = machine_ir.NewBasicBlock();
  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_vreg1 = machine_ir.AllocVReg();
  MachineReg dest_vreg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 10);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 20);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(dest_vreg1, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(dest_vreg2, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // bb1 is a split block (out_edges().size() == 2) branching to single-predecessor blocks bb2 and
  // bb3. Verify that live_out of bb1 flows directly into live_in of bb2 and bb3 without Phi
  // merging.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];
  EXPECT_NE(bb1_out, vreg);
  EXPECT_EQ((*bb1->insn_list().begin())->RegAt(0), bb1_out);

  ASSERT_EQ(bb2->live_in().size(), 1U);
  EXPECT_EQ(bb2->live_in()[0], bb1_out);

  ASSERT_EQ(bb3->live_in().size(), 1U);
  EXPECT_EQ(bb3->live_in()[0], bb1_out);
}

TEST(BuildSSATest, MergeBlock_ConflictingPredecessors_CreatesPhiArgument) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegImm>(vreg, 2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(dest_vreg, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // bb1 and bb2 both define vreg and merge into bb3.
  // Predecessors bring conflicting values, requiring a new Phi basic block argument in bb3.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];

  ASSERT_EQ(bb2->live_out().size(), 1U);
  MachineReg bb2_out = bb2->live_out()[0];

  EXPECT_NE(bb1_out, bb2_out);

  ASSERT_EQ(bb3->live_in().size(), 1U);
  MachineReg bb3_in = bb3->live_in()[0];

  EXPECT_NE(bb3_in, bb1_out);
  EXPECT_NE(bb3_in, bb2_out);
  EXPECT_EQ(bb3->insn_list().front()->RegAt(1), bb3_in);
}

TEST(BuildSSATest, MergeBlock_NoConflict_ReusesRegisterWithoutPhi) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb0 = machine_ir.NewBasicBlock();
  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 100);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(dest_vreg, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // bb3 is a merge block reached directly from bb1 and indirectly via bb2.
  // Because bb2 does not redefine vreg, both incoming edges bring the same register from bb1.
  // Verify that BuildSSA reuses that register without creating a new Phi basic block argument.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];

  ASSERT_EQ(bb2->live_in().size(), 1U);
  EXPECT_EQ(bb2->live_in()[0], bb1_out);
  ASSERT_EQ(bb2->live_out().size(), 1U);
  EXPECT_EQ(bb2->live_out()[0], bb1_out);

  ASSERT_EQ(bb3->live_in().size(), 1U);
  EXPECT_EQ(bb3->live_in()[0], bb1_out);
}

TEST(BuildSSATest, LoopCycle_NoPhiNeeded_ReusesRegister) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb0 = machine_ir.NewBasicBlock();
  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  auto* bb4 = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb2, bb3);
  machine_ir.AddEdge(bb2, bb4);
  machine_ir.AddEdge(bb3, bb2);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 5);
  builder.Gen<Branch>(bb2);

  // bb2 is a loop header receiving vreg from bb1 and bb3 (loop backedge).
  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(dest_vreg, vreg);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb3, bb4, kMachineRegFLAGS);

  // bb3 jumps back to bb2 without redefining vreg.
  builder.StartBasicBlock(bb3);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb4);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the loop cycle preserves and reuses the register from bb1 without allocating a Phi
  // argument.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];
  EXPECT_NE(bb1_out, vreg);

  ASSERT_EQ(bb2->live_in().size(), 1U);
  EXPECT_EQ(bb2->live_in()[0], bb1_out);

  ASSERT_EQ(bb3->live_in().size(), 1U);
  EXPECT_EQ(bb3->live_in()[0], bb1_out);
  ASSERT_EQ(bb3->live_out().size(), 1U);
  EXPECT_EQ(bb3->live_out()[0], bb1_out);
}

TEST(BuildSSATest, ChristmasTreeGarland_MultiplePromotions) {
  // Pathological "Christmas tree garland" test:
  // We construct a long chain of merge points where basic block arguments for `vreg_x` and
  // `vreg_y` undergo multiple rounds of promotion (`promoted_n` -> `promoted_m`) across the
  // LIFO stack without entering a `phi-function` state.
  //
  // Structure:
  // Top (`bb_top`) defines initial `vreg_x` and `vreg_y` (top of the tree) and branches to Tier 0.
  // In each Tier `i` (0 to kTiers-1):
  // - A split block branches to two single-predecessor blocks: `bb_bulb[i]` and `bb_trunk[i]`.
  // - `bb_bulb[i]` ("bulb") alternates: even tiers redefine `vreg_x`, odd tiers redefine `vreg_y`.
  // - `bb_trunk[i]` ("trunk") has no definitions (just passes both registers along).
  // - Both `bb_bulb[i]` and `bb_trunk[i]` meet at `bb_merge[i]`.
  // - `bb_merge[i]` then branches to Tier `i+1` (or to `bb_final` at the bottom of the garland).
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  const int kTiers = 6;
  auto* bb_top = machine_ir.NewBasicBlock();
  std::vector<MachineBasicBlock*> bb_bulb(kTiers);
  std::vector<MachineBasicBlock*> bb_trunk(kTiers);
  std::vector<MachineBasicBlock*> bb_merge(kTiers);
  for (int i = 0; i < kTiers; ++i) {
    bb_bulb[i] = machine_ir.NewBasicBlock();
    bb_trunk[i] = machine_ir.NewBasicBlock();
    bb_merge[i] = machine_ir.NewBasicBlock();
  }
  auto* bb_final = machine_ir.NewBasicBlock();

  // Connect edges.
  machine_ir.AddEdge(bb_top, bb_bulb[0]);
  machine_ir.AddEdge(bb_top, bb_trunk[0]);
  for (int i = 0; i < kTiers; ++i) {
    machine_ir.AddEdge(bb_bulb[i], bb_merge[i]);
    machine_ir.AddEdge(bb_trunk[i], bb_merge[i]);
    if (i < kTiers - 1) {
      machine_ir.AddEdge(bb_merge[i], bb_bulb[i + 1]);
      machine_ir.AddEdge(bb_merge[i], bb_trunk[i + 1]);
    } else {
      machine_ir.AddEdge(bb_merge[i], bb_final);
    }
  }

  MachineReg vreg_x = machine_ir.AllocVReg();
  MachineReg vreg_y = machine_ir.AllocVReg();
  MachineReg use_dest1 = machine_ir.AllocVReg();
  MachineReg use_dest2 = machine_ir.AllocVReg();
  MachineReg flags = machine_ir.AllocVReg();

  // Populate bb_top.
  builder.StartBasicBlock(bb_top);
  builder.Gen<MovqRegImm>(vreg_x, 100);
  builder.Gen<MovqRegImm>(vreg_y, 200);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_bulb[0], bb_trunk[0], kMachineRegFLAGS);

  // Populate tiers.
  for (int i = 0; i < kTiers; ++i) {
    builder.StartBasicBlock(bb_bulb[i]);
    if (i % 2 == 0) {
      builder.Gen<MovqRegImm>(vreg_x, 10 + i);
    } else {
      builder.Gen<MovqRegImm>(vreg_y, 20 + i);
    }
    builder.Gen<Branch>(bb_merge[i]);

    builder.StartBasicBlock(bb_trunk[i]);
    builder.Gen<Branch>(bb_merge[i]);

    builder.StartBasicBlock(bb_merge[i]);
    if (i < kTiers - 1) {
      builder.Gen<CondBranch>(
          CodeEmitter::Condition::kZero, bb_bulb[i + 1], bb_trunk[i + 1], kMachineRegFLAGS);
    } else {
      builder.Gen<Branch>(bb_final);
    }
  }

  // Populate bb_final.
  builder.StartBasicBlock(bb_final);
  builder.Gen<MovqRegReg>(use_dest1, vreg_x);
  builder.Gen<MovqRegReg>(use_dest2, vreg_y);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check (`CheckSSA` returns true).
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Verify each merge block (`bb_merge[i]`): each merge block meets exactly two paths (`bb_bulb[i]`
  // and `bb_trunk[i]`). Exactly one register argument has conflicting predecessor live_out values
  // (`phi-function` state, where `live_in_reg_classes()` is non-null), and exactly one argument is
  // cleanly forwarded without conflict (`promotion` state, where predecessor live_outs match
  // live_in and `live_in_reg_classes()` is nullptr).
  auto IsLiveOutSameAsLiveIn = [](MachineEdge* edge, size_t index) {
    return edge->src()->live_out().at(index) == edge->dst()->live_in().at(index);
  };

  for (int i = 0; i < kTiers; ++i) {
    ASSERT_EQ(bb_merge[i]->live_in().size(), 2U);
    for (size_t vreg_index : {/* x */ 0, /* y */ 1}) {
      bool is_phi = false;
      for (auto* edge : bb_merge[i]->in_edges()) {
        if (!IsLiveOutSameAsLiveIn(edge, vreg_index)) {
          is_phi = true;
          break;
        }
      }
      if (is_phi) {
        ASSERT_LT(vreg_index, bb_merge[i]->live_in_reg_classes().size());
        EXPECT_NE(bb_merge[i]->live_in_reg_classes().at(vreg_index), nullptr);
      } else {
        if (vreg_index < bb_merge[i]->live_in_reg_classes().size()) {
          EXPECT_EQ(bb_merge[i]->live_in_reg_classes().at(vreg_index), nullptr);
        }
      }
      EXPECT_EQ(is_phi, (i % 2 == static_cast<int>(vreg_index)));
    }
  }
  ASSERT_EQ(bb_final->live_in().size(), 2U);
  EXPECT_NE(bb_final->live_in()[0], vreg_x);
}

TEST(BuildSSATest, DoublePromotion_ReusesPhiRegister) {
  const auto& kGeneralReg8 = kRegisterClass<device_arch_info::GeneralReg8>;
  const auto& kGeneralReg16 = kRegisterClass<device_arch_info::GeneralReg16>;
  const auto& kGeneralReg32 = kRegisterClass<device_arch_info::GeneralReg32>;

  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  // Control flow graph:
  //
  //           [bb_top]
  //          /        \
  //         v          v
  //      [bb_C]    [bb_top2]
  //      (32bit)   /       \
  //        |      v         v
  //        |   [bb_B]     [bb_A]
  //        |  (16bit)     (8bit)
  //        \    /           |
  //         v  v            |
  //        [bb_D]           |
  //           \             v
  //            +-------> [bb_E]
  //                        |
  //                        v
  //                     [bb_exit]
  //
  // We create basic blocks in an order such that when Step 2 scans blocks and pushes merge
  // jobs, C is processed first, then B, then A. Because Step 3 processes merge jobs in LIFO
  // order (stack), A's merge job at E will be processed first (creating a Phi at E with 8-bit
  // class), then B's merge job at D will be processed (creating a Phi at D with 16-bit class
  // and pushing a 16-bit promotion job to E), then E is promoted from 8-bit to 16-bit, and finally
  // C's merge job promotes D to 32-bit and pushes a 32-bit promotion job to E, promoting E from
  // 16-bit to 32-bit.
  auto* bb_top = machine_ir.NewBasicBlock();
  auto* bb_top2 = machine_ir.NewBasicBlock();
  auto* bb_C = machine_ir.NewBasicBlock();
  auto* bb_B = machine_ir.NewBasicBlock();
  auto* bb_A = machine_ir.NewBasicBlock();
  auto* bb_D = machine_ir.NewBasicBlock();
  auto* bb_E = machine_ir.NewBasicBlock();
  auto* bb_exit = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_top, bb_C);
  machine_ir.AddEdge(bb_top, bb_top2);
  machine_ir.AddEdge(bb_top2, bb_B);
  machine_ir.AddEdge(bb_top2, bb_A);
  machine_ir.AddEdge(bb_C, bb_D);
  machine_ir.AddEdge(bb_B, bb_D);
  machine_ir.AddEdge(bb_D, bb_E);
  machine_ir.AddEdge(bb_A, bb_E);
  machine_ir.AddEdge(bb_E, bb_exit);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_reg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb_top);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_C, bb_top2, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_top2);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_B, bb_A, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_C);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg32>);
  builder.Gen<Branch>(bb_D);

  builder.StartBasicBlock(bb_B);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg16>);
  builder.Gen<Branch>(bb_D);

  builder.StartBasicBlock(bb_A);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Branch>(bb_E);

  builder.StartBasicBlock(bb_D);
  builder.Gen<Branch>(bb_E);

  builder.StartBasicBlock(bb_E);
  builder.Gen<Branch>(bb_exit);

  builder.StartBasicBlock(bb_exit);
  builder.Gen<Copy>(dest_reg, vreg, kMeta<&kGeneralReg32>);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Both D and E must have Phi functions.
  ASSERT_EQ(bb_D->live_in().size(), 1U);
  EXPECT_NE(bb_D->live_in_reg_classes()[0], nullptr);
  EXPECT_EQ(bb_D->live_in_reg_classes()[0], &kGeneralReg32);

  ASSERT_EQ(bb_E->live_in().size(), 1U);
  EXPECT_NE(bb_E->live_in_reg_classes()[0], nullptr);
  EXPECT_EQ(bb_E->live_in_reg_classes()[0], &kGeneralReg32);

  // Because E's Phi register was initially created when processing A's 8-bit merge job (before
  // D's Phi register was created when processing B's 16-bit merge job), and because subsequent
  // promotions of E (to 16-bit and 32-bit) reuse the existing Phi register without reallocating
  // a new virtual register, E's Phi register index must be smaller than D's Phi register index.
  // Without the `already_phi` register reuse optimization, E would be reallocated on promotion
  // and would end up with a larger register index than D.
  EXPECT_LT(bb_E->live_in()[0].GetVRegIndex(), bb_D->live_in()[0].GetVRegIndex());
}

TEST(BuildSSATest, TwoReg8_ConvergeToReg8) {
  const auto& kGeneralReg8 = kRegisterClass<device_arch_info::GeneralReg8>;

  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  // Control flow graph:
  //
  //         [bb_top]
  //        /        \
  //       v          v
  //    [bb_left]  [bb_right]
  //     (8-bit)    (8-bit)
  //       \          /
  //        v        v
  //        [bb_merge]
  //            |
  //            v
  //        [bb_exit]

  auto* bb_top = machine_ir.NewBasicBlock();
  auto* bb_left = machine_ir.NewBasicBlock();
  auto* bb_right = machine_ir.NewBasicBlock();
  auto* bb_merge = machine_ir.NewBasicBlock();
  auto* bb_exit = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_top, bb_left);
  machine_ir.AddEdge(bb_top, bb_right);
  machine_ir.AddEdge(bb_left, bb_merge);
  machine_ir.AddEdge(bb_right, bb_merge);
  machine_ir.AddEdge(bb_merge, bb_exit);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_reg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb_top);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_left, bb_right, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_left);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Branch>(bb_merge);

  builder.StartBasicBlock(bb_right);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Branch>(bb_merge);

  builder.StartBasicBlock(bb_merge);
  builder.Gen<Branch>(bb_exit);

  builder.StartBasicBlock(bb_exit);
  builder.Gen<Copy>(dest_reg, vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  ASSERT_EQ(bb_merge->live_in().size(), 1U);
  EXPECT_NE(bb_merge->live_in_reg_classes()[0], nullptr);
  EXPECT_EQ(bb_merge->live_in_reg_classes()[0], &kGeneralReg8);
}

TEST(BuildSSATest, MergeWithSelfLoop) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb_entry = machine_ir.NewBasicBlock();
  auto* bb_A = machine_ir.NewBasicBlock();
  auto* bb_B = machine_ir.NewBasicBlock();
  auto* bb_C = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_entry, bb_A);
  machine_ir.AddEdge(bb_entry, bb_B);
  machine_ir.AddEdge(bb_A, bb_C);
  machine_ir.AddEdge(bb_B, bb_C);
  machine_ir.AddEdge(bb_C, bb_C);

  MachineReg r = machine_ir.AllocVReg();
  MachineReg use_C = machine_ir.AllocVReg();

  // entry: CondBranch to A or B
  builder.StartBasicBlock(bb_entry);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_A, bb_B, kMachineRegFLAGS);

  // A: defines r
  builder.StartBasicBlock(bb_A);
  builder.Gen<MovqRegImm>(r, 1);
  builder.Gen<Branch>(bb_C);

  // B: defines r
  builder.StartBasicBlock(bb_B);
  builder.Gen<MovqRegImm>(r, 2);
  builder.Gen<Branch>(bb_C);

  // C: uses r, Branch to C (backedge)
  builder.StartBasicBlock(bb_C);
  builder.Gen<MovqRegReg>(use_C, r);
  builder.Gen<Branch>(bb_C);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Verify that bb_C has a Phi function.
  ASSERT_EQ(bb_C->live_in().size(), 1U);
  MachineReg C_in = bb_C->live_in()[0];

  // The Phi register must be different from predecessor live_outs (except C itself!).
  EXPECT_NE(C_in, bb_A->live_out()[0]);
  EXPECT_NE(C_in, bb_B->live_out()[0]);
  EXPECT_EQ(C_in, bb_C->live_out()[0]);  // C's live_out is the Phi itself

  // And the live_in_reg_classes must be non-null for the Phi.
  ASSERT_EQ(bb_C->live_in_reg_classes().size(), 1U);
  EXPECT_NE(bb_C->live_in_reg_classes()[0], nullptr);
}

TEST(BuildSSATest, LoopWithRedefinition) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb_entry = machine_ir.NewBasicBlock();
  auto* bb_header = machine_ir.NewBasicBlock();
  auto* bb_body = machine_ir.NewBasicBlock();
  auto* bb_exit = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_entry, bb_header);
  machine_ir.AddEdge(bb_header, bb_body);
  machine_ir.AddEdge(bb_body, bb_header);
  machine_ir.AddEdge(bb_header, bb_exit);

  MachineReg r = machine_ir.AllocVReg();
  MachineReg use_header = machine_ir.AllocVReg();

  // entry: defines r
  builder.StartBasicBlock(bb_entry);
  builder.Gen<MovqRegImm>(r, 1);
  builder.Gen<Branch>(bb_header);

  // header: uses r, CondBranch to body or exit
  builder.StartBasicBlock(bb_header);
  builder.Gen<MovqRegReg>(use_header, r);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_body, bb_exit, kMachineRegFLAGS);

  // body: redefines r, branch to header
  builder.StartBasicBlock(bb_body);
  builder.Gen<MovqRegImm>(r, 2);
  builder.Gen<Branch>(bb_header);

  // exit
  builder.StartBasicBlock(bb_exit);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Verify that bb_header has a Phi function.
  ASSERT_EQ(bb_header->live_in().size(), 1U);
  MachineReg header_in = bb_header->live_in()[0];

  // The Phi register must be different from predecessor live_outs.
  EXPECT_NE(header_in, bb_entry->live_out()[0]);
  EXPECT_NE(header_in, bb_body->live_out()[0]);

  // And the live_in_reg_classes must be non-null for the Phi.
  ASSERT_EQ(bb_header->live_in_reg_classes().size(), 1U);
  EXPECT_NE(bb_header->live_in_reg_classes()[0], nullptr);
}

TEST(BuildSSATest, IrreducibleLoop) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb_entry = machine_ir.NewBasicBlock();
  auto* bb_A = machine_ir.NewBasicBlock();
  auto* bb_B = machine_ir.NewBasicBlock();
  auto* bb_C = machine_ir.NewBasicBlock();
  auto* bb_D = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_entry, bb_A);
  machine_ir.AddEdge(bb_entry, bb_B);
  machine_ir.AddEdge(bb_A, bb_C);
  machine_ir.AddEdge(bb_B, bb_D);
  machine_ir.AddEdge(bb_C, bb_D);
  machine_ir.AddEdge(bb_D, bb_C);

  MachineReg r = machine_ir.AllocVReg();
  MachineReg use_C = machine_ir.AllocVReg();
  MachineReg use_D = machine_ir.AllocVReg();

  // entry: CondBranch to A or B
  builder.StartBasicBlock(bb_entry);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_A, bb_B, kMachineRegFLAGS);

  // A: defines r
  builder.StartBasicBlock(bb_A);
  builder.Gen<MovqRegImm>(r, 1);
  builder.Gen<Branch>(bb_C);

  // B: defines r
  builder.StartBasicBlock(bb_B);
  builder.Gen<MovqRegImm>(r, 2);
  builder.Gen<Branch>(bb_D);

  // C: uses r, branch to D
  builder.StartBasicBlock(bb_C);
  builder.Gen<MovqRegReg>(use_C, r);
  builder.Gen<Branch>(bb_D);

  // D: uses r, Branch to C (backedge)
  builder.StartBasicBlock(bb_D);
  builder.Gen<MovqRegReg>(use_D, r);
  builder.Gen<Branch>(bb_C);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Verify that both bb_C and bb_D have Phi functions.
  ASSERT_EQ(bb_C->live_in().size(), 1U);
  MachineReg C_in = bb_C->live_in()[0];
  ASSERT_EQ(bb_D->live_in().size(), 1U);
  MachineReg D_in = bb_D->live_in()[0];

  // The Phi registers must be different from predecessor live_outs.
  EXPECT_NE(C_in, bb_A->live_out()[0]);
  EXPECT_NE(C_in, bb_D->live_out()[0]);

  EXPECT_NE(D_in, bb_B->live_out()[0]);
  EXPECT_NE(D_in, bb_C->live_out()[0]);

  // And they must have reg classes.
  ASSERT_EQ(bb_C->live_in_reg_classes().size(), 1U);
  EXPECT_NE(bb_C->live_in_reg_classes()[0], nullptr);
  ASSERT_EQ(bb_D->live_in_reg_classes().size(), 1U);
  EXPECT_NE(bb_D->live_in_reg_classes()[0], nullptr);
}

TEST(BuildSSATest, DuplicateDefsInSameBlock) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();

  MachineReg r = machine_ir.AllocVReg();
  MachineReg use_r = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<MovqRegImm>(r, 1);
  builder.Gen<MovqRegImm>(r, 2);  // Duplicate def in same block
  builder.Gen<MovqRegReg>(use_r, r);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // The second definition must have been renamed.
  auto insn_it = bb->insn_list().begin();
  MachineReg def1 = (*insn_it)->RegAt(0);

  ++insn_it;
  MachineReg def2 = (*insn_it)->RegAt(0);
  EXPECT_NE(def1, def2);

  // Use of r should use the second def (def2).
  ++insn_it;
  MachineReg use = (*insn_it)->RegAt(1);
  EXPECT_EQ(use, def2);
}

// Note: While realistic MachineIR graphs generated by frontend translation passes always begin with
// a pre-loop/entry block (as tested in MergeWithSelfLoop and LoopWithRedefinition), this test
// ensures that BuildSSA correctly handles even standalone single-block self-loop control flow
// graphs.
TEST(BuildSSATest, SelfLoopNonsense) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb, bb);

  MachineReg x = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<MovqRegReg>(x, x);
  builder.Gen<MovqRegReg>(x, x);
  builder.Gen<Branch>(bb);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  ASSERT_EQ(bb->live_in().size(), 1U);
  MachineReg x_2 = bb->live_in()[0];

  ASSERT_EQ(bb->live_out().size(), 1U);
  EXPECT_EQ(bb->live_out()[0], x_2);

  auto insn_it = bb->insn_list().begin();

  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegReg);
  MachineReg def1 = (*insn_it)->RegAt(0);
  MachineReg use1 = (*insn_it)->RegAt(1);
  EXPECT_EQ(use1, x_2);

  ++insn_it;
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegReg);
  MachineReg def2 = (*insn_it)->RegAt(0);
  MachineReg use2 = (*insn_it)->RegAt(1);
  EXPECT_EQ(def2, x_2);
  EXPECT_EQ(use2, def1);

  EXPECT_NE(def1, x_2);
}

// When a Phi function is installed at a merge point during Step 3 of BuildSSA, that Phi function
// acts as a brand new definition for the register. We must propagate this new Phi register
// downstream to all subsequent basic blocks and merge points. In particular, downstream merge
// points may be reached by paths carrying either the newly created Phi register ('to') or pre-Phi
// registers ('from'). Therefore, when propagating in Step 3, we must allow both ('from' and 'to')
// on incoming edges to merge blocks. This test verifies that if we only allow 'from' in Step 3,
// propagation prematurely stops and fails to install secondary Phi nodes at downstream merge
// points.
TEST(BuildSSATest, ReintroduceMergePointsInStep3) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb_top0 = machine_ir.NewBasicBlock();
  auto* bb_top = machine_ir.NewBasicBlock();
  auto* bb_A1 = machine_ir.NewBasicBlock();
  auto* bb_upstream = machine_ir.NewBasicBlock();
  auto* bb_C = machine_ir.NewBasicBlock();
  auto* bb_D = machine_ir.NewBasicBlock();
  auto* bb_downstream = machine_ir.NewBasicBlock();
  auto* bb_exit = machine_ir.NewBasicBlock();
  auto* bb_E = machine_ir.NewBasicBlock();
  auto* bb_A2 = machine_ir.NewBasicBlock();

  // Control flow graph structure:
  //               bb_top0
  //              /       \
  //          bb_top     bb_E (def r=50)
  //          /    \       |
  //  (def r=10)   (def r=20)
  //     bb_A1       bb_A2 |
  //          \     /      |
  //        bb_upstream    |
  //          /     \      |
  //       bb_C     bb_D <-+
  //          \     /
  //       bb_downstream
  //            |
  //         bb_exit (use r)
  machine_ir.AddEdge(bb_top0, bb_top);
  machine_ir.AddEdge(bb_top0, bb_E);
  machine_ir.AddEdge(bb_top, bb_A1);
  machine_ir.AddEdge(bb_top, bb_A2);
  machine_ir.AddEdge(bb_A1, bb_upstream);
  machine_ir.AddEdge(bb_A2, bb_upstream);
  machine_ir.AddEdge(bb_upstream, bb_C);
  machine_ir.AddEdge(bb_upstream, bb_D);
  machine_ir.AddEdge(bb_E, bb_D);
  machine_ir.AddEdge(bb_C, bb_downstream);
  machine_ir.AddEdge(bb_D, bb_downstream);
  machine_ir.AddEdge(bb_downstream, bb_exit);

  MachineReg r = machine_ir.AllocVReg();
  MachineReg dest_r = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb_top0);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_top, bb_E, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_top);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_A1, bb_A2, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_A1);
  builder.Gen<MovqRegImm>(r, 10);
  builder.Gen<Branch>(bb_upstream);

  builder.StartBasicBlock(bb_upstream);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_C, bb_D, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_C);
  builder.Gen<Branch>(bb_downstream);

  builder.StartBasicBlock(bb_D);
  builder.Gen<Branch>(bb_downstream);

  builder.StartBasicBlock(bb_downstream);
  builder.Gen<Branch>(bb_exit);

  builder.StartBasicBlock(bb_exit);
  builder.Gen<MovqRegReg>(dest_r, r);
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb_E);
  builder.Gen<MovqRegImm>(r, 50);
  builder.Gen<Branch>(bb_D);

  builder.StartBasicBlock(bb_A2);
  builder.Gen<MovqRegImm>(r, 20);
  builder.Gen<Branch>(bb_upstream);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Upstream, downstream, and D merge blocks must have Phi functions.
  ASSERT_EQ(bb_upstream->live_in().size(), 1U);
  EXPECT_NE(bb_upstream->live_in_reg_classes()[0], nullptr);
  ASSERT_EQ(bb_downstream->live_in().size(), 1U);
  EXPECT_NE(bb_downstream->live_in_reg_classes()[0], nullptr);
  ASSERT_EQ(bb_D->live_in().size(), 1U);
  EXPECT_NE(bb_D->live_in_reg_classes()[0], nullptr);
}

// This test constructs a control flow graph with two cascading merge blocks (bb_M and bb_N):
//
//           [bb_entry]
//          /    |     \
//         v     v      v
// [bb_def8_1] [bb_def32] [bb_def8_2]
//       \       /          |
//        v     v           |
//        [bb_M]            |
//           \              v
//            +-------> [bb_N]
//                        |
//                        v
//                     [bb_exit]
//
// In this graph:
// - bb_M merges an 8-bit definition (bb_def8_1) and a 32-bit definition (bb_def32), promoting
//   bb_M's live_in register class to 32-bit.
// - bb_N merges bb_M with another 8-bit definition (bb_def8_2).
// - When Step 2 scans blocks, bb_N's merge job from bb_def8_2 is enqueued first with an 8-bit
//   register class.
// - CRITICAL INSIGHT: Because register class merging occurs lazily when ProcessMergePointJob is
//   pulled from the LIFO stack, merge blocks must enqueue jobs in `merge_point_jobs`
//   unconditionally — even when linear register renaming does not propagate past the merge block.
// - When bb_M's register class is subsequently promoted to 32-bit during Step 3, the promoted
//   32-bit class must be pushed to downstream merge block bb_N so that when its job is pulled
//   from the stack, bb_N's live_in_reg_class is lazily merged and correctly promoted to 32-bit.
TEST(BuildSSATest, Step3_LIFO_Order_Propagates_Promoted_RegClass) {
  const auto& kGeneralReg8 = kRegisterClass<device_arch_info::GeneralReg8>;
  const auto& kGeneralReg32 = kRegisterClass<device_arch_info::GeneralReg32>;

  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb_entry = machine_ir.NewBasicBlock();
  auto* bb_def8_1 = machine_ir.NewBasicBlock();
  auto* bb_def32 = machine_ir.NewBasicBlock();
  auto* bb_def8_2 = machine_ir.NewBasicBlock();
  auto* bb_M = machine_ir.NewBasicBlock();
  auto* bb_N = machine_ir.NewBasicBlock();
  auto* bb_exit = machine_ir.NewBasicBlock();

  machine_ir.AddEdge(bb_entry, bb_def8_1);
  machine_ir.AddEdge(bb_entry, bb_def32);
  machine_ir.AddEdge(bb_entry, bb_def8_2);

  machine_ir.AddEdge(bb_def8_1, bb_M);
  machine_ir.AddEdge(bb_def32, bb_M);

  machine_ir.AddEdge(bb_M, bb_N);
  machine_ir.AddEdge(bb_def8_2, bb_N);

  machine_ir.AddEdge(bb_N, bb_exit);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg dest_reg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb_entry);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def8_1, bb_def32, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_def8_1);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Branch>(bb_M);

  builder.StartBasicBlock(bb_def32);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg32>);
  builder.Gen<Branch>(bb_M);

  builder.StartBasicBlock(bb_def8_2);
  builder.Gen<PseudoDefReg>(vreg, kMeta<&kGeneralReg8>);
  builder.Gen<Branch>(bb_N);

  builder.StartBasicBlock(bb_M);
  builder.Gen<Branch>(bb_N);

  builder.StartBasicBlock(bb_N);
  builder.Gen<Branch>(bb_exit);

  builder.StartBasicBlock(bb_exit);
  builder.Gen<Copy>(dest_reg, vreg, kMeta<&kGeneralReg32>);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  ASSERT_EQ(bb_N->live_in().size(), 1U);
  EXPECT_NE(bb_N->live_in_reg_classes()[0], nullptr);
  EXPECT_EQ(bb_N->live_in_reg_classes()[0], &kGeneralReg32);
}

TEST(BuildSSATest, PathologicalMergeConflict) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  // This graph highlighted a deficiency in a prior implementation of merge point detection.

  // Symmetrical graph with 3 definitions on both paths.
  auto* bb_entry0 = machine_ir.NewBasicBlock();
  auto* bb_entry1 = machine_ir.NewBasicBlock();
  auto* bb_entry2 = machine_ir.NewBasicBlock();
  auto* bb_entry3 = machine_ir.NewBasicBlock();
  auto* bb_entry4 = machine_ir.NewBasicBlock();

  auto* bb_def1 = machine_ir.NewBasicBlock();
  auto* bb_def2 = machine_ir.NewBasicBlock();
  auto* bb_def3 = machine_ir.NewBasicBlock();
  auto* bb_def4 = machine_ir.NewBasicBlock();
  auto* bb_def2_3 = machine_ir.NewBasicBlock();
  auto* bb_def1_3 = machine_ir.NewBasicBlock();

  auto* bb_mid1 = machine_ir.NewBasicBlock();
  auto* bb_mid1_2 = machine_ir.NewBasicBlock();
  auto* bb_mid2 = machine_ir.NewBasicBlock();
  auto* bb_mid2_2 = machine_ir.NewBasicBlock();
  auto* bb_pred1 = machine_ir.NewBasicBlock();
  auto* bb_pred2 = machine_ir.NewBasicBlock();
  auto* bb_dest = machine_ir.NewBasicBlock();

  // Control flow graph visualization:
  //
  //                       entry0
  //                      /      \
  //                  def1        entry1
  //                    |        /      \
  //                    |    def2        entry2
  //                    |     /         /      \
  //                  mid1 <-/      def3        entry3
  //                    |             |        /      \
  //                    |             |    def4        entry4
  //                    |             |     /         /      \
  //                    |           mid2 <-/      def1_3    def2_3
  //                    |             |             |          |
  //                  mid1_2 <---------------------/           |
  //                    |             |                        |
  //                    |           mid2_2 <------------------/
  //                    |             |
  //                  pred1         pred2
  //                    \             /
  //                     \           /
  //                         dest

  // Chain of entry branches (at most 2 out-edges per block)
  machine_ir.AddEdge(bb_entry0, bb_def1);
  machine_ir.AddEdge(bb_entry0, bb_entry1);
  machine_ir.AddEdge(bb_entry1, bb_def2);
  machine_ir.AddEdge(bb_entry1, bb_entry2);
  machine_ir.AddEdge(bb_entry2, bb_def3);
  machine_ir.AddEdge(bb_entry2, bb_entry3);
  machine_ir.AddEdge(bb_entry3, bb_def4);
  machine_ir.AddEdge(bb_entry3, bb_entry4);
  machine_ir.AddEdge(bb_entry4, bb_def1_3);
  machine_ir.AddEdge(bb_entry4, bb_def2_3);

  // Path 1
  machine_ir.AddEdge(bb_def1, bb_mid1);
  machine_ir.AddEdge(bb_def2, bb_mid1);
  machine_ir.AddEdge(bb_mid1, bb_mid1_2);
  machine_ir.AddEdge(bb_def1_3, bb_mid1_2);
  machine_ir.AddEdge(bb_mid1_2, bb_pred1);
  machine_ir.AddEdge(bb_pred1, bb_dest);

  // Path 2
  machine_ir.AddEdge(bb_def3, bb_mid2);
  machine_ir.AddEdge(bb_def4, bb_mid2);
  machine_ir.AddEdge(bb_mid2, bb_mid2_2);
  machine_ir.AddEdge(bb_def2_3, bb_mid2_2);
  machine_ir.AddEdge(bb_mid2_2, bb_pred2);
  machine_ir.AddEdge(bb_pred2, bb_dest);

  MachineReg r = machine_ir.AllocVReg();
  MachineReg use_dest = machine_ir.AllocVReg();

  // Populate bb_entry chain
  builder.StartBasicBlock(bb_entry0);
  builder.Gen<MovqRegImm>(r, 0);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def1, bb_entry1, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_entry1);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def2, bb_entry2, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_entry2);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def3, bb_entry3, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_entry3);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def4, bb_entry4, kMachineRegFLAGS);

  builder.StartBasicBlock(bb_entry4);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb_def1_3, bb_def2_3, kMachineRegFLAGS);

  // Populate def blocks (redefine r)
  builder.StartBasicBlock(bb_def1);
  builder.Gen<MovqRegImm>(r, 1);
  builder.Gen<Branch>(bb_mid1);

  builder.StartBasicBlock(bb_def2);
  builder.Gen<MovqRegImm>(r, 2);
  builder.Gen<Branch>(bb_mid1);

  builder.StartBasicBlock(bb_def3);
  builder.Gen<MovqRegImm>(r, 3);
  builder.Gen<Branch>(bb_mid2);

  builder.StartBasicBlock(bb_def4);
  builder.Gen<MovqRegImm>(r, 4);
  builder.Gen<Branch>(bb_mid2);

  builder.StartBasicBlock(bb_def2_3);
  builder.Gen<MovqRegImm>(r, 12);
  builder.Gen<Branch>(bb_mid2_2);

  builder.StartBasicBlock(bb_def1_3);
  builder.Gen<MovqRegImm>(r, 5);
  builder.Gen<Branch>(bb_mid1_2);

  // Populate mid/pred blocks (just pass r)
  builder.StartBasicBlock(bb_mid1);
  builder.Gen<Branch>(bb_mid1_2);

  builder.StartBasicBlock(bb_mid1_2);
  builder.Gen<Branch>(bb_pred1);

  builder.StartBasicBlock(bb_mid2);
  builder.Gen<Branch>(bb_mid2_2);

  builder.StartBasicBlock(bb_mid2_2);
  builder.Gen<Branch>(bb_pred2);

  builder.StartBasicBlock(bb_pred1);
  builder.Gen<Branch>(bb_dest);

  builder.StartBasicBlock(bb_pred2);
  builder.Gen<Branch>(bb_dest);

  // Populate bb_dest (uses r)
  builder.StartBasicBlock(bb_dest);
  builder.Gen<MovqRegReg>(use_dest, r);
  builder.Gen<Jump>(kNullGuestAddr);

  EXPECT_EQ(CheckMachineIR(machine_ir), kMachineIRCheckSuccess);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // Verify that the resulting IR passes SSA check
  EXPECT_EQ(CheckSSA(&machine_ir, true), kSSACheckSuccess);

  // Verify that bb_dest has a Phi function merging the two paths.
  ASSERT_EQ(bb_dest->live_in().size(), 1U);
  MachineReg dest_in = bb_dest->live_in()[0];

  // The Phi register must be different from predecessor live_outs.
  EXPECT_NE(dest_in, bb_pred1->live_out()[0]);
  EXPECT_NE(dest_in, bb_pred2->live_out()[0]);

  // And the live_in_reg_classes must be non-null for the Phi.
  ASSERT_EQ(bb_dest->live_in_reg_classes().size(), 1U);
  EXPECT_NE(bb_dest->live_in_reg_classes()[0], nullptr);
}

}  // namespace

}  // namespace berberis::x86_64
