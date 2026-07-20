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

// --- INS (Insert Element) Tests ---

// INS (general) - Insert from General Purpose Register (GPR)
TEST(Arm64InsnTest, InsGeneral) {
  uint64_t arg = 0xffff'eeee'dddd'ccccULL;
  __uint128_t res = MakeUInt128(0x1111'aaaa'2222'bbbbULL, 0x3333'cccc'4444'ddddULL);

  // 8-bit (Byte)
  constexpr auto InsByte = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("ins %0.b[3], %w1");
  EXPECT_EQ(InsByte(arg, res), MakeUInt128(0x1111'aaaa'cc22'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 16-bit (Halfword)
  constexpr auto InsHalf = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("ins %0.h[2], %w1");
  EXPECT_EQ(InsHalf(arg, res), MakeUInt128(0x1111'cccc'2222'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 32-bit (Word)
  constexpr auto InsWord = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("ins %0.s[1], %w1");
  EXPECT_EQ(InsWord(arg, res), MakeUInt128(0xdddd'cccc'2222'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 64-bit (Doubleword)
  constexpr auto InsDouble = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("ins %0.d[1], %x1");
  EXPECT_EQ(InsDouble(arg, res), MakeUInt128(0x1111'aaaa'2222'bbbbULL, 0xffff'eeee'dddd'ccccULL));
}

// INS (element) - Insert from Vector Register Element
TEST(Arm64InsnTest, InsElement) {
  __uint128_t dst = MakeUInt128(0x1111'aaaa'2222'bbbbULL, 0x3333'cccc'4444'ddddULL);
  __uint128_t src = MakeUInt128(0x9999'8888'7777'6666ULL, 0x5555'4444'3333'2222ULL);

  // 8-bit (Byte) - Insert src.b[0] (0x66) into dst.b[3]
  constexpr auto kInsByte = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ins %0.b[3], %1.b[0]");
  EXPECT_EQ(kInsByte(src, dst), MakeUInt128(0x1111'aaaa'6622'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 16-bit (Halfword) - Insert src.h[1] (0x7777) into dst.h[2]
  constexpr auto kInsHalf = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ins %0.h[2], %1.h[1]");
  EXPECT_EQ(kInsHalf(src, dst), MakeUInt128(0x1111'7777'2222'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 32-bit (Word) - Insert src.s[2] (0x3333'2222) into dst.s[1]
  constexpr auto kInsWord = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ins %0.s[1], %1.s[2]");
  EXPECT_EQ(kInsWord(src, dst), MakeUInt128(0x3333'2222'2222'bbbbULL, 0x3333'cccc'4444'ddddULL));

  // 64-bit (Doubleword) - Insert src.d[1] (0x5555'4444'3333'2222) into dst.d[0]
  constexpr auto kInsDouble = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ins %0.d[0], %1.d[1]");
  EXPECT_EQ(kInsDouble(src, dst), MakeUInt128(0x5555'4444'3333'2222ULL, 0x3333'cccc'4444'ddddULL));
}

}  // namespace
