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

#include "gmock/gmock.h"
#include "gtest/gtest.h"

#include <cstddef>
#include <variant>
#include <vector>

#include "berberis/backend/x86_64/scalar_guest_context_optimizer.h"

#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/backend/x86_64/machine_ir_builder.h"
#include "berberis/backend/x86_64/machine_ir_check.h"
#include "berberis/backend/x86_64/machine_ir_opt.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/arena_alloc.h"
#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state.h"

namespace berberis {

namespace {

bool IsOffsetMappedToReg(size_t offset,
                         const x86_64::MemRegUsageMap& mem_reg_map,
                         const MachineReg& reg) {
  return mem_reg_map[offset].has_value() &&
         std::holds_alternative<MachineReg>(mem_reg_map.at(offset).value().value) &&
         (std::get<MachineReg>(mem_reg_map.at(offset).value().value) == reg);
}

TEST(MachineIRScalarGuestContextOptimizer, UnmapOlderThan) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb = machine_ir.NewBasicBlock();
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<x86_64::MovqRegImm>(machine_ir.AllocVReg(), 0);
  builder.GenPut(GetThreadStateRegOffset(0), reg1);
  builder.GenPutImm(GetThreadStateRegOffset(1), 12321);
  builder.GenGet(reg2, GetThreadStateRegOffset(2));
  builder.Gen<Jump>(kNullGuestAddr);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir, x86_64::OptimizeLocalParams());
  optimizer.RemoveLocalGuestContextAccesses();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto& mem_reg_map = optimizer.GetMemRegUsageMapForTesting();
  ASSERT_TRUE(optimizer.GetLifetimeCounterForTesting().LifetimeAt(reg1).has_value());
  ASSERT_TRUE(IsOffsetMappedToReg(GetThreadStateRegOffset(0), mem_reg_map, reg1));

  // Try clearing an older pos which should do nothing.
  optimizer.UnmapOlderThan(0, x86_64::RegType::kGeneral);
  ASSERT_TRUE(IsOffsetMappedToReg(GetThreadStateRegOffset(0), mem_reg_map, reg1));

  optimizer.UnmapOlderThan(3, x86_64::RegType::kGeneral);
  EXPECT_FALSE(mem_reg_map[GetThreadStateRegOffset(0)].has_value());
  // 1 should always be fine since it's a constant.
  EXPECT_TRUE(mem_reg_map[GetThreadStateRegOffset(1)].has_value());
  EXPECT_TRUE(mem_reg_map[GetThreadStateRegOffset(2)].has_value());
}

