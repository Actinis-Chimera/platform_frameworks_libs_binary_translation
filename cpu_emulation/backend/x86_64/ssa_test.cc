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

bool CheckLocalSSA(MachineIR* machine_ir) {
  return CheckSSA(machine_ir, /*is_global_ssa=*/false);
}

bool CheckGlobalSSA(MachineIR* machine_ir) {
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
  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
}

TEST(LowerSSAInstructionsCheckTest, HardRegInLiveIns) {
  Arena arena;
  MachineIR machine_ir(&arena);

  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg = machine_ir.AllocVReg();

  bb->live_in().push_back(vreg);
  EXPECT_TRUE(CheckLocalSSA(&machine_ir));
  bb->live_in().push_back(vreg);
  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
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

  builder.StartBasicBlock(bb);
  builder.Gen<AddqRegReg, kNoSSA>(vreg_dest, vreg_src, flags);

  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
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

  builder.StartBasicBlock(bb);
  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(MachineRegs::kRAX, vreg_src1, vreg_src2, flags);

  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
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

  builder.StartBasicBlock(bb);
  // Note: we allow “use” for hardware register to access stack with bp, context with bp and so on.
  // But all “def” registers should be vregs before lowering.
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, MachineRegs::kRAX, vreg_src, flags);

  EXPECT_TRUE(CheckLocalSSA(&machine_ir));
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

  builder.StartBasicBlock(bb);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);
  builder.Gen<AddqRegReg, kSSA>(vreg_dest, vreg_src1, vreg_src2, flags);

  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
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

  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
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

  EXPECT_TRUE(CheckLocalSSA(&machine_ir));
}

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
  builder.Gen<Branch>(bb3);
  bb2->live_out().push_back(vreg_phi);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg_phi);

  EXPECT_FALSE(CheckSSA(&machine_ir, true));
}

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
  bb2->live_out().push_back(vreg1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  bb3->live_in().push_back(vreg1);

  EXPECT_FALSE(CheckSSA(&machine_ir, true));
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
  EXPECT_TRUE(CheckGlobalSSA(&machine_ir));
}

TEST(LowerSSAInstructionsCheckTest, LocalSSA_LiveOutNotFromLiveInOrDef) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg1 = machine_ir.AllocVReg();
  bb->live_out().push_back(vreg1);  // vreg1 is not in live_in and not defined in bb

  EXPECT_FALSE(CheckLocalSSA(&machine_ir));
}

TEST(LowerSSAInstructionsCheckTest, GlobalSSA_LiveOutNotFromLiveInOrDef) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  auto vreg1 = machine_ir.AllocVReg();
  bb->live_out().push_back(vreg1);  // vreg1 is not in live_in and not defined in bb

  EXPECT_FALSE(CheckGlobalSSA(&machine_ir));
}

