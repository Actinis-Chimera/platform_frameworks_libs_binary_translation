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

#include "gtest/gtest.h"

#include "berberis/backend/common/machine_ir.h"

namespace berberis {

namespace {

TEST(MachineReg, DefaultConstructedRegIsInvalid) {
  MachineReg reg;
  EXPECT_EQ(reg, kInvalidMachineReg);
}

TEST(MachineReg, Compare) {
  MachineReg reg1{10};
  MachineReg reg2{12};
  MachineReg reg3{10};
  EXPECT_NE(reg1, reg2);
  EXPECT_EQ(reg1, reg3);
}

TEST(MachineReg, InvalidRegIsNotVRegsNorSpilledRegNorHardReg) {
  MachineReg reg;
  EXPECT_FALSE(reg.IsVReg());
  EXPECT_FALSE(reg.IsSpilledReg());
  EXPECT_FALSE(reg.IsHardReg());
}

TEST(MachineReg, CreateAndCheckVRegByIndex) {
  MachineReg reg = MachineReg::CreateVRegFromIndex(43);
  ASSERT_TRUE(reg.IsVReg());
  EXPECT_EQ(reg.GetVRegIndex(), 43U);
  EXPECT_FALSE(reg.IsSpilledReg());
  EXPECT_FALSE(reg.IsHardReg());
  EXPECT_DEATH((void)reg.GetSpilledRegIndex(), "");
}

TEST(MachineReg, CreateAndCheckSpilledRegByIndex) {
  MachineReg reg = MachineReg::CreateSpilledRegFromIndex(43);
  ASSERT_TRUE(reg.IsSpilledReg());
  EXPECT_EQ(reg.GetSpilledRegIndex(), 43U);
  EXPECT_FALSE(reg.IsVReg());
  EXPECT_FALSE(reg.IsHardReg());
  EXPECT_DEATH((void)reg.GetVRegIndex(), "");
}

TEST(MachineReg, CreateAndCheckHardReg) {
  MachineReg reg{10};
  ASSERT_TRUE(reg.IsHardReg());
  EXPECT_EQ(reg.reg(), 10);
  EXPECT_FALSE(reg.IsVReg());
  EXPECT_FALSE(reg.IsSpilledReg());
  EXPECT_DEATH((void)reg.GetVRegIndex(), "");
  EXPECT_DEATH((void)reg.GetVRegIndex(), "");
}

TEST(MachineReg, CreateRegByIndexOutOfBounds) {
  EXPECT_DEATH((void)MachineReg::CreateVRegFromIndex(std::numeric_limits<int>::max()), "");
  EXPECT_DEATH((void)MachineReg::CreateSpilledRegFromIndex(std::numeric_limits<int>::max()), "");
}

TEST(MachineReg, CreateVRegByIndexOnTheBound) {
  // Note - we use knowledge about internal representation of MachineReg here.
  constexpr const uint32_t kVRegMaxIndex =
      std::numeric_limits<int>::max() - MachineReg::GetFirstVRegNumberForTesting();

  auto reg = MachineReg::CreateVRegFromIndex(kVRegMaxIndex);
  ASSERT_TRUE(reg.IsVReg());
  EXPECT_EQ(reg.GetVRegIndex(), kVRegMaxIndex);
  EXPECT_FALSE(reg.IsSpilledReg());
  EXPECT_FALSE(reg.IsHardReg());
  EXPECT_DEATH((void)MachineReg::CreateVRegFromIndex(kVRegMaxIndex + 1), "");
}

TEST(MachineReg, CreateSpilledRegByIndexOnTheBound) {
  // Note - we use knowledge about internal representation of MachineReg here.
  constexpr const uint32_t kSpilledRegMaxIndex =
      -(std::numeric_limits<int>::min() - MachineReg::GetLastSpilledRegNumberForTesting());

  auto reg = MachineReg::CreateSpilledRegFromIndex(kSpilledRegMaxIndex);
  ASSERT_TRUE(reg.IsSpilledReg());
  EXPECT_EQ(reg.GetSpilledRegIndex(), kSpilledRegMaxIndex);
  EXPECT_FALSE(reg.IsVReg());
  EXPECT_FALSE(reg.IsHardReg());
  EXPECT_DEATH((void)MachineReg::CreateSpilledRegFromIndex(kSpilledRegMaxIndex + 1), "");
}

TEST(MachineRegKind, Compare) {
  static constexpr MachineRegClass kClassA = {"A", 8, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassA_Same = {"A_copy", 8, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassA_DiffSize = {"A_32", 4, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassB = {"B", 8, 0x2, 1, {MachineReg{2}}};
  MachineRegKind k1(&kClassA, MachineRegKind::kDef);
  MachineRegKind k2(&kClassA, MachineRegKind::kDef);
  MachineRegKind k_same(&kClassA_Same, MachineRegKind::kDef);
  MachineRegKind k_diff_size(&kClassA_DiffSize, MachineRegKind::kDef);
  MachineRegKind k3(&kClassA, MachineRegKind::kUse);
  MachineRegKind k4(&kClassB, MachineRegKind::kDef);
  EXPECT_EQ(k1, k2);
  EXPECT_EQ(k1, k_same);
  EXPECT_NE(k1, k_diff_size);
  EXPECT_NE(k1, k3);
  EXPECT_NE(k1, k4);
}

TEST(MachineInsn, CloneAndCompareBranch) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* branch = machine_ir.NewInsn<Branch>(bb1);

  auto* cloned = static_cast<Branch*>(machine_ir.CloneInsn(branch));
  EXPECT_EQ(*branch, *cloned);
  EXPECT_EQ(cloned->then_bb(), bb1);

  cloned->set_then_bb(bb2);
  EXPECT_NE(*branch, *cloned);

  cloned->set_then_bb(nullptr);
  EXPECT_NE(*branch, *cloned);

  // Verify recovery info comparison and independence.
  cloned->set_then_bb(bb1);
  EXPECT_EQ(*branch, *cloned);

  branch->set_recovery_pc(100);
  EXPECT_NE(*branch, *cloned);
  cloned->set_recovery_pc(100);
  EXPECT_EQ(*branch, *cloned);

  branch->set_recovery_bb(bb1);
  EXPECT_NE(*branch, *cloned);
  cloned->set_recovery_bb(bb1);
  EXPECT_EQ(*branch, *cloned);
}

TEST(MachineInsn, CloneAndCompareCondBranch) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  MachineReg flags_reg{10};
  auto* cond_branch =
      machine_ir.NewInsn<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb2, flags_reg);

  auto* cloned = static_cast<CondBranch*>(machine_ir.CloneInsn(cond_branch));
  EXPECT_EQ(*cond_branch, *cloned);
  EXPECT_EQ(cloned->cond(), CodeEmitter::Condition::kZero);
  EXPECT_EQ(cloned->then_bb(), bb1);
  EXPECT_EQ(cloned->else_bb(), bb2);
  EXPECT_EQ(cloned->eflags(), flags_reg);

  // Verify cloned instruction's register operands are independent.
  cloned->SetRegAt(0, MachineReg{20});
  EXPECT_EQ(cloned->eflags(), MachineReg{20});
  EXPECT_EQ(cond_branch->eflags(), flags_reg);
  EXPECT_NE(*cond_branch, *cloned);

  // Reset and test condition difference.
  cloned->SetRegAt(0, flags_reg);
  EXPECT_EQ(*cond_branch, *cloned);
  cloned->set_cond(CodeEmitter::Condition::kNotZero);
  EXPECT_NE(*cond_branch, *cloned);

  // Reset and test then_bb difference.
  cloned->set_cond(CodeEmitter::Condition::kZero);
  EXPECT_EQ(*cond_branch, *cloned);
  cloned->set_then_bb(bb3);
  EXPECT_NE(*cond_branch, *cloned);

  // Reset and test else_bb difference.
  cloned->set_then_bb(bb1);
  EXPECT_EQ(*cond_branch, *cloned);
  cloned->set_else_bb(bb3);
  EXPECT_NE(*cond_branch, *cloned);

  cloned->set_else_bb(bb2);
  EXPECT_EQ(*cond_branch, *cloned);
}

TEST(MachineInsn, CloneAndCompareJump) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  auto* jump = machine_ir.NewInsn<Jump>(0x1000, Jump::Kind::kCall, 0x2000);