TEST(MachineIRScalarGuestContextOptimizer, UnmapPredecessorReg) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto* bb0 = machine_ir.NewBasicBlock();
  auto* bb1 = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();
  machine_ir.AddEdge(bb0, bb1);

  builder.StartBasicBlock(bb0);
  builder.GenPut(GetThreadStateRegOffset(0), machine_ir.AllocVReg());
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.Gen<x86_64::MovqRegImm>(reg0, 123);
  builder.Gen<x86_64::MovqRegImm>(reg1, 456);
  builder.Gen<x86_64::AddqRegReg, x86_64::kNoSSA>(reg0, reg1, x86_64::kMachineRegFLAGS);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.Gen<Jump>(kNullGuestAddr);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(
      &machine_ir, x86_64::OptimizeLocalParams{.general_reg_limit = 2});
  optimizer.RemoveLocalGuestContextAccesses();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  // Should be unmapped because we went over reg limit at the Add.
  auto& mem_reg_map = optimizer.GetMemRegUsageMapForTesting();
  ASSERT_FALSE(IsOffsetMappedToReg(GetThreadStateRegOffset(0), mem_reg_map, reg1));
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveReadAfterWrite) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  builder.GenPut(GetThreadStateRegOffset(0), reg1);
  builder.GenGet(reg2, GetThreadStateRegOffset(0));
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);

  auto* store_insn = *bb->insn_list().begin();
  ASSERT_EQ(store_insn->opcode(), kMachineOpMovqMemBaseDispReg);
  auto disp = x86_64::AsMachineInsnX86_64(store_insn)->disp();
  ASSERT_EQ(disp, berberis::GetThreadStateRegOffset(0));
  auto replaced_reg = store_insn->RegAt(1);
  ASSERT_EQ(store_insn->RegAt(0), x86_64::kMachineRegRBP);

  auto* load_copy_insn = *std::next(bb->insn_list().begin());
  ASSERT_EQ(load_copy_insn->opcode(), kMachineOpCopy);
  ASSERT_EQ(load_copy_insn->RegAt(0), reg2);
  ASSERT_EQ(load_copy_insn->RegAt(1), replaced_reg);
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveReadAfterWriteImmediate) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  builder.GenPutImm(GetThreadStateRegOffset(0), 6);
  builder.GenGet(reg1, GetThreadStateRegOffset(0));
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);

  auto* store_insn = *bb->insn_list().begin();
  ASSERT_EQ(store_insn->opcode(), kMachineOpMovqMemBaseDispImm);
  auto disp = x86_64::AsMachineInsnX86_64(store_insn)->disp();
  ASSERT_EQ(disp, berberis::GetThreadStateRegOffset(0));
  ASSERT_EQ(store_insn->RegAt(0), x86_64::kMachineRegRBP);

  auto* load_copy_insn = *std::next(bb->insn_list().begin());
  ASSERT_EQ(load_copy_insn->opcode(), kMachineOpMovqRegImm);
  ASSERT_EQ(load_copy_insn->RegAt(0), reg1);
  uint64_t imm = x86_64::AsMachineInsnX86_64(store_insn)->imm();
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(load_copy_insn)->imm(), imm);
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveReadAfterRead) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  builder.GenGet(reg1, GetThreadStateRegOffset(0));
  builder.GenGet(reg2, GetThreadStateRegOffset(0));
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);
  auto* load_insn = *bb->insn_list().begin();
  ASSERT_EQ(load_insn->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(load_insn)->disp(), berberis::GetThreadStateRegOffset(0));
  ASSERT_EQ(load_insn->RegAt(0), reg1);
  ASSERT_EQ(load_insn->RegAt(1), x86_64::kMachineRegRBP);

  auto* copy_insn = *std::next(bb->insn_list().begin());
  ASSERT_EQ(copy_insn->opcode(), kMachineOpCopy);
  ASSERT_EQ(copy_insn->RegAt(0), reg2);
  ASSERT_EQ(copy_insn->RegAt(1), reg1);
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveWriteBeforeWrite) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  builder.GenPut(GetThreadStateRegOffset(0), reg1);
  builder.GenPut(GetThreadStateRegOffset(0), reg2);
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 2UL);
  auto* store_insn = *bb->insn_list().begin();
  ASSERT_EQ(store_insn->opcode(), kMachineOpMovqMemBaseDispReg);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn)->disp(), berberis::GetThreadStateRegOffset(0));
  ASSERT_EQ(store_insn->RegAt(1), reg2);
  ASSERT_EQ(store_insn->RegAt(0), x86_64::kMachineRegRBP);
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveWriteImmediateBeforeWrite) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  builder.GenPutImm(GetThreadStateRegOffset(0), 5);
  builder.GenGet(reg2, GetThreadStateRegOffset(0));
  builder.GenPut(GetThreadStateRegOffset(0), reg1);
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);

  auto* load_insn = *bb->insn_list().begin();
  ASSERT_EQ(load_insn->opcode(), kMachineOpMovqRegImm);
  ASSERT_EQ(load_insn->RegAt(0), reg2);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(load_insn)->imm(), 5UL);

  auto* store_insn = *std::next(bb->insn_list().begin());
  ASSERT_EQ(store_insn->opcode(), kMachineOpMovqMemBaseDispReg);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn)->disp(), berberis::GetThreadStateRegOffset(0));
  ASSERT_EQ(store_insn->RegAt(1), reg1);
  ASSERT_EQ(store_insn->RegAt(0), x86_64::kMachineRegRBP);
}

