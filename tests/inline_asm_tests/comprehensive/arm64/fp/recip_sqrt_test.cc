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

TEST(Arm64InsnTest, RecipEstimateF32) {
  constexpr auto AsmFrecpe = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frecpe %s0, %s1");
  ASSERT_EQ(AsmFrecpe(std::bit_cast<uint32_t>(0.25f)), std::bit_cast<uint32_t>(3.9921875f));
  ASSERT_EQ(AsmFrecpe(std::bit_cast<uint32_t>(0.50f)), std::bit_cast<uint32_t>(1.99609375f));
  ASSERT_EQ(AsmFrecpe(std::bit_cast<uint32_t>(2.00f)), std::bit_cast<uint32_t>(0.4990234375f));
  ASSERT_EQ(AsmFrecpe(std::bit_cast<uint32_t>(4.00f)), std::bit_cast<uint32_t>(0.24951171875f));
}

TEST(Arm64InsnTest, RecipEstimateF32x4) {
  constexpr auto AsmFrecpe = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frecpe %0.4s, %1.4s");
  __uint128_t res = AsmFrecpe(MakeF32x4(0.25f, 0.50f, 2.00f, 4.00f));
  ASSERT_EQ(res, MakeF32x4(3.9921875f, 1.99609375f, 0.4990234375f, 0.24951171875f));
}

TEST(Arm64InsnTest, RecipSqrtEstimateF32) {
  constexpr auto AsmFrsqrte = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frsqrte %s0, %s1");
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint32_t>(2.0f)), std::bit_cast<uint32_t>(0.705078125f));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint32_t>(3.0f)), std::bit_cast<uint32_t>(0.576171875f));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint32_t>(4.0f)), std::bit_cast<uint32_t>(0.4990234375f));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint32_t>(5.0f)), std::bit_cast<uint32_t>(0.4462890625f));
}

TEST(Arm64InsnTest, RecipSqrtEstimateF32x2) {
  constexpr auto AsmFrsqrte = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frsqrte %0.2s, %1.2s");
  __uint128_t arg = MakeF32x4(2.0f, 3.0f, 0, 0);
  __uint128_t res = AsmFrsqrte(arg);
  ASSERT_EQ(res, MakeF32x4(0.705078125f, 0.576171875f, 0, 0));
}

TEST(Arm64InsnTest, RecipSqrtEstimateF32x4) {
  constexpr auto AsmFrsqrte = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frsqrte %0.4s, %1.4s");
  __uint128_t arg = MakeF32x4(2.0f, 3.0f, 4.0f, 5.0f);
  __uint128_t res = AsmFrsqrte(arg);
  ASSERT_EQ(res, MakeF32x4(0.705078125f, 0.576171875f, 0.4990234375f, 0.4462890625f));
}

TEST(Arm64InsnTest, RecipSqrtEstimateF64) {
  constexpr auto AsmFrsqrte = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frsqrte %d0, %d1");
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint64_t>(2.0)), std::bit_cast<uint64_t>(0.705078125));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint64_t>(3.0)), std::bit_cast<uint64_t>(0.576171875));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint64_t>(4.0)), std::bit_cast<uint64_t>(0.4990234375));
  ASSERT_EQ(AsmFrsqrte(std::bit_cast<uint64_t>(5.0)), std::bit_cast<uint64_t>(0.4462890625));
}

TEST(Arm64InsnTest, RecipSqrtEstimateF64x2) {
  constexpr auto AsmFrsqrte = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frsqrte %0.2d, %1.2d");
  __uint128_t arg = MakeF64x2(2.0, 3.0);
  __uint128_t res = AsmFrsqrte(arg);
  ASSERT_EQ(
      res, MakeUInt128(std::bit_cast<uint64_t>(0.705078125), std::bit_cast<uint64_t>(0.576171875)));
}

