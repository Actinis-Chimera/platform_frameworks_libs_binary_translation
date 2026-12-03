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

constexpr auto Extr64_0 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("extr %x0, %x1, %x2, #0");
constexpr auto Extr64_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("extr %x0, %x1, %x2, #32");

constexpr auto Extr32_0 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("extr %w0, %w1, %w2, #0");
constexpr auto Extr32_16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("extr %w0, %w1, %w2, #16");

TEST(Arm64InsnTest, Extr64) {
  uint64_t hi = 0x1111'2222'3333'4444ULL;
  uint64_t lo = 0x5555'6666'7777'8888ULL;

  // #0 shift extracts the lower register unmodified.
  EXPECT_EQ(Extr64_0(hi, lo), lo);

  // #32 shift extracts upper 32 bits of lo as lower half, lower 32 bits of hi as upper half.
  EXPECT_EQ(Extr64_32(hi, lo), 0x3333'4444'5555'6666ULL);
}

TEST(Arm64InsnTest, Extr32) {
  uint32_t hi = 0x1122'3344U;
  uint32_t lo = 0x5566'7788U;

  // #0 shift extracts the lower register unmodified.
  EXPECT_EQ(Extr32_0(hi, lo), lo);

  // #16 shift extracts upper 16 bits of lo as lower half, lower 16 bits of hi as upper half.
  EXPECT_EQ(Extr32_16(hi, lo), 0x3344'5566U);
}

}  // namespace