TEST(MachineIRScalarGuestContextOptimizer, RemoveWriteBeforeWriteImmediate) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  builder.GenPut(GetThreadStateRegOffset(0), reg1);
  builder.GenGet(reg2, GetThreadStateRegOffset(0));
  builder.GenPutImm(GetThreadStateRegOffset(0), 5);
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);

  auto* load_insn = *bb->insn_list().begin();
  ASSERT_EQ(load_insn->opcode(), kMachineOpCopy);
  ASSERT_EQ(load_insn->RegAt(0), reg2);
  ASSERT_EQ(load_insn->RegAt(1), reg1);

  auto* store_insn = *std::next(bb->insn_list().begin());
  ASSERT_EQ(store_insn->opcode(), kMachineOpMovqMemBaseDispImm);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn)->disp(), berberis::GetThreadStateRegOffset(0));
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn)->imm(), 5UL);
  ASSERT_EQ(store_insn->RegAt(0), x86_64::kMachineRegRBP);
}

TEST(MachineIRScalarGuestContextOptimizer, DoNotRemoveAccessToMonitorValue) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  builder.StartBasicBlock(bb);
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();
  constexpr auto offset = offsetof(ProcessState, cpu.reservation_value);
  builder.Gen<x86_64::MovqOpReg>({.base = x86_64::kMachineRegRBP, .disp = offset}, reg1);
  builder.Gen<x86_64::MovqOpReg>({.base = x86_64::kMachineRegRBP, .disp = offset}, reg2);
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ(bb->insn_list().size(), 3UL);
  auto* store_insn_1 = *bb->insn_list().begin();
  ASSERT_EQ(store_insn_1->opcode(), kMachineOpMovqMemBaseDispReg);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn_1)->disp(), offset);

  auto* store_insn_2 = *std::next(bb->insn_list().begin());
  ASSERT_EQ(store_insn_2->opcode(), kMachineOpMovqMemBaseDispReg);
  ASSERT_EQ(x86_64::AsMachineInsnX86_64(store_insn_2)->disp(), offset);
}

// Test that we don't optimize nodes which are not eligible.
TEST(MachineIRScalarGuestContextOptimizer, EligibleForGlobalOpt) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb2, bb1);
  machine_ir.AddEdge(bb2, bb3);

  builder.StartBasicBlock(bb0);
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb3, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb3);
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir, x86_64::OptimizeLocalParams{});
  optimizer.RemoveLocalGuestContextAccesses();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  // bb2 shouldn't have PredecessorReg because it's in the loop.
  auto& mem_reg_map2 = optimizer.GetMemRegUsageMapForTesting();
  ASSERT_FALSE(mem_reg_map2.at(GetThreadStateRegOffset(0)).has_value());

  // bb2 shouldn't have PredecessorReg because its predecessor is in the loop.
  auto& mem_reg_map3 = optimizer.GetMemRegUsageMapForTesting();
  ASSERT_FALSE(mem_reg_map3.at(GetThreadStateRegOffset(1)).has_value());
}

TEST(MachineIRScalarGuestContextOptimizer, GlobalGuestContextOptimization) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();
  auto reg3 = machine_ir.AllocVReg();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);

  builder.StartBasicBlock(bb0);
  builder.GenGet(reg0, GetThreadStateRegOffset(0));
  builder.GenGet(reg1, GetThreadStateRegOffset(1));
  builder.GenGet(reg3, GetThreadStateRegOffset(3));
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenPutImm(GetThreadStateRegOffset(2), 12321);
  builder.Gen<Branch>(bb2);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir, x86_64::OptimizeLocalParams{});
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  EXPECT_TRUE(Contains(bb0->live_out(), reg0));
  EXPECT_TRUE(Contains(bb0->live_out(), reg1));
  EXPECT_FALSE(Contains(bb0->live_out(), reg3));

  EXPECT_TRUE(Contains(bb1->live_in(), reg0));
  EXPECT_TRUE(Contains(bb1->live_in(), reg1));
  EXPECT_FALSE(Contains(bb1->live_in(), reg3));
  EXPECT_TRUE(Contains(bb1->live_out(), reg0));
  EXPECT_TRUE(Contains(bb1->live_out(), reg1));

  EXPECT_TRUE(Contains(bb2->live_in(), reg0));
  EXPECT_TRUE(Contains(bb2->live_in(), reg1));

  auto insn_it = bb1->insn_list().begin();
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it)->RegAt(1), reg0);

  insn_it = bb2->insn_list().begin();
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it++)->RegAt(1), reg0);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it++)->RegAt(1), reg1);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegImm);
  EXPECT_EQ(x86_64::AsMachineInsnX86_64(*insn_it)->imm(), 12321UL);
}

