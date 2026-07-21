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

// SIMD compare greater.
TEST(Arm64InsnTest, ThreeSameCmgt) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kCmgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmgt %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmgt(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, ThreeSameCmhi) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kCmhi = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhi %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmhi(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

// SIMD compare greater equal.
TEST(Arm64InsnTest, ThreeSameCmge) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0002'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kCmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmge %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmge(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, ThreeSameCmhs) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0002'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kCmhs = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhs %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmhs(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

// SIMD non-rounding shift left.
TEST(Arm64InsnTest, ThreeSameSshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ushl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD saturating shift left by register.
TEST(Arm64InsnTest, ThreeSameSqshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSqshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUqshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUqshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uqshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUqshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD rounding shift left.
TEST(Arm64InsnTest, ThreeSameSrshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSrshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUrshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUrshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD saturating rounding shift left.
TEST(Arm64InsnTest, ThreeSameSqrshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSqrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqrshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqrshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

TEST(Arm64InsnTest, ThreeSameUqrshl) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUqrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uqrshl %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUqrshl(op1, op2), MakeUInt128(0x0000'0004'0000'0004ULL, 0x0000'0004'0000'0004ULL));
}

// SIMD maximum.
TEST(Arm64InsnTest, ThreeSameSmax) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSmax(op1, op2), MakeUInt128(0x0000'0005'0000'0002ULL, 0x0000'0005'0000'0002ULL));
}

TEST(Arm64InsnTest, ThreeSameUmax) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUmax(op1, op2), MakeUInt128(0x0000'0005'0000'0002ULL, 0x0000'0005'0000'0002ULL));
}

// SIMD minimum.
TEST(Arm64InsnTest, ThreeSameSmin) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSmin(op1, op2), MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0002'0000'0001ULL));
}

TEST(Arm64InsnTest, ThreeSameUmin) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUmin(op1, op2), MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0002'0000'0001ULL));
}

// SIMD absolute difference.
TEST(Arm64InsnTest, ThreeSameSabd) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sabd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSabd(op1, op2), MakeUInt128(0x0000'0003'0000'0001ULL, 0x0000'0003'0000'0001ULL));
}

TEST(Arm64InsnTest, ThreeSameUabd) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uabd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUabd(op1, op2), MakeUInt128(0x0000'0003'0000'0001ULL, 0x0000'0003'0000'0001ULL));
}

// SIMD absolute difference accumulate.
TEST(Arm64InsnTest, ThreeSameSaba) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSaba = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("saba %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSaba(op1, op2, 0U), MakeUInt128(0x0000'0003'0000'0001ULL, 0x0000'0003'0000'0001ULL));
}

TEST(Arm64InsnTest, ThreeSameUaba) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUaba = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("uaba %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUaba(op1, op2, 0U), MakeUInt128(0x0000'0003'0000'0001ULL, 0x0000'0003'0000'0001ULL));
}

// SIMD add.
TEST(Arm64InsnTest, ThreeSameAdd) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0001'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kAdd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("add %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kAdd(op1, op2), MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL));
}

// SIMD compare test.
TEST(Arm64InsnTest, ThreeSameCmtst) {
  __uint128_t op1 = MakeUInt128(0x0000'0003'0000'0001ULL, 0x0000'0003'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0004ULL, 0x0000'0002'0000'0004ULL);
  constexpr auto kCmtst = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmtst %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmtst(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

// SIMD multiply and accumulate.
TEST(Arm64InsnTest, ThreeSameMla) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL);
  constexpr auto kMla = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("mla %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kMla(op1, op2, 0U), MakeUInt128(0x0000'0006'0000'0006ULL, 0x0000'0006'0000'0006ULL));
}

// SIMD multiply.
TEST(Arm64InsnTest, ThreeSameMul) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL);
  constexpr auto kMul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("mul %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kMul(op1, op2), MakeUInt128(0x0000'0006'0000'0006ULL, 0x0000'0006'0000'0006ULL));
}

// SIMD maximum pairwise.
TEST(Arm64InsnTest, ThreeSameSmaxp) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSmaxp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSmaxp(op1, op2), MakeUInt128(0x0000'0005'0000'0005ULL, 0x0000'0002'0000'0002ULL));
}

