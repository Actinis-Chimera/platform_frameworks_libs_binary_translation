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

#include "utility.h"

namespace {

TEST(Arm64InsnTest, Adrp_SamePage) {
  constexpr auto AdrpSamePage = ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(
      "adrp %x0, 1f\n\t"
      "1:\n\t"
      "adr %x1, 1b\n\t",
      ("cc"));
  auto [adrp_val, pc_val] = AdrpSamePage();

  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, pc_val & ~0xfffULL);
}

TEST(Arm64InsnTest, Adrp_OffsetPage) {
  constexpr auto AdrpOffsetPage = ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(
      "1:\n\t"
      "adrp %x0, 1b + 4096\n\t"
      "adr %x1, 1b\n\t",
      ("cc"));
  auto [adrp_val, pc_val] = AdrpOffsetPage();

  uint64_t target = pc_val + 4096;
  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, target & ~0xfffULL);
}

TEST(Arm64InsnTest, Adrp_NegativeOffsetPage) {
  constexpr auto AdrpNegativeOffsetPage = ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(
      "1:\n\t"
      "adrp %x0, 1b - 4096\n\t"
      "adr %x1, 1b\n\t",
      ("cc"));
  auto [adrp_val, pc_val] = AdrpNegativeOffsetPage();

  uint64_t target = pc_val - 4096;
  EXPECT_NE(pc_val, 0U);
  EXPECT_EQ(adrp_val & 0xfff, 0U);
  EXPECT_EQ(adrp_val, target & ~0xfffULL);
}

}  // namespace