TEST(MachineIRScalarGuestContextOptimizer, PopulateOffsetsUsed) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);

  builder.StartBasicBlock(bb0);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.GenPutImm(GetThreadStateRegOffset(3), 12321);
  builder.GenPutImm(GetThreadStateRegOffset(4), 12321);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(3));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(4));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(5));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(6));
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(6));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(6));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir, x86_64::OptimizeLocalParams());
  ReorderBasicBlocksInReversePostOrder(&machine_ir);
  auto nonloop_nodes = FindNonloopNodes(&machine_ir);
  optimizer.PopulateOffsetsUsedForTesting(nonloop_nodes);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  const ArenaVector<ArenaVector<std::pair<uint32_t, uint16_t>>> offsets_used =
      optimizer.GetOffsetsUsedForTesting();

  EXPECT_THAT(offsets_used.at(bb0->id()),
              testing::UnorderedElementsAre(std::pair{0, GetThreadStateRegOffset(0)},
                                            std::pair{1, GetThreadStateRegOffset(1)},
                                            std::pair{5, GetThreadStateRegOffset(2)},
                                            std::pair{9, GetThreadStateRegOffset(5)},
                                            std::pair{8, GetThreadStateRegOffset(6)}));
  EXPECT_THAT(offsets_used.at(bb1->id()),
              testing::UnorderedElementsAre(std::pair{2, GetThreadStateRegOffset(2)},
                                            std::pair{6, GetThreadStateRegOffset(5)},
                                            std::pair{5, GetThreadStateRegOffset(6)}));
  EXPECT_THAT(offsets_used.at(bb2->id()),
              testing::UnorderedElementsAre(std::pair{0, GetThreadStateRegOffset(4)},
                                            std::pair{1, GetThreadStateRegOffset(5)},
                                            std::pair{2, GetThreadStateRegOffset(6)}));
  EXPECT_THAT(offsets_used.at(bb3->id()),
              testing::UnorderedElementsAre(std::pair{0, GetThreadStateRegOffset(6)}));
}

// Make sure we sort the offsets from successors when populating offsets_used_.
TEST(MachineIRScalarGuestContextOptimizer, PopulateOffsetsUsedSorted) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb0, bb2);

  builder.StartBasicBlock(bb0);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb2, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(3));
  builder.Gen<Jump>(kNullGuestAddr);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir,
                                                       x86_64::OptimizeLocalParams{
                                                           .general_reg_limit = 2,
                                                       });
  ReorderBasicBlocksInReversePostOrder(&machine_ir);
  auto nonloop_nodes = FindNonloopNodes(&machine_ir);
  optimizer.PopulateOffsetsUsedForTesting(nonloop_nodes);
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  const ArenaVector<ArenaVector<std::pair<uint32_t, uint16_t>>> offsets_used =
      optimizer.GetOffsetsUsedForTesting();

  EXPECT_THAT(offsets_used.at(bb0->id()),
              testing::UnorderedElementsAre(std::pair{1, GetThreadStateRegOffset(0)},
                                            std::pair{1, GetThreadStateRegOffset(2)}));
}

// Test global guest context optimization when registers come from indirect predecessors.
TEST(MachineIRScalarGuestContextOptimizer, IndirectGlobalContextOptimization) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);

  builder.StartBasicBlock(bb0);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.GenPutImm(GetThreadStateRegOffset(3), 12321);
  builder.GenPutImm(GetThreadStateRegOffset(4), 12321);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(3));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(5));
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir, x86_64::OptimizeLocalParams());
  optimizer.RemoveLocalGuestContextAccesses();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto insn_it = bb2->insn_list().begin();
  EXPECT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegMemBaseDisp);

  insn_it = bb3->insn_list().begin();
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
}

TEST(MachineIRScalarGuestContextOptimizer, SuccessorsHaveDuplicateOffsets) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb0, bb2);

  builder.StartBasicBlock(bb0);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb2, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto optimizer = x86_64::ScalarGuestContextOptimizer(&machine_ir, x86_64::OptimizeLocalParams());
  optimizer.RemoveLocalGuestContextAccesses();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  const auto& global_mappings = optimizer.GetGlobalMappingsForTesting();
  size_t count = 0;
  for (const auto& offset : global_mappings.at(bb0->id())) {
    if (offset.disp == GetThreadStateRegOffset(1)) {
      ++count;
    }
  }
  EXPECT_EQ(count, 1UL);
}

