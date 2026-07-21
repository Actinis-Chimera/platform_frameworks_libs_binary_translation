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

// --- DecodeSimdThreeSame Switch Case Tests ---

// SIMD AND.
TEST(Arm64InsnTest, ThreeSameAnd) {
  __uint128_t op1 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  __uint128_t op2 = MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL);
  constexpr auto kAnd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("and %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kAnd(op1, op2), MakeUInt128(0x3030'3030'3030'3030ULL, 0x3030'3030'3030'3030ULL));
}

// SIMD AND NOT.
TEST(Arm64InsnTest, ThreeSameBic) {
  __uint128_t op1 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  __uint128_t op2 = MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL);
  constexpr auto kBic = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("bic %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kBic(op1, op2), MakeUInt128(0xc0c0'c0c0'c0c0'c0c0ULL, 0xc0c0'c0c0'c0c0'c0c0ULL));
}

// SIMD OR.
TEST(Arm64InsnTest, ThreeSameOrr) {
  __uint128_t op1 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  __uint128_t op2 = MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0x0f0f'0f0f'0f0f'0f0fULL);
  constexpr auto kOrr = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orr %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kOrr(op1, op2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL));
}

// SIMD OR NOT.
TEST(Arm64InsnTest, ThreeSameOrn) {
  __uint128_t op1 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  __uint128_t op2 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  constexpr auto kOrn = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orn %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kOrn(op1, op2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL));
}

// SIMD XOR.
TEST(Arm64InsnTest, ThreeSameEor) {
  __uint128_t op1 = MakeUInt128(0xf0f0'f0f0'f0f0'f0f0ULL, 0xf0f0'f0f0'f0f0'f0f0ULL);
  __uint128_t op2 = MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL);
  constexpr auto kEor = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("eor %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kEor(op1, op2), MakeUInt128(0xc3c3'c3c3'c3c3'c3c3ULL, 0xc3c3'c3c3'c3c3'c3c3ULL));
}

// SIMD bitwise select.
TEST(Arm64InsnTest, ThreeSameBsl) {
  __uint128_t mask = MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0x0f0f'0f0f'0f0f'0f0fULL);
  __uint128_t op1 = MakeUInt128(0xaaaa'aaaa'aaaa'aaaaULL, 0xaaaa'aaaa'aaaa'aaaaULL);
  __uint128_t op2 = MakeUInt128(0x5555'5555'5555'5555ULL, 0x5555'5555'5555'5555ULL);
  constexpr auto kBsl = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bsl %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kBsl(op1, op2, mask), MakeUInt128(0x5a5a'5a5a'5a5a'5a5aULL, 0x5a5a'5a5a'5a5a'5a5aULL));
}

// SIMD bitwise insert if true.
TEST(Arm64InsnTest, ThreeSameBit) {
  __uint128_t mask = MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0x0f0f'0f0f'0f0f'0f0fULL);
  __uint128_t op1 = MakeUInt128(0xaaaa'aaaa'aaaa'aaaaULL, 0xaaaa'aaaa'aaaa'aaaaULL);
  __uint128_t op2 = MakeUInt128(0x5555'5555'5555'5555ULL, 0x5555'5555'5555'5555ULL);
  constexpr auto kBit = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bit %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kBit(op1, op2, mask), MakeUInt128(0x0a0a'0a0a'0a0a'0a0aULL, 0x0a0a'0a0a'0a0a'0a0aULL));
}

// SIMD bitwise insert if false.
TEST(Arm64InsnTest, ThreeSameBif) {
  __uint128_t mask = MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0x0f0f'0f0f'0f0f'0f0fULL);
  __uint128_t op1 = MakeUInt128(0xaaaa'aaaa'aaaa'aaaaULL, 0xaaaa'aaaa'aaaa'aaaaULL);
  __uint128_t op2 = MakeUInt128(0x5555'5555'5555'5555ULL, 0x5555'5555'5555'5555ULL);
  constexpr auto kBif = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("bif %0.16b, %1.16b, %2.16b");
  EXPECT_EQ(kBif(op1, op2, mask), MakeUInt128(0xafaf'afaf'afaf'afafULL, 0xafaf'afaf'afaf'afafULL));
}

// SIMD saturating add.
TEST(Arm64InsnTest, ThreeSameSqadd) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSqadd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqadd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqadd(op1, op2), MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL));
}

TEST(Arm64InsnTest, ThreeSameUqadd) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUqadd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uqadd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUqadd(op1, op2), MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL));
}

// SIMD rounding halving add.
TEST(Arm64InsnTest, ThreeSameSrhadd) {
  __uint128_t op1 = MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL);
  constexpr auto kSrhadd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srhadd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSrhadd(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUrhadd) {
  __uint128_t op1 = MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL);
  constexpr auto kUrhadd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urhadd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUrhadd(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD halving subtract.
TEST(Arm64InsnTest, ThreeSameShsub) {
  __uint128_t op1 = MakeUInt128(0x0000'000a'0000'000aULL, 0x0000'000a'0000'000aULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kShsub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shsub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kShsub(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUhsub) {
  __uint128_t op1 = MakeUInt128(0x0000'000a'0000'000aULL, 0x0000'000a'0000'000aULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUhsub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uhsub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUhsub(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD saturating subtract.
TEST(Arm64InsnTest, ThreeSameSqsub) {
  __uint128_t op1 = MakeUInt128(0x0000'000a'0000'000aULL, 0x0000'000a'0000'000aULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSqsub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqsub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqsub(op1, op2), MakeUInt128(0x0000'0008'0000'0008ULL, 0x0000'0008'0000'0008ULL));
}

TEST(Arm64InsnTest, ThreeSameUqsub) {
  __uint128_t op1 = MakeUInt128(0x0000'000a'0000'000aULL, 0x0000'000a'0000'000aULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUqsub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uqsub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUqsub(op1, op2), MakeUInt128(0x0000'0008'0000'0008ULL, 0x0000'0008'0000'0008ULL));
}

}  // namespace