TEST(Arm64InsnTest, ThreeSameUmaxp) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUmaxp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUmaxp(op1, op2), MakeUInt128(0x0000'0005'0000'0005ULL, 0x0000'0002'0000'0002ULL));
}

// SIMD minimum pairwise.
TEST(Arm64InsnTest, ThreeSameSminp) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSminp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSminp(op1, op2), MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0002'0000'0002ULL));
}

TEST(Arm64InsnTest, ThreeSameUminp) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0001ULL, 0x0000'0005'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kUminp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kUminp(op1, op2), MakeUInt128(0x0000'0001'0000'0001ULL, 0x0000'0002'0000'0002ULL));
}

// SIMD pairwise add.
TEST(Arm64InsnTest, ThreeSameAddp) {
  __uint128_t op1 = MakeUInt128(0x0000'0001'0000'0002ULL, 0x0000'0003'0000'0004ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0005'0000'0006ULL, 0x0000'0007'0000'0008ULL);
  constexpr auto kAddp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kAddp(op1, op2), MakeUInt128(0x0000'0007'0000'0003ULL, 0x0000'000f'0000'000bULL));
}

// SIMD float max number / min number.
TEST(Arm64InsnTest, ThreeSameFmaxnm) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFmaxnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmaxnm(op1, op2), MakeF32x4(4.0f, 5.0f, 6.0f, 3.0f));
}

TEST(Arm64InsnTest, ThreeSameFminnm) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFminnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnm %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFminnm(op1, op2), MakeF32x4(1.0f, 2.0f, 2.0f, 1.0f));
}

// SIMD float multiply accumulate / subtract.
TEST(Arm64InsnTest, ThreeSameFmla) {
  __uint128_t op1 = MakeF32x4(2.0f, 2.0f, 2.0f, 2.0f);
  __uint128_t op2 = MakeF32x4(3.0f, 3.0f, 3.0f, 3.0f);
  __uint128_t acc = MakeF32x4(1.0f, 1.0f, 1.0f, 1.0f);
  constexpr auto kFmla = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmla %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmla(op1, op2, acc), MakeF32x4(7.0f, 7.0f, 7.0f, 7.0f));
}

TEST(Arm64InsnTest, ThreeSameFmls) {
  __uint128_t op1 = MakeF32x4(2.0f, 2.0f, 2.0f, 2.0f);
  __uint128_t op2 = MakeF32x4(3.0f, 3.0f, 3.0f, 3.0f);
  __uint128_t acc = MakeF32x4(10.0f, 10.0f, 10.0f, 10.0f);
  constexpr auto kFmls = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmls %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmls(op1, op2, acc), MakeF32x4(4.0f, 4.0f, 4.0f, 4.0f));
}

// SIMD float add / subtract.
TEST(Arm64InsnTest, ThreeSameFadd) {
  __uint128_t op1 = MakeF32x4(1.0f, 2.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(5.0f, 6.0f, 7.0f, 8.0f);
  constexpr auto kFadd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fadd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFadd(op1, op2), MakeF32x4(6.0f, 8.0f, 10.0f, 12.0f));
}

TEST(Arm64InsnTest, ThreeSameFsub) {
  __uint128_t op1 = MakeF32x4(5.0f, 6.0f, 7.0f, 8.0f);
  __uint128_t op2 = MakeF32x4(1.0f, 2.0f, 3.0f, 4.0f);
  constexpr auto kFsub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fsub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFsub(op1, op2), MakeF32x4(4.0f, 4.0f, 4.0f, 4.0f));
}

// SIMD float compare equal.
TEST(Arm64InsnTest, ThreeSameFcmeq) {
  __uint128_t op1 = MakeF32x4(1.0f, 2.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(1.0f, 0.0f, 3.0f, 0.0f);
  constexpr auto kFcmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmeq %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFcmeq(op1, op2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'ffff'ffffULL));
}

// SIMD float max / min.
TEST(Arm64InsnTest, ThreeSameFmax) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmax %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmax(op1, op2), MakeF32x4(4.0f, 5.0f, 6.0f, 3.0f));
}

TEST(Arm64InsnTest, ThreeSameFmin) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmin %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmin(op1, op2), MakeF32x4(1.0f, 2.0f, 2.0f, 1.0f));
}