// Test support for multiple predecessors.
TEST(MachineIRScalarGuestContextOptimizer, GlobalContextOptimizationMultiplePreds) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  auto reg00 = machine_ir.AllocVReg();
  auto reg01 = machine_ir.AllocVReg();
  auto reg12 = machine_ir.AllocVReg();
  auto reg22 = machine_ir.AllocVReg();
  auto reg13 = machine_ir.AllocVReg();
  auto reg23 = machine_ir.AllocVReg();
  auto reg24 = machine_ir.AllocVReg();
  auto reg30 = machine_ir.AllocVReg();
  auto reg31 = machine_ir.AllocVReg();
  auto reg32 = machine_ir.AllocVReg();
  auto reg33 = machine_ir.AllocVReg();
  auto reg34 = machine_ir.AllocVReg();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb0, bb2);
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  builder.StartBasicBlock(bb0);
  builder.GenGet(reg00, GetThreadStateRegOffset(0));
  builder.GenGet(reg01, GetThreadStateRegOffset(1));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb2, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(reg12, GetThreadStateRegOffset(2));
  builder.Gen<x86_64::MovqRegImm>(reg13, 33);
  builder.GenPut(GetThreadStateRegOffset(3), reg13);
  builder.GenPutImm(GetThreadStateRegOffset(4), 12321);
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.GenGet(reg22, GetThreadStateRegOffset(2));
  builder.GenGet(reg23, GetThreadStateRegOffset(3));
  builder.GenGet(reg24, GetThreadStateRegOffset(4));
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  // Test indirect predecessor only.
  builder.GenGet(reg30, GetThreadStateRegOffset(0));
  // Test indirect + direct predecessor.
  builder.GenGet(reg31, GetThreadStateRegOffset(1));
  // Test GET + GET.
  builder.GenGet(reg32, GetThreadStateRegOffset(2));
  // Test GET + PUT.
  builder.GenGet(reg33, GetThreadStateRegOffset(3));
  // Test GET + PutImm.
  builder.GenGet(reg34, GetThreadStateRegOffset(4));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir, x86_64::OptimizeLocalParams{});
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  EXPECT_TRUE(Contains(bb0->live_out(), reg00));
  EXPECT_TRUE(Contains(bb0->live_out(), reg01));

  EXPECT_TRUE(Contains(bb1->live_in(), reg00));
  EXPECT_TRUE(Contains(bb1->live_in(), reg01));

  struct Funcs {
    static void ExpectCopy(MachineInsnList::iterator insn_it,
                           MachineReg dst_reg,
                           MachineReg src_reg) {
      EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
      EXPECT_EQ((*insn_it)->RegAt(1), src_reg);
      EXPECT_EQ((*insn_it)->RegAt(0), dst_reg);
    };
    static void ExpectCopyLiveInOut(MachineInsnList::iterator insn_it,
                                    MachineBasicBlock* pred_bb,
                                    MachineBasicBlock* succ_bb,
                                    MachineReg dst_reg,
                                    MachineReg src_reg) {
      EXPECT_TRUE(Contains(pred_bb->live_out(), (*insn_it)->RegAt(0)));
      EXPECT_TRUE(Contains(succ_bb->live_in(), (*insn_it)->RegAt(0)));
      Funcs::ExpectCopy(insn_it, dst_reg, src_reg);
    };
  };

  auto insn_it = bb3->insn_list().begin();
  auto exp_reg0 = (*insn_it++)->RegAt(1);
  auto exp_reg1 = (*insn_it++)->RegAt(1);
  auto exp_reg2 = (*insn_it++)->RegAt(1);
  auto exp_reg3 = (*insn_it++)->RegAt(1);
  auto exp_reg4 = (*insn_it++)->RegAt(1);

  insn_it = bb3->insn_list().begin();
  Funcs::ExpectCopy(insn_it++, reg30, exp_reg0);
  Funcs::ExpectCopy(insn_it++, reg31, exp_reg1);
  Funcs::ExpectCopy(insn_it++, reg32, exp_reg2);
  Funcs::ExpectCopy(insn_it++, reg33, exp_reg3);
  Funcs::ExpectCopy(insn_it++, reg34, exp_reg4);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpJump);

  insn_it = std::next(bb2->insn_list().begin(), 3);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb2, bb3, exp_reg0, reg00);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb2, bb3, exp_reg1, reg01);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb2, bb3, exp_reg2, reg22);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb2, bb3, exp_reg3, reg23);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb2, bb3, exp_reg4, reg24);

  insn_it = std::next(bb1->insn_list().begin(), 5);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb1, bb3, exp_reg0, reg00);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb1, bb3, exp_reg1, reg01);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb1, bb3, exp_reg2, reg12);
  Funcs::ExpectCopyLiveInOut(insn_it++, bb1, bb3, exp_reg3, reg13);

  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegImm);
  EXPECT_EQ(x86_64::AsMachineInsnX86_64(*insn_it)->imm(), 12321UL);
}