  auto* cloned = static_cast<Jump*>(machine_ir.CloneInsn(jump));
  EXPECT_EQ(*jump, *cloned);
  EXPECT_EQ(cloned->target(), 0x1000U);
  EXPECT_EQ(cloned->kind(), Jump::Kind::kCall);
  EXPECT_EQ(cloned->return_address(), 0x2000U);

  // Test each field difference independently.
  auto* diff_target = machine_ir.NewInsn<Jump>(0x1004, Jump::Kind::kCall, 0x2000);
  EXPECT_NE(*jump, *diff_target);

  auto* diff_ret = machine_ir.NewInsn<Jump>(0x1000, Jump::Kind::kCall, 0x3000);
  EXPECT_NE(*jump, *diff_ret);

  // Non-call jumps require return_address == kNullGuestAddr.
  auto* diff_kind =
      machine_ir.NewInsn<Jump>(0x1000, Jump::Kind::kJumpWithoutPendingSignalsCheck, 0);
  EXPECT_NE(*jump, *diff_kind);

  auto* diff_pending =
      machine_ir.NewInsn<Jump>(0x1000, Jump::Kind::kJumpWithPendingSignalsCheck, 0);
  EXPECT_NE(*jump, *diff_pending);
  EXPECT_NE(*diff_kind, *diff_pending);