// SIMD subtract.
TEST(Arm64InsnTest, ThreeSameSub) {
  __uint128_t op1 = MakeUInt128(0x0000'0005'0000'0005ULL, 0x0000'0005'0000'0005ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kSub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSub(op1, op2), MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL));
}

// SIMD compare equal.
TEST(Arm64InsnTest, ThreeSameCmeq) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0002'0000'0001ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  constexpr auto kCmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmeq %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kCmeq(op1, op2), MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'0000'0000ULL));
}

// SIMD multiply and subtract.
TEST(Arm64InsnTest, ThreeSameMls) {
  __uint128_t op1 = MakeUInt128(0x0000'0002'0000'0002ULL, 0x0000'0002'0000'0002ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0003'0000'0003ULL, 0x0000'0003'0000'0003ULL);
  __uint128_t acc = MakeUInt128(0x0000'0010'0000'0010ULL, 0x0000'0010'0000'0010ULL);
  constexpr auto kMls = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("mls %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kMls(op1, op2, acc), MakeUInt128(0x0000'000a'0000'000aULL, 0x0000'000a'0000'000aULL));
}

// SIMD float multiply extended.
TEST(Arm64InsnTest, ThreeSameFmulx) {
  __uint128_t op1 = MakeF32x4(2.0f, 3.0f, 4.0f, 5.0f);
  __uint128_t op2 = MakeF32x4(3.0f, 4.0f, 5.0f, 6.0f);
  constexpr auto kFmulx = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmulx %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmulx(op1, op2), MakeF32x4(6.0f, 12.0f, 20.0f, 30.0f));
}

// SIMD float multiply.
TEST(Arm64InsnTest, ThreeSameFmul) {
  __uint128_t op1 = MakeF32x4(2.0f, 3.0f, 4.0f, 5.0f);
  __uint128_t op2 = MakeF32x4(3.0f, 4.0f, 5.0f, 6.0f);
  constexpr auto kFmul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmul %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmul(op1, op2), MakeF32x4(6.0f, 12.0f, 20.0f, 30.0f));
}

// SIMD polynomial multiply.
TEST(Arm64InsnTest, ThreeSamePmul) {
  __uint128_t op1 = MakeUInt128(0x0101'0101'0101'0101ULL, 0x0101'0101'0101'0101ULL);
  __uint128_t op2 = MakeUInt128(0x0303'0303'0303'0303ULL, 0x0303'0303'0303'0303ULL);
  constexpr auto kPmul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmul %0.8b, %1.8b, %2.8b");
  EXPECT_EQ(kPmul(op1, op2), MakeUInt128(0x0303'0303'0303'0303ULL, 0U));
}

// SIMD float max number pairwise / min number pairwise.
TEST(Arm64InsnTest, ThreeSameFmaxnmp) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFmaxnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnmp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmaxnmp(op1, op2), MakeF32x4(5.0f, 3.0f, 4.0f, 6.0f));
}

TEST(Arm64InsnTest, ThreeSameFminnmp) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFminnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnmp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFminnmp(op1, op2), MakeF32x4(1.0f, 2.0f, 2.0f, 1.0f));
}

// SIMD float add pairwise / absolute difference.
TEST(Arm64InsnTest, ThreeSameFaddp) {
  __uint128_t op1 = MakeF32x4(1.0f, 2.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(5.0f, 6.0f, 7.0f, 8.0f);
  constexpr auto kFaddp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("faddp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFaddp(op1, op2), MakeF32x4(3.0f, 7.0f, 11.0f, 15.0f));
}

TEST(Arm64InsnTest, ThreeSameFabd) {
  __uint128_t op1 = MakeF32x4(5.0f, 6.0f, 7.0f, 8.0f);
  __uint128_t op2 = MakeF32x4(1.0f, 2.0f, 3.0f, 4.0f);
  constexpr auto kFabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fabd %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFabd(op1, op2), MakeF32x4(4.0f, 4.0f, 4.0f, 4.0f));
}

// SIMD float compare greater equal / greater than.
TEST(Arm64InsnTest, ThreeSameFcmge) {
  __uint128_t op1 = MakeF32x4(2.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 2.0f, 2.0f, 5.0f);
  constexpr auto kFcmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmge %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFcmge(op1, op2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'ffff'ffffULL));
}

