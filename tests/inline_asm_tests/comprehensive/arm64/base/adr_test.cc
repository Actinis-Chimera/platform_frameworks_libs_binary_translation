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

TEST(Arm64InsnTest, Adr_SelfAndForwardAndBackward) {
  constexpr auto AdrForwardBackward = ASM_INSN_WRAP_FUNC_RRR_RES_CLOBBER(
      "1:\n\t"
      "adr %x0, .\n\t"
      "adr %x1, 2f\n\t"
      "nop\n\t"
      "2:\n\t"
      "adr %x2, 1b\n\t",
      ("cc"));
  auto [pc_base, adr_forward, adr_backward] = AdrForwardBackward();

  EXPECT_NE(pc_base, 0U);
  EXPECT_EQ(adr_backward, pc_base);
  EXPECT_EQ(adr_forward, pc_base + 12);
}

TEST(Arm64InsnTest, Adr_Difference) {
  constexpr auto AdrDifference = ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(
      "adr %x0, .\n\t"
      "nop\n\t"
      "adr %x1, .\n\t",
      ("cc"));
  auto [adr1, adr2] = AdrDifference();

  EXPECT_NE(adr1, 0U);
  EXPECT_EQ(adr2 - adr1, 8U);
}

}  // namespace