  // Test Jump with optimized ABI and registers.
  auto* jump_opt =
      machine_ir.NewInsn<Jump>(0x1000, Jump::WithOptimizedABI{}, Jump::Kind::kCall, 0x2000);
  jump_opt->SetRegAt(0, MachineReg{1});
  jump_opt->SetRegAt(1, MachineReg{2});

  auto* cloned_opt = static_cast<Jump*>(machine_ir.CloneInsn(jump_opt));
  EXPECT_EQ(*jump_opt, *cloned_opt);
  EXPECT_EQ(cloned_opt->RegAt(0), MachineReg{1});
  EXPECT_EQ(cloned_opt->RegAt(1), MachineReg{2});

  // Verify cloned registers are independent.
  cloned_opt->SetRegAt(0, MachineReg{3});
  EXPECT_EQ(jump_opt->RegAt(0), MachineReg{1});
  EXPECT_NE(*jump_opt, *cloned_opt);
}

TEST(MachineInsn, CloneAndCompareIndirectJump) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  auto* ijump = machine_ir.NewInsn<IndirectJump>(MachineReg{10}, IndirectJump::Kind::kCall, 0x1000);

  auto* cloned = static_cast<IndirectJump*>(machine_ir.CloneInsn(ijump));
  EXPECT_EQ(*ijump, *cloned);
  EXPECT_EQ(cloned->RegAt(0), MachineReg{10});
  EXPECT_EQ(cloned->kind(), IndirectJump::Kind::kCall);
  EXPECT_EQ(cloned->return_address(), 0x1000U);

  // Verify registers are independent.
  cloned->SetRegAt(0, MachineReg{20});
  EXPECT_EQ(ijump->RegAt(0), MachineReg{10});
  EXPECT_NE(*ijump, *cloned);

  // Test each field independently.
  auto* diff_target =
      machine_ir.NewInsn<IndirectJump>(MachineReg{20}, IndirectJump::Kind::kCall, 0x1000);
  EXPECT_NE(*ijump, *diff_target);

  auto* diff_ret =
      machine_ir.NewInsn<IndirectJump>(MachineReg{10}, IndirectJump::Kind::kCall, 0x2000);
  EXPECT_NE(*ijump, *diff_ret);

  // Non-call indirect jumps require return_address == kNullGuestAddr.
  auto* diff_kind = machine_ir.NewInsn<IndirectJump>(MachineReg{10}, IndirectJump::Kind::kJump, 0);
  EXPECT_NE(*ijump, *diff_kind);

  auto* diff_kind2 =
      machine_ir.NewInsn<IndirectJump>(MachineReg{10}, IndirectJump::Kind::kReturn, 0);
  EXPECT_NE(*ijump, *diff_kind2);
  EXPECT_NE(*diff_kind, *diff_kind2);
}

TEST(MachineInsn, CloneAndCompareCopy) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  static constexpr MachineRegClass kClassA = {"A", 8, 0x1, 1, {MachineReg{1}}};
  auto* copy = machine_ir.NewInsn<Copy>(MachineReg{1}, MachineReg{2}, &kClassA);

  auto* cloned = static_cast<Copy*>(machine_ir.CloneInsn(copy));
  EXPECT_EQ(*copy, *cloned);
  EXPECT_EQ(cloned->RegAt(0), MachineReg{1});
  EXPECT_EQ(cloned->RegAt(1), MachineReg{2});

  cloned->SetRegAt(0, MachineReg{3});
  EXPECT_EQ(copy->RegAt(0), MachineReg{1});
  EXPECT_NE(*copy, *cloned);
}