TEST(Arm64InsnTest, ThreeSameFcmgt) {
  __uint128_t op1 = MakeF32x4(3.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 2.0f, 2.0f, 5.0f);
  constexpr auto kFcmgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmgt %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFcmgt(op1, op2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'ffff'ffffULL));
}

// SIMD float absolute compare greater equal / greater than.
TEST(Arm64InsnTest, ThreeSameFacge) {
  __uint128_t op1 = MakeF32x4(-3.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 2.0f, 2.0f, 5.0f);
  constexpr auto kFacge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facge %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFacge(op1, op2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'ffff'ffffULL));
}

TEST(Arm64InsnTest, ThreeSameFacgt) {
  __uint128_t op1 = MakeF32x4(-3.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 2.0f, 2.0f, 5.0f);
  constexpr auto kFacgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facgt %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFacgt(op1, op2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'ffff'ffffULL));
}

// SIMD float max pairwise / min pairwise.
TEST(Arm64InsnTest, ThreeSameFmaxp) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFmaxp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFmaxp(op1, op2), MakeF32x4(5.0f, 3.0f, 4.0f, 6.0f));
}

TEST(Arm64InsnTest, ThreeSameFminp) {
  __uint128_t op1 = MakeF32x4(1.0f, 5.0f, 2.0f, 3.0f);
  __uint128_t op2 = MakeF32x4(4.0f, 2.0f, 6.0f, 1.0f);
  constexpr auto kFminp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminp %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFminp(op1, op2), MakeF32x4(1.0f, 2.0f, 2.0f, 1.0f));
}

// SIMD float divide.
TEST(Arm64InsnTest, ThreeSameFdiv) {
  __uint128_t op1 = MakeF32x4(6.0f, 12.0f, 20.0f, 30.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 3.0f, 4.0f, 5.0f);
  constexpr auto kFdiv = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fdiv %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFdiv(op1, op2), MakeF32x4(3.0f, 4.0f, 5.0f, 6.0f));
}

// SIMD saturating doubling multiply high.
TEST(Arm64InsnTest, ThreeSameSqdmulh) {
  __uint128_t op1 = MakeU32x4(0x4000'0000U, 0x2000'0001U, 0x1000'0000U, 0x3000'0000U);
  __uint128_t op2 = MakeU32x4(0x4000'0000U, 0x4000'0000U, 0x4000'0000U, 0x2000'0000U);
  constexpr auto kSqdmulh = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqdmulh %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqdmulh(op1, op2), MakeU32x4(0x2000'0000U, 0x1000'0000U, 0x0800'0000U, 0x0c00'0000U));
}

// SIMD saturating rounding doubling multiply high.
TEST(Arm64InsnTest, ThreeSameSqrdmulh) {
  __uint128_t op1 = MakeU32x4(0x4000'0000U, 0x2000'0001U, 0x1000'0000U, 0x3000'0000U);
  __uint128_t op2 = MakeU32x4(0x4000'0000U, 0x4000'0000U, 0x4000'0000U, 0x2000'0000U);
  constexpr auto kSqrdmulh = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sqrdmulh %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kSqrdmulh(op1, op2), MakeU32x4(0x2000'0000U, 0x1000'0001U, 0x0800'0000U, 0x0c00'0000U));
}

// SIMD float reciprocal step / reciprocal square root step.
TEST(Arm64InsnTest, ThreeSameFrecps) {
  __uint128_t op1 = MakeF32x4(1.0f, 1.0f, 1.0f, 1.0f);
  __uint128_t op2 = MakeF32x4(0.5f, 0.5f, 0.5f, 0.5f);
  constexpr auto kFrecps = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frecps %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFrecps(op1, op2), MakeF32x4(1.5f, 1.5f, 1.5f, 1.5f));
}

TEST(Arm64InsnTest, ThreeSameFrsqrts) {
  __uint128_t op1 = MakeF32x4(1.0f, 1.0f, 1.0f, 1.0f);
  __uint128_t op2 = MakeF32x4(2.0f, 2.0f, 2.0f, 2.0f);
  constexpr auto kFrsqrts = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frsqrts %0.4s, %1.4s, %2.4s");
  EXPECT_EQ(kFrsqrts(op1, op2), MakeF32x4(0.5f, 0.5f, 0.5f, 0.5f));
}

}  // namespace
