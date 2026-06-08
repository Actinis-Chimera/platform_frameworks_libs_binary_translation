/*
 * Copyright (C) 2019 The Android Open Source Project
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

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

#include "utility.h"

namespace {

TEST(Arm64InsnTest, BitfieldRightInsertion) {
  uint64_t arg = 0x3276'5618'0937'7344ULL;
  uint64_t res = 0x1668'0396'2657'9787ULL;
  constexpr auto Bfm = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %x0, %x1, #4, #39");
  ASSERT_EQ(Bfm(arg, res), 0x1668'0391'8093'7734ULL);
}

__uint128_t BitwiseSelect(__uint128_t mask, __uint128_t src1, __uint128_t src2) {
  return (src1 & mask) | (src2 & ~mask);
}

TEST(Arm64InsnTest, BitwiseInsertIfFalseInt8x16) {
  __uint128_t op1 = MakeUInt128(0x1234'5678'9abc'def0ULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t op2 = MakeUInt128(0x0101'0101'0101'0101ULL, 0x0202'0202'0202'0202ULL);
  __uint128_t op3 = MakeUInt128(0x8080'8080'8080'8080ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bif %0.16b, %1.16b, %2.16b")(op1, op2, op3);
  ASSERT_EQ(res, BitwiseSelect(op2, op3, op1));
}

TEST(Arm64InsnTest, BitwiseInsertIfFalseInt8x8) {
  __uint128_t op1 = MakeUInt128(0x7067'9821'4808'6513ULL, 0x2823'0664'7093'8446ULL);
  __uint128_t op2 = MakeUInt128(0x5964'4622'9489'5493ULL, 0x0381'9644'2881'0975ULL);
  __uint128_t op3 = MakeUInt128(0x0348'6104'5432'6648ULL, 0x2133'9360'7260'2491ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bif %0.8b, %1.8b, %2.8b")(op1, op2, op3);
  ASSERT_EQ(res, static_cast<uint64_t>(BitwiseSelect(op2, op3, op1)));
}

TEST(Arm64InsnTest, BitwiseInsertIfTrueInt8x16) {
  __uint128_t op1 = MakeUInt128(0x1234'5678'9abc'def0ULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t op2 = MakeUInt128(0x0101'0101'0101'0101ULL, 0x0202'0202'0202'0202ULL);
  __uint128_t op3 = MakeUInt128(0x8080'8080'8080'8080ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bit %0.16b, %1.16b, %2.16b")(op1, op2, op3);
  ASSERT_EQ(res, BitwiseSelect(op2, op1, op3));
}

TEST(Arm64InsnTest, BitwiseInsertIfTrueInt8x8) {
  __uint128_t op1 = MakeUInt128(0x3678'9259'0360'0113ULL, 0x3053'0548'8204'6652ULL);
  __uint128_t op2 = MakeUInt128(0x9326'1179'3105'1185ULL, 0x4807'4462'3799'6274ULL);
  __uint128_t op3 = MakeUInt128(0x6430'8602'1394'9463ULL, 0x9522'4737'1907'0217ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bit %0.8b, %1.8b, %2.8b")(op1, op2, op3);
  ASSERT_EQ(res, static_cast<uint64_t>(BitwiseSelect(op2, op1, op3)));
}

TEST(Arm64InsnTest, BitwiseSelectInt8x16) {
  __uint128_t op1 = MakeUInt128(0x1234'5678'9abc'def0ULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t op2 = MakeUInt128(0x0101'0101'0101'0101ULL, 0x0202'0202'0202'0202ULL);
  __uint128_t op3 = MakeUInt128(0x8080'8080'8080'8080ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bsl %0.16b, %1.16b, %2.16b")(op1, op2, op3);
  ASSERT_EQ(res, BitwiseSelect(op3, op1, op2));
}

TEST(Arm64InsnTest, BitwiseSelectInt8x8) {
  __uint128_t op1 = MakeUInt128(0x2000'5681'2714'5263ULL, 0x5608'2778'5771'3427ULL);
  __uint128_t op2 = MakeUInt128(0x0792'2796'8925'8923ULL, 0x5420'1995'6112'1290ULL);
  __uint128_t op3 = MakeUInt128(0x8372'9780'4995'1059ULL, 0x7317'3281'6096'3185ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bsl %0.8b, %1.8b, %2.8b")(op1, op2, op3);
  ASSERT_EQ(res, static_cast<uint64_t>(BitwiseSelect(op3, op1, op2)));
}

}  // namespace
