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

TEST(Arm64InsnTest, Adrp_SamePage) {
  uint64_t adrp_val = 0;
  uint64_t pc_val = 0;

  asm volatile(
      "adrp %0, 1f\n\t"
      "1:\n\t"
      "adr %1, 1b\n\t"
      : "=r"(adrp_val), "=r"(pc_val)
      :
      : "cc");

  // adrp_val should be Page(1:)
  // pc_val should be 1:
  // Page(1:) is (1: & ~0xfff)

  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, pc_val & ~0xfffULL);
}

TEST(Arm64InsnTest, Adrp_OffsetPage) {
  uint64_t adrp_val = 0;
  uint64_t pc_val = 0;

  asm volatile(
      "1:\n\t"
      "adrp %0, 1b + 4096\n\t"  // Target is 1: + 4KB (should be next page)
      "adr %1, 1b\n\t"
      : "=r"(adrp_val), "=r"(pc_val)
      :
      : "cc");

  // pc_val is 1:
  // Target is 1: + 4096
  // adrp_val should be Page(1: + 4096)

  uint64_t target = pc_val + 4096;
  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, target & ~0xfffULL);
}

TEST(Arm64InsnTest, Adrp_NegativeOffsetPage) {
  uint64_t adrp_val = 0;
  uint64_t pc_val = 0;

  asm volatile(
      "1:\n\t"
      "adrp %0, 1b - 4096\n\t"  // Target is 1: - 4KB (should be previous page)
      "adr %1, 1b\n\t"
      : "=r"(adrp_val), "=r"(pc_val)
      :
      : "cc");

  // pc_val is 1:
  // Target is 1: - 4096
  // adrp_val should be Page(1: - 4096)

  uint64_t target = pc_val - 4096;
  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, target & ~0xfffULL);
}

}  // namespace