// Test that we don't optimize when only a subset of predecessors has the mapping.
TEST(MachineIRScalarGuestContextOptimizer, GlobalContextOptSomePredsMissing) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb0, bb2);
  machine_ir.AddEdge(bb1, bb3);
  machine_ir.AddEdge(bb2, bb3);

  builder.StartBasicBlock(bb0);
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb1, bb2, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Branch>(bb3);

  builder.StartBasicBlock(bb3);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir, x86_64::OptimizeLocalParams{});
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto insn_it = std::next(bb1->insn_list().begin(), 2);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
  MachineReg exp_reg0 = (*insn_it++)->RegAt(0);
  EXPECT_TRUE(machine_ir.IsCPUStateGet(*insn_it));
  EXPECT_EQ(x86_64::AsMachineInsnX86_64(*insn_it)->disp(), berberis::GetThreadStateRegOffset(1));
  MachineReg exp_reg1 = (*insn_it)->RegAt(0);

  insn_it = std::next(bb2->insn_list().begin(), 2);
  EXPECT_TRUE(machine_ir.IsCPUStateGet(*insn_it));
  EXPECT_EQ(x86_64::AsMachineInsnX86_64(*insn_it)->disp(), berberis::GetThreadStateRegOffset(0));
  EXPECT_EQ((*insn_it++)->RegAt(0), exp_reg0);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it++)->RegAt(0), exp_reg1);

  insn_it = bb3->insn_list().begin();
  EXPECT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
}

TEST(MachineIRScalarGuestContextOptimizer, LimitRegisters) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();
  auto xreg0 = machine_ir.AllocVReg();
  auto xreg1 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<x86_64::MovqRegImm>(reg0, 0);
  builder.Gen<x86_64::MovqRegImm>(reg1, 0);
  builder.Gen<x86_64::AddqRegReg, x86_64::kNoSSA>(reg0, reg1, x86_64::kMachineRegFLAGS);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));

  if (DoesCpuStateHaveDedicatedSimdRegs()) {
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(5));
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(2));
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(5));
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(2));
    builder.Gen<x86_64::PxorXRegXReg, x86_64::kNoSSA>(xreg0, xreg0);
    builder.Gen<x86_64::PxorXRegXReg, x86_64::kNoSSA>(xreg1, xreg1);
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(0));
    builder.GenGet(machine_ir.AllocVReg(), GetThreadStateSimdRegOffset(5));
    builder.Gen<x86_64::PxorXRegXReg, x86_64::kNoSSA>(xreg0, xreg1);
  }
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir,
                                          x86_64::OptimizeLocalParams{
                                              .general_reg_limit = 2,
                                              .simd_reg_limit = 2,
                                          });
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  // Check instructions with general regs replaced.
  auto insn_it = bb->insn_list().begin();
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  // Last Get shouldn't get replaced because we go over the reg limit.
  insn_it = std::next(insn_it, 3);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);

  // Check instructions with simd regs replaced.
  if (DoesCpuStateHaveDedicatedSimdRegs()) {
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
    insn_it = std::next(insn_it, 2);
    // Should not be replaced since we would be over register limit.
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
    ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);

    insn_it++;
    ASSERT_EQ((*insn_it)->opcode(), kMachineOpJump);
  }
}