TEST(Arm64InsnTest, RecipSqrtStepF32) {
  constexpr auto AsmFrsqrts = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frsqrts %s0, %s1, %s2");
  __uint128_t res1 = AsmFrsqrts(std::bit_cast<uint32_t>(1.50f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res1, std::bit_cast<uint32_t>(1.125f));
  __uint128_t res2 = AsmFrsqrts(std::bit_cast<uint32_t>(2.00f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res2, std::bit_cast<uint32_t>(1.000f));
  __uint128_t res3 = AsmFrsqrts(std::bit_cast<uint32_t>(3.00f), std::bit_cast<uint32_t>(0.25f));
  ASSERT_EQ(res3, std::bit_cast<uint32_t>(1.125f));
  __uint128_t res4 = AsmFrsqrts(std::bit_cast<uint32_t>(3.00f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res4, std::bit_cast<uint32_t>(0.750f));
}

TEST(Arm64InsnTest, RecipSqrtStepF32x4) {
  constexpr auto AsmFrsqrts = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frsqrts %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.50f, 2.00f, 3.00f, 3.00f);
  __uint128_t arg2 = MakeF32x4(0.50f, 0.50f, 0.25f, 0.50f);
  __uint128_t res = AsmFrsqrts(arg1, arg2);
  ASSERT_EQ(res, MakeF32x4(1.125f, 1.000f, 1.125f, 0.750f));
}

TEST(Arm64InsnTest, RecipSqrtStepF64) {
  constexpr auto AsmFrsqrts = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frsqrts %d0, %d1, %d2");
  __uint128_t res1 = AsmFrsqrts(std::bit_cast<uint64_t>(1.50), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res1, std::bit_cast<uint64_t>(1.125));
  __uint128_t res2 = AsmFrsqrts(std::bit_cast<uint64_t>(2.00), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res2, std::bit_cast<uint64_t>(1.000));
  __uint128_t res3 = AsmFrsqrts(std::bit_cast<uint64_t>(3.00), std::bit_cast<uint64_t>(0.25));
  ASSERT_EQ(res3, std::bit_cast<uint64_t>(1.125));
  __uint128_t res4 = AsmFrsqrts(std::bit_cast<uint64_t>(3.00), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res4, std::bit_cast<uint64_t>(0.750));
}

TEST(Arm64InsnTest, RecipSqrtStepF64x2) {
  constexpr auto AsmFrsqrts = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frsqrts %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(1.50, 2.00);
  __uint128_t arg2 = MakeF64x2(0.50, 0.50);
  ASSERT_EQ(AsmFrsqrts(arg1, arg2), MakeF64x2(1.125, 1.000));
  __uint128_t arg3 = MakeF64x2(3.00, 3.00);
  __uint128_t arg4 = MakeF64x2(0.25, 0.50);
  ASSERT_EQ(AsmFrsqrts(arg3, arg4), MakeF64x2(1.125, 0.750));
}

TEST(Arm64InsnTest, RecipStepF32) {
  constexpr auto AsmFrecps = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frecps %s0, %s1, %s2");
  __uint128_t res1 = AsmFrecps(std::bit_cast<uint32_t>(1.50f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res1, std::bit_cast<uint32_t>(1.25f));
  __uint128_t res2 = AsmFrecps(std::bit_cast<uint32_t>(2.00f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res2, std::bit_cast<uint32_t>(1.00f));
  __uint128_t res3 = AsmFrecps(std::bit_cast<uint32_t>(3.00f), std::bit_cast<uint32_t>(0.25f));
  ASSERT_EQ(res3, std::bit_cast<uint32_t>(1.25f));
  __uint128_t res4 = AsmFrecps(std::bit_cast<uint32_t>(3.00f), std::bit_cast<uint32_t>(0.50f));
  ASSERT_EQ(res4, std::bit_cast<uint32_t>(0.50f));
}

TEST(Arm64InsnTest, RecipStepF32x4) {
  constexpr auto AsmFrecps = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frecps %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.50f, 2.00f, 3.00f, 3.00f);
  __uint128_t arg2 = MakeF32x4(0.50f, 0.50f, 0.25f, 0.50f);
  __uint128_t res = AsmFrecps(arg1, arg2);
  ASSERT_EQ(res, MakeF32x4(1.25f, 1.00f, 1.25f, 0.50f));
}

TEST(Arm64InsnTest, RecipStepF64) {
  constexpr auto AsmFrecps = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frecps %d0, %d1, %d2");
  __uint128_t res1 = AsmFrecps(std::bit_cast<uint64_t>(1.50), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res1, std::bit_cast<uint64_t>(1.25));
  __uint128_t res2 = AsmFrecps(std::bit_cast<uint64_t>(2.00), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res2, std::bit_cast<uint64_t>(1.00));
  __uint128_t res3 = AsmFrecps(std::bit_cast<uint64_t>(3.00), std::bit_cast<uint64_t>(0.25));
  ASSERT_EQ(res3, std::bit_cast<uint64_t>(1.25));
  __uint128_t res4 = AsmFrecps(std::bit_cast<uint64_t>(3.00), std::bit_cast<uint64_t>(0.50));
  ASSERT_EQ(res4, std::bit_cast<uint64_t>(0.50));
}

TEST(Arm64InsnTest, RecipStepF64x2) {
  constexpr auto AsmFrecps = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("frecps %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(1.50, 2.00);
  __uint128_t arg2 = MakeF64x2(0.50, 0.50);
  ASSERT_EQ(AsmFrecps(arg1, arg2), MakeF64x2(1.25, 1.00));
  __uint128_t arg3 = MakeF64x2(3.00, 3.00);
  __uint128_t arg4 = MakeF64x2(0.25, 0.50);
  ASSERT_EQ(AsmFrecps(arg3, arg4), MakeF64x2(1.25, 0.50));
}

TEST(Arm64InsnTest, SqrtF32) {
  uint32_t arg = 0x41f3'cac1U;  // 30.474 in float
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fsqrt %s0, %s1")(arg);
  ASSERT_EQ(res, MakeUInt128(0x40b0'a683ULL, 0U));  // 5.5203261 in float
}

TEST(Arm64InsnTest, SqrtF32x4) {
  constexpr auto AsmSqrt = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fsqrt %0.4s, %1.4s");
  __uint128_t arg = MakeF32x4(0.0f, 1.0f, 4.0f, 9.0f);
  ASSERT_EQ(AsmSqrt(arg), MakeF32x4(0.0f, 1.0f, 2.0f, 3.0f));
}

TEST(Arm64InsnTest, SqrtF64) {
  uint64_t arg = 0x403d'4666'6666'6666ULL;  // 29.275 in double
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fsqrt %d0, %d1")(arg);
  ASSERT_EQ(res, MakeUInt128(0x4015'a47e'3392'efb8ULL, 0U));  // 5.41... in double
}

TEST(Arm64InsnTest, UnsignedReciprocalEstimateInt32x4) {
  __uint128_t arg = MakeUInt128(0x9714'8648'9946'8611ULL, 0x2476'0542'8673'4367ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("urecpe %0.4s, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0xd880'0000'd600'0000ULL, 0xffff'ffff'f400'0000ULL));
}

TEST(Arm64InsnTest, UnsignedReciprocalSquareRootEstimateInt32x4) {
  __uint128_t arg = MakeUInt128(0x9641'1228'2140'7533ULL, 0x0265'5100'4241'0489ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ursqrte %0.4s, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0xa700'0000'ffff'ffffULL, 0xffff'ffff'fb80'0000ULL));
}

}  // namespace
