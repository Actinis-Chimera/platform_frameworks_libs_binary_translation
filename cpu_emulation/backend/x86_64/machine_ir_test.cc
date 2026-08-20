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

#include "berberis/backend/code_emitter.h"
#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_builder.h"
#include "berberis/backend/x86_64/machine_ir_check.h"
#include "berberis/base/arena_alloc.h"
#include "berberis/guest_state/guest_addr.h"

namespace berberis {

namespace {

TEST(MachineIR, SplitBasicBlock) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);
  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);

  builder.Gen<x86_64::MovqRegImm>(x86_64::kMachineRegRBP, 0);
  builder.Gen<x86_64::MovqRegImm>(x86_64::kMachineRegRBP, 0);
  builder.Gen<x86_64::MovqRegImm>(x86_64::kMachineRegRBP, 1);
  builder.Gen<x86_64::MovqRegImm>(x86_64::kMachineRegRBP, 1);
  builder.Gen<x86_64::MovqRegImm>(x86_64::kMachineRegRBP, 1);
  builder.Gen<Jump>(kNullGuestAddr);

  auto insn_it = bb->insn_list().begin();
  std::advance(insn_it, 2);
  auto new_bb = machine_ir.SplitBasicBlock(bb, insn_it);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);
  EXPECT_TRUE(machine_ir.bb_list().size() == 2);
  EXPECT_EQ(bb->insn_list().size(), static_cast<unsigned int>(3));
  EXPECT_EQ(bb->insn_list().back()->opcode(), kMachineOpBranch);
  EXPECT_EQ(new_bb->insn_list().size(), static_cast<unsigned int>(4));
}

TEST(MachineIR, SplitBasicBlockWithOutcomingEdges) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb1 = machine_ir.NewBasicBlock();
  auto* bb2 = machine_ir.NewBasicBlock();
  auto* bb3 = machine_ir.NewBasicBlock();
  MachineReg vreg = machine_ir.AllocVReg();
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);

  builder.StartBasicBlock(bb1);
  builder.Gen<x86_64::MovqRegImm>(vreg, 0);
  builder.Gen<x86_64::MovqRegImm>(vreg, 0);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.Gen<x86_64::MovqRegImm>(vreg, 0);
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.Gen<x86_64::MovqRegImm>(vreg, 0);
  builder.Gen<Jump>(kNullGuestAddr);

  auto insn_it = std::next(bb1->insn_list().begin());
  MachineBasicBlock* new_bb = machine_ir.SplitBasicBlock(bb1, insn_it);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);
  EXPECT_EQ(bb1->out_edges().size(), 1UL);
  EXPECT_EQ(bb1->out_edges().front()->src(), bb1);
  EXPECT_EQ(bb1->out_edges().front()->dst(), new_bb);

  EXPECT_EQ(new_bb->in_edges().size(), 1UL);
  EXPECT_EQ(new_bb->in_edges().front()->src(), bb1);
  EXPECT_EQ(new_bb->in_edges().front()->dst(), new_bb);
  EXPECT_EQ(new_bb->out_edges().size(), 2UL);
  EXPECT_EQ(new_bb->out_edges().front()->src(), new_bb);
  EXPECT_EQ(new_bb->out_edges().front()->dst(), bb2);
  EXPECT_EQ(new_bb->out_edges().back()->src(), new_bb);
  EXPECT_EQ(new_bb->out_edges().back()->dst(), bb3);

  EXPECT_EQ(bb2->in_edges().size(), 1UL);
  EXPECT_EQ(bb2->in_edges().front()->src(), new_bb);
  EXPECT_EQ(bb2->in_edges().front()->dst(), bb2);

  EXPECT_EQ(bb3->in_edges().size(), 1UL);
  EXPECT_EQ(bb3->in_edges().front()->src(), new_bb);
  EXPECT_EQ(bb3->in_edges().front()->dst(), bb3);
}

TEST(MachineInsnX86_64, CloneAndCompareMovq) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  auto* insn = machine_ir.NewInsn<x86_64::MovqRegImm>(MachineReg{1}, 42);

  auto* cloned = machine_ir.CloneInsn(insn);
  EXPECT_EQ(*insn, *cloned);

  // Modifying imm causes inequality.
  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_imm(43);
  EXPECT_NE(*insn, *cloned);

  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_imm(42);
  EXPECT_EQ(*insn, *cloned);

  // Modifying register operand causes inequality.
  cloned->SetRegAt(0, MachineReg{2});
  EXPECT_EQ(insn->RegAt(0), MachineReg{1});
  EXPECT_NE(*insn, *cloned);
}

TEST(MachineInsnX86_64, CloneAndCompareDispAndScale) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  auto* insn = machine_ir.NewInsn<x86_64::MovqRegOp>(MachineReg{1},
                                                     {.base = MachineReg{2},
                                                      .index = MachineReg{3},
                                                      .scale = x86_64::Assembler::kTimesEight,
                                                      .disp = 16});

  auto* cloned = machine_ir.CloneInsn(insn);
  EXPECT_EQ(*insn, *cloned);

  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_disp(32);
  EXPECT_NE(*insn, *cloned);

  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_disp(16);
  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_scale(x86_64::Assembler::kTimesFour);
  EXPECT_NE(*insn, *cloned);
}

TEST(MachineInsnX86_64, CloneAndCompareCondition) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  auto* insn = machine_ir.NewInsn<x86_64::MovqRegReg>(MachineReg{1}, MachineReg{2});
  static_cast<x86_64::MachineInsnX86_64*>(insn)->set_cond(CodeEmitter::Condition::kZero);

  auto* cloned = machine_ir.CloneInsn(insn);
  EXPECT_EQ(*insn, *cloned);

  static_cast<x86_64::MachineInsnX86_64*>(cloned)->set_cond(CodeEmitter::Condition::kNotZero);
  EXPECT_NE(*insn, *cloned);
}

TEST(MachineInsnX86_64, CloneEnter) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  auto* enter = machine_ir.NewInsn<x86_64::Enter>();
  enter->SetRegAt(0, MachineReg{10});

  auto* cloned = machine_ir.CloneInsn(enter);
  EXPECT_EQ(*enter, *cloned);
  EXPECT_EQ(cloned->RegAt(0), MachineReg{10});

  cloned->SetRegAt(0, MachineReg{20});
  EXPECT_EQ(enter->RegAt(0), MachineReg{10});
  EXPECT_NE(*enter, *cloned);
}

}  // namespace

}  // namespace berberis