TEST(MachineInsn, CloneAndComparePseudoDefReg) {
  Arena arena;
  MachineIR machine_ir(&arena, 0, 0);
  static constexpr MachineRegClass kClassA = {"A", 8, 0x1, 1, {MachineReg{1}}};
  auto* pseudo = machine_ir.NewInsn<PseudoDefReg>(MachineReg{1}, MetaValue<&kClassA>{});

  auto* cloned = static_cast<PseudoDefReg*>(machine_ir.CloneInsn(pseudo));
  EXPECT_EQ(*pseudo, *cloned);
  EXPECT_EQ(cloned->RegAt(0), MachineReg{1});

  cloned->SetRegAt(0, MachineReg{2});
  EXPECT_EQ(pseudo->RegAt(0), MachineReg{1});
  EXPECT_NE(*pseudo, *cloned);
}

TEST(MachineEdge, Compare) {
  Arena arena;
  auto* bb1 = NewInArena<MachineBasicBlock>(&arena, &arena, 1);
  auto* bb2 = NewInArena<MachineBasicBlock>(&arena, &arena, 2);
  auto* bb3 = NewInArena<MachineBasicBlock>(&arena, &arena, 3);

  auto* e1 = NewInArena<MachineEdge>(&arena, bb1, bb2);
  auto* e2 = NewInArena<MachineEdge>(&arena, bb1, bb2);
  auto* e3 = NewInArena<MachineEdge>(&arena, bb1, bb3);
  auto* e4 = NewInArena<MachineEdge>(&arena, bb3, bb2);

  EXPECT_EQ(*e1, *e2);
  EXPECT_NE(*e1, *e3);
  EXPECT_NE(*e1, *e4);
}