// Test that PrepareGlobalMappingsForSuccessors prioritizes keeping offsets that
// are closer in terms of position.
TEST(MachineIRScalarGuestContextOptimizer, PrepareGlobalMappingsPrioritizesByPos) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb0 = machine_ir.NewBasicBlock();
  auto bb1 = machine_ir.NewBasicBlock();
  auto bb2 = machine_ir.NewBasicBlock();
  auto bb3 = machine_ir.NewBasicBlock();
  machine_ir.AddEdge(bb0, bb1);
  machine_ir.AddEdge(bb1, bb2);
  machine_ir.AddEdge(bb1, bb3);

  builder.StartBasicBlock(bb0);
  builder.GenPut(GetThreadStateRegOffset(0), machine_ir.AllocVReg());
  builder.GenPut(GetThreadStateRegOffset(1), machine_ir.AllocVReg());
  builder.GenPut(GetThreadStateRegOffset(2), machine_ir.AllocVReg());
  builder.GenPut(GetThreadStateRegOffset(3), machine_ir.AllocVReg());
  builder.Gen<Branch>(bb1);

  builder.StartBasicBlock(bb1);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.Gen<CondBranch>(CodeEmitter::Condition::kZero, bb2, bb3, x86_64::kMachineRegFLAGS);

  builder.StartBasicBlock(bb2);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Jump>(kNullGuestAddr);

  builder.StartBasicBlock(bb3);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(3));
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir,
                                          x86_64::OptimizeLocalParams{
                                              .general_reg_limit = 4,
                                          });
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto insn_it = bb1->insn_list().begin();
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);

  insn_it = bb2->insn_list().begin();
  EXPECT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  // We should have prioritized offset(3) instead of this one.
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpMovqRegMemBaseDisp);

  insn_it = bb3->insn_list().begin();
  EXPECT_EQ((*insn_it)->opcode(), kMachineOpCopy);
}

// Test that we correctly clear mapping when the optimization pushes us over reg
// limit.
TEST(MachineIRScalarGuestContextOptimizer, LimitRegistersAfterOptimizing) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();
  auto reg2 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.GenGet(reg0, GetThreadStateRegOffset(0));
  builder.GenGet(reg1, GetThreadStateRegOffset(1));
  builder.GenGet(reg2, GetThreadStateRegOffset(2));
  builder.Gen<x86_64::AddqRegReg, x86_64::kNoSSA>(
      machine_ir.AllocVReg(), machine_ir.AllocVReg(), x86_64::kMachineRegFLAGS);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(2));
  builder.Gen<Copy>(machine_ir.AllocVReg(), reg2, kMeta<&x86_64::kGeneralReg64>);
  builder.Gen<Jump>(kNullGuestAddr);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir,
                                          x86_64::OptimizeLocalParams{
                                              .general_reg_limit = 4,
                                              .simd_reg_limit = 2,
                                          });
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  // Check instructions with general regs replaced.
  auto insn_it = bb->insn_list().begin();
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  insn_it++;
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  // This shouldn't be optimized as we should have hit the limit after the
  // previous optimization with reg0, reg2, and the two from Addq.
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  // This one should be optimized still because reg2 lifetime wouldn't be
  // extended.
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  ASSERT_EQ((*insn_it)->opcode(), kMachineOpJump);
}

TEST(MachineIRScalarGuestContextOptimizer, LimitRegistersWithOptimizedABI) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena, x86_64::MachineIR::ABI::kOptimizedEnabled);

  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.Gen<x86_64::Enter>();
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.Gen<x86_64::MovqRegImm>(reg0, 0);
  builder.Gen<x86_64::MovqRegImm>(reg1, 0);
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.Gen<x86_64::XorqRegReg, x86_64::kNoSSA>(reg0, reg1, x86_64::kMachineRegFLAGS);
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  // We subtract reg_limit by 6 when using OptimizedABI.
  x86_64::RemoveLocalGuestContextAccesses(&machine_ir,
                                          x86_64::OptimizeLocalParams{
                                              .general_reg_limit = 9,
                                              .simd_reg_limit = 0,
                                          });
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  auto insn_it = bb->insn_list().begin();

  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpEnter);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegImm);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegImm);
  // Nothing else should be optimized as we hit reg limit with rbp, reg0, and reg1.
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpXorqRegReg);
  ASSERT_EQ((*insn_it)->opcode(), kMachineOpJump);
}