TEST(BuildSSATest, SingleDefNoRenaming) {
  Arena arena;
  MachineIR machine_ir(&arena);
  MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb1, bb2);

  MachineReg vreg = machine_ir.AllocVReg();
  MachineReg use_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(use_vreg, vreg);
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
  MachineReg use_vreg1 = machine_ir.AllocVReg();
  MachineReg use_vreg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 10);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 20);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(use_vreg1, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(use_vreg2, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // bb1 is a split block (out_edges().size() == 2) branching to single-predecessor blocks bb2 and
  // bb3. Verify that live_out of bb1 flows directly into live_in of bb2 and bb3 without Phi
  // merging.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];
  EXPECT_EQ(bb1_out, vreg);  // BuildSSA is dummy and doesn't build SSA yet.

  ASSERT_EQ(bb2->live_in().size(), 1U);
  EXPECT_EQ(bb2->live_in()[0], vreg);

  ASSERT_EQ(bb3->live_in().size(), 1U);
  EXPECT_EQ(bb3->live_in()[0], vreg);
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
  MachineReg use_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 1);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegImm>(vreg, 2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(use_vreg, vreg);
  builder.Gen<Jump>(kNullGuestAddr);

  BuildLiveInsLiveOuts(&machine_ir);
  BuildSSA(&machine_ir);

  // bb1 and bb2 both define vreg and merge into bb3.
  // Predecessors bring conflicting values, requiring a new Phi basic block argument in bb3.
  ASSERT_EQ(bb1->live_out().size(), 1U);
  MachineReg bb1_out = bb1->live_out()[0];

  ASSERT_EQ(bb2->live_out().size(), 1U);
  MachineReg bb2_out = bb2->live_out()[0];

  EXPECT_EQ(bb1_out, bb2_out);  // BuildSSA is dummy and doesn't build SSA yet.

  ASSERT_EQ(bb3->live_in().size(), 1U);
  MachineReg bb3_in = bb3->live_in()[0];

  EXPECT_EQ(bb3_in, bb1_out);  // BuildSSA is dummy and doesn't build SSA yet.
  EXPECT_EQ(bb3_in, bb2_out);  // BuildSSA is dummy and doesn't build SSA yet.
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
  MachineReg use_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 100);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  builder.Gen<MovqRegReg>(use_vreg, vreg);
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
  MachineReg use_vreg = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb0);
  builder.Gen<MovqRegImm>(vreg, 0);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<MovqRegImm>(vreg, 5);
  builder.Gen<Branch>(bb2);

  // bb2 is a loop header receiving vreg from bb1 and bb3 (loop backedge).
  builder.StartBasicBlock(bb2);
  builder.Gen<MovqRegReg>(use_vreg, vreg);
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
  EXPECT_EQ(bb1_out, vreg);  // BuildSSA is dummy and doesn't build SSA yet.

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
  EXPECT_FALSE(CheckSSA(&machine_ir, true));  // BuildSSA is dummy and doesn't build SSA yet.

  // Verify each merge block (`bb_merge[i]`): each merge block meets exactly two paths (`bb_bulb[i]`
  // and `bb_trunk[i]`). Exactly one register argument has conflicting predecessor live_out values
  // (`phi-function` state, where `live_in_reg_classes()` is non-null), and exactly one argument is
  // cleanly forwarded without conflict (`promotion` state, where predecessor live_outs match
  // live_in and `live_in_reg_classes()` is nullptr).
  for (int i = 0; i < kTiers; ++i) {
    ASSERT_EQ(bb_merge[i]->live_in().size(), 2U);
    for (size_t j = 0; j < 2; ++j) {
      bool is_phi = true;
      for (auto* edge : bb_merge[i]->in_edges()) {
        if (edge->src()->live_out().at(j) == bb_merge[i]->live_in().at(j)) {
          is_phi = false;
          break;
        }
      }
      EXPECT_EQ(is_phi, false);  // BuildSSA is dummy and doesn't build SSA yet.
    }
  }
  ASSERT_EQ(bb_final->live_in().size(), 2U);
  EXPECT_EQ(bb_final->live_in()[0], vreg_x);  // BuildSSA is dummy and doesn't build SSA yet.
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

  // BuildSSA is dummy and doesn't build SSA yet.
  ASSERT_EQ(bb_C->live_in().size(), 1U);
  MachineReg C_in = bb_C->live_in()[0];
  EXPECT_EQ(C_in, bb_A->live_out()[0]);
  EXPECT_EQ(C_in, bb_B->live_out()[0]);
  EXPECT_EQ(C_in, bb_C->live_out()[0]);
  EXPECT_EQ(C_in, r);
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

  // BuildSSA is dummy and doesn't build SSA yet.
  ASSERT_EQ(bb_header->live_in().size(), 1U);
  MachineReg header_in = bb_header->live_in()[0];
  EXPECT_EQ(header_in, bb_entry->live_out()[0]);
  EXPECT_EQ(header_in, bb_body->live_out()[0]);
  EXPECT_EQ(header_in, r);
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

  // BuildSSA is dummy and doesn't build SSA yet.
  ASSERT_EQ(bb_C->live_in().size(), 1U);
  MachineReg C_in = bb_C->live_in()[0];
  ASSERT_EQ(bb_D->live_in().size(), 1U);
  MachineReg D_in = bb_D->live_in()[0];

  EXPECT_EQ(C_in, bb_A->live_out()[0]);
  EXPECT_EQ(C_in, bb_D->live_out()[0]);
  EXPECT_EQ(D_in, bb_B->live_out()[0]);
  EXPECT_EQ(D_in, bb_C->live_out()[0]);
  EXPECT_EQ(C_in, r);
  EXPECT_EQ(D_in, r);
}

}  // namespace

}  // namespace berberis::x86_64
