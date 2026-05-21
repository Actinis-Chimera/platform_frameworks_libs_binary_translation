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

#include "gtest/gtest.h"

#include <cstdint>

namespace {

TEST(Arm64InsnTest, Adr_SelfAndForwardAndBackward) {
  uint64_t pc_base = 0;
  uint64_t adr_forward = 0;
  uint64_t adr_backward = 0;

  // We use asm volatile to prevent the compiler from optimizing or reordering.
  asm volatile(
      "1:\n\t"
      "adr %0, .\n\t"   // pc_base = address of this instruction (1:)
      "adr %1, 2f\n\t"  // adr_forward = address of 2:
      "nop\n\t"
      "2:\n\t"
      "adr %2, 1b\n\t"  // adr_backward = address of 1:
      : "=r"(pc_base), "=r"(adr_forward), "=r"(adr_backward)
      :
      : "cc");

  // 1: adr %0, .  (PC = pc_base)
  // 2: adr %1, 2f (PC = pc_base + 4)
  // 3: nop        (PC = pc_base + 8)
  // 4: 2:         (PC = pc_base + 12)
  // 5: adr %2, 1b (PC = pc_base + 12)
  //
  // adr_forward should point to 2: which is pc_base + 12.
  // adr_backward should point to 1: which is pc_base.

  EXPECT_NE(pc_base, 0U);
  EXPECT_EQ(adr_backward, pc_base);
  EXPECT_EQ(adr_forward, pc_base + 12);
}

TEST(Arm64InsnTest, Adr_Difference) {
  uint64_t adr1 = 0;
  uint64_t adr2 = 0;

  asm volatile(
      "adr %0, .\n\t"
      "nop\n\t"
      "adr %1, .\n\t"
      : "=r"(adr1), "=r"(adr2)
      :
      : "cc");

  // adr1 is at PC
  // nop is at PC + 4
  // adr2 is at PC + 8
  EXPECT_NE(adr1, 0U);
  EXPECT_EQ(adr2 - adr1, 8U);
}

}  // namespace