TEST(MachineBasicBlock, Compare) {
  Arena arena;
  auto* bb1 = NewInArena<MachineBasicBlock>(&arena, &arena, 1);
  auto* bb2 = NewInArena<MachineBasicBlock>(&arena, &arena, 1);

  EXPECT_EQ(*bb1, *bb2);

  bb1->set_guest_addr(0x1000);
  EXPECT_NE(*bb1, *bb2);
  bb2->set_guest_addr(0x1000);
  EXPECT_EQ(*bb1, *bb2);

  bb1->set_profile_counter(42);
  EXPECT_NE(*bb1, *bb2);
  bb2->set_profile_counter(42);
  EXPECT_EQ(*bb1, *bb2);

  bb1->MarkAsRecovery();
  EXPECT_NE(*bb1, *bb2);
  bb2->MarkAsRecovery();
  EXPECT_EQ(*bb1, *bb2);

  bb1->MarkAsCold();
  EXPECT_NE(*bb1, *bb2);
  bb2->MarkAsCold();
  EXPECT_EQ(*bb1, *bb2);

  bb1->live_in().push_back(MachineReg{1});
  EXPECT_NE(*bb1, *bb2);
  bb2->live_in().push_back(MachineReg{1});
  EXPECT_EQ(*bb1, *bb2);

  bb1->live_out().push_back(MachineReg{2});
  EXPECT_NE(*bb1, *bb2);
  bb2->live_out().push_back(MachineReg{2});
  EXPECT_EQ(*bb1, *bb2);

  static constexpr MachineRegClass kClassA = {"A", 8, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassA_Same = {"A_copy", 8, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassA_DiffSize = {"A_32", 4, 0x1, 1, {MachineReg{1}}};
  static constexpr MachineRegClass kClassB = {"B", 8, 0x2, 1, {MachineReg{2}}};

  bb1->live_in_reg_classes().push_back(&kClassA);
  EXPECT_NE(*bb1, *bb2);
  bb2->live_in_reg_classes().push_back(&kClassA_Same);
  EXPECT_EQ(*bb1, *bb2);

  bb2->live_in_reg_classes().back() = &kClassA_DiffSize;
  EXPECT_NE(*bb1, *bb2);
  bb2->live_in_reg_classes().back() = &kClassB;
  EXPECT_NE(*bb1, *bb2);
  bb2->live_in_reg_classes().back() = &kClassA;
  EXPECT_EQ(*bb1, *bb2);

  auto* branch1 = NewInArena<Branch>(&arena, bb1);
  auto* branch2 = NewInArena<Branch>(&arena, bb2);
  bb1->insn_list().push_back(branch1);
  EXPECT_NE(*bb1, *bb2);
  bb2->insn_list().push_back(branch2);
  EXPECT_EQ(*bb1, *bb2);

  // Test in-order edge comparison.
  auto* bb3 = NewInArena<MachineBasicBlock>(&arena, &arena, 3);
  auto* bb4 = NewInArena<MachineBasicBlock>(&arena, &arena, 4);
  auto* e1 = NewInArena<MachineEdge>(&arena, bb1, bb3);
  auto* e2 = NewInArena<MachineEdge>(&arena, bb1, bb4);
  bb1->out_edges().push_back(e1);
  bb1->out_edges().push_back(e2);
  EXPECT_NE(*bb1, *bb2);

  auto* e1_copy = NewInArena<MachineEdge>(&arena, bb2, bb3);
  auto* e2_copy = NewInArena<MachineEdge>(&arena, bb2, bb4);
  bb2->out_edges().push_back(e2_copy);
  bb2->out_edges().push_back(e1_copy);
  // Edges in different order are not equal.
  EXPECT_NE(*bb1, *bb2);

  bb2->out_edges().clear();
  bb2->out_edges().push_back(e1_copy);
  bb2->out_edges().push_back(e2_copy);
  EXPECT_EQ(*bb1, *bb2);

  bb2->out_edges().pop_back();
  EXPECT_NE(*bb1, *bb2);
}

TEST(MachineBasicBlock, Clone) {
  Arena arena;
  auto* bb = NewInArena<MachineBasicBlock>(&arena, &arena, 1);
  bb->set_guest_addr(0x1000);
  bb->set_profile_counter(42);
  bb->MarkAsRecovery();
  bb->MarkAsCold();
  bb->live_in().push_back(MachineReg{1});
  bb->live_out().push_back(MachineReg{2});
  static constexpr MachineRegClass kClassA = {"A", 8, 0x1, 1, {MachineReg{1}}};
  bb->live_in_reg_classes().push_back(&kClassA);

  auto* copy_insn = NewInArena<Copy>(&arena, MachineReg{1}, MachineReg{2}, &kClassA);
  bb->insn_list().push_back(copy_insn);

  auto* cloned = bb->Clone(&arena);
  EXPECT_EQ(*bb, *cloned);
  EXPECT_EQ(cloned->id(), 1U);
  EXPECT_EQ(cloned->guest_addr(), 0x1000U);
  EXPECT_EQ(cloned->profile_counter(), 42U);
  EXPECT_TRUE(cloned->is_recovery());
  EXPECT_TRUE(cloned->IsCold());
  EXPECT_EQ(cloned->live_in().size(), 1UL);
  EXPECT_EQ(cloned->live_out().size(), 1UL);
  EXPECT_EQ(cloned->live_in_reg_classes().size(), 1UL);
  EXPECT_EQ(cloned->insn_list().size(), 1UL);

  // Verify instructions in cloned block are independent.
  auto* cloned_copy_insn = cloned->insn_list().front();
  EXPECT_NE(copy_insn, cloned_copy_insn);
  EXPECT_EQ(*copy_insn, *cloned_copy_insn);

  cloned_copy_insn->SetRegAt(0, MachineReg{3});
  EXPECT_EQ(copy_insn->RegAt(0), MachineReg{1});
  EXPECT_NE(*bb, *cloned);

  cloned_copy_insn->SetRegAt(0, MachineReg{1});
  EXPECT_EQ(*bb, *cloned);
}

TEST(MachineIR, CloneAndCompare) {
  Arena arena;
  MachineIR ir(&arena, 0, 0);

  auto* bb0 = ir.NewBasicBlock();
  auto* bb1 = ir.NewBasicBlock();
  ir.bb_list().push_back(bb0);
  ir.bb_list().push_back(bb1);

  ir.AddEdge(bb0, bb1);
  bb0->insn_list().push_back(ir.NewInsn<Branch>(bb1));

  MachineIR cloned = ir.Clone(&arena);

  EXPECT_EQ(ir, cloned);
  EXPECT_EQ(cloned.bb_list().size(), 2UL);

  auto* cloned_bb0 = cloned.bb_list().front();
  auto* cloned_bb1 = cloned.bb_list().back();
  EXPECT_EQ(cloned_bb0->id(), bb0->id());
  EXPECT_EQ(cloned_bb1->id(), bb1->id());
  EXPECT_EQ(cloned_bb0->out_edges().size(), 1UL);
  EXPECT_EQ(cloned_bb0->out_edges().front()->src(), cloned_bb0);
  EXPECT_EQ(cloned_bb0->out_edges().front()->dst(), cloned_bb1);
  EXPECT_EQ(cloned_bb1->in_edges().size(), 1UL);
  EXPECT_EQ(cloned_bb1->in_edges().front()->src(), cloned_bb0);
  EXPECT_EQ(cloned_bb1->in_edges().front()->dst(), cloned_bb1);

  auto* cloned_branch = static_cast<Branch*>(cloned_bb0->insn_list().front());
  EXPECT_EQ(cloned_branch->then_bb(), cloned_bb1);
}

TEST(MachineIR, ClonePreservesInEdgesOrder) {
  Arena arena;
  MachineIR ir(&arena, 0, 0);

  auto* bb0 = ir.NewBasicBlock();
  auto* bb1 = ir.NewBasicBlock();
  auto* bb2 = ir.NewBasicBlock();
  ir.bb_list().push_back(bb0);
  ir.bb_list().push_back(bb1);
  ir.bb_list().push_back(bb2);

  // Add edge from bb1 to bb2 first, then from bb0 to bb2.
  ir.AddEdge(bb1, bb2);
  ir.AddEdge(bb0, bb2);

  ASSERT_EQ(bb2->in_edges().size(), 2UL);
  EXPECT_EQ(bb2->in_edges().at(0)->src(), bb1);
  EXPECT_EQ(bb2->in_edges().at(1)->src(), bb0);

  MachineIR cloned = ir.Clone(&arena);

  EXPECT_EQ(ir, cloned);
  auto it = cloned.bb_list().begin();
  auto* cloned_bb0 = *it++;
  auto* cloned_bb1 = *it++;
  auto* cloned_bb2 = *it++;

  ASSERT_EQ(cloned_bb2->in_edges().size(), 2UL);
  EXPECT_EQ(cloned_bb2->in_edges().at(0)->src(), cloned_bb1);
  EXPECT_EQ(cloned_bb2->in_edges().at(1)->src(), cloned_bb0);
}

TEST(MachineIR, CompareDistortions) {
  Arena arena;
  MachineIR ir1(&arena, 2, 0);
  MachineIR ir2(&arena, 2, 0);

  EXPECT_EQ(ir1, ir2);

  // Different num_vreg.
  std::ignore = ir1.AllocVReg();
  EXPECT_NE(ir1, ir2);
  std::ignore = ir2.AllocVReg();
  EXPECT_EQ(ir1, ir2);

  // Different num_bb.
  std::ignore = ir1.ReserveBasicBlockId();
  EXPECT_NE(ir1, ir2);
  std::ignore = ir2.ReserveBasicBlockId();
  EXPECT_EQ(ir1, ir2);

  // Different num_arg_slots.
  ir1.ReserveArgs(32);
  EXPECT_NE(ir1, ir2);
  ir2.ReserveArgs(32);
  EXPECT_EQ(ir1, ir2);

  // Different num_spill_slots.
  std::ignore = ir1.AllocSpill();
  EXPECT_NE(ir1, ir2);
  std::ignore = ir2.AllocSpill();
  EXPECT_EQ(ir1, ir2);

  // Different contains_calls.
  ir1.set_contains_calls();
  EXPECT_NE(ir1, ir2);
  ir2.set_contains_calls();
  EXPECT_EQ(ir1, ir2);

  // Different basic blocks.
  auto* bb1 = ir1.NewBasicBlock();
  auto* bb2 = ir2.NewBasicBlock();
  ir1.bb_list().push_back(bb1);
  EXPECT_NE(ir1, ir2);
  ir2.bb_list().push_back(bb2);
  EXPECT_EQ(ir1, ir2);

  bb1->insn_list().push_back(ir1.NewInsn<Branch>(bb1));
  EXPECT_NE(ir1, ir2);
  bb2->insn_list().push_back(ir2.NewInsn<Branch>(bb2));
  EXPECT_EQ(ir1, ir2);
}

}  // namespace

}  // namespace berberis