// Test that we correctly clear mappings when the block uses too many registers
// not caused by optimizations.
TEST(MachineIRScalarGuestContextOptimizer, UnmapWhenOverused) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);
  x86_64::MachineIRBuilder builder(&machine_ir);

  auto bb = machine_ir.NewBasicBlock();
  auto reg0 = machine_ir.AllocVReg();
  auto reg1 = machine_ir.AllocVReg();

  builder.StartBasicBlock(bb);
  builder.GenGet(reg0, GetThreadStateRegOffset(0));
  builder.GenGet(reg1, GetThreadStateRegOffset(1));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(0));
  builder.GenGet(machine_ir.AllocVReg(), GetThreadStateRegOffset(1));
  builder.Gen<x86_64::XorqRegReg, x86_64::kNoSSA>(reg0, reg0, x86_64::kMachineRegFLAGS);
  builder.Gen<Jump>(kNullGuestAddr);

  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  x86_64::RemoveLocalGuestContextAccesses(&machine_ir,
                                          x86_64::OptimizeLocalParams{
                                              .general_reg_limit = 2,
                                              .simd_reg_limit = 0,
                                          });

  auto insn_it = bb->insn_list().begin();
  ASSERT_EQ(x86_64::CheckMachineIR(machine_ir), x86_64::kMachineIRCheckSuccess);

  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  // First copy should still work because reg0 lifetime not extended.
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpCopy);
  // This shouldn't be optimized since this would extend reg1's lifetime.
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpMovqRegMemBaseDisp);
  ASSERT_EQ((*insn_it++)->opcode(), kMachineOpXorqRegReg);
  ASSERT_EQ((*insn_it)->opcode(), kMachineOpJump);
}

TEST(MachineIRScalarGuestContextOptimizer, AddOffsetIfNotIgnored) {
  Arena arena;
  x86_64::MachineIR machine_ir(&arena);

  x86_64::ScalarGuestContextOptimizer optimizer(&machine_ir,
                                                x86_64::OptimizeLocalParams{
                                                    .general_reg_limit = 2,
                                                    .simd_reg_limit = 2,
                                                });

  x86_64::ScalarGuestContextOptimizer::OffsetPopulator offset_populator(optimizer);

  ArenaVector<std::pair<uint32_t, uint16_t>> offsets(&arena);
  offset_populator.AddOffsetIfNotIgnored(offsets, 0, GetThreadStateRegOffset(0));
  // Should be ignored due to duplicate.
  offset_populator.AddOffsetIfNotIgnored(offsets, 1, GetThreadStateRegOffset(0));
  offset_populator.AddOffsetIfNotIgnored(offsets, 1, GetThreadStateRegOffset(1));
  // Should be ignored because full.
  offset_populator.AddOffsetIfNotIgnored(offsets, 2, GetThreadStateRegOffset(2));

  std::vector<std::pair<uint32_t, uint16_t>> expected_offsets{
      std::pair{0, GetThreadStateRegOffset(0)}, std::pair{1, GetThreadStateRegOffset(1)}};

  if (DoesCpuStateHaveDedicatedSimdRegs()) {
    offset_populator.AddOffsetIfNotIgnored(offsets, 3, GetThreadStateSimdRegOffset(0));
    // Should be ignored due to duplicate.
    offset_populator.AddOffsetIfNotIgnored(offsets, 4, GetThreadStateSimdRegOffset(0));
    offset_populator.AddOffsetIfNotIgnored(offsets, 4, GetThreadStateSimdRegOffset(4));
    // Should be ignored because full.
    offset_populator.AddOffsetIfNotIgnored(offsets, 5, GetThreadStateSimdRegOffset(5));

    expected_offsets.push_back(std::pair{3, GetThreadStateSimdRegOffset(0)});
    expected_offsets.push_back(std::pair{4, GetThreadStateSimdRegOffset(4)});
  }

  EXPECT_THAT(offsets, testing::ElementsAreArray(expected_offsets));
}

}  // namespace

}  // namespace berberis
