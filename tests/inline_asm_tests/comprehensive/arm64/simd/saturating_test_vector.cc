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

TEST(Arm64InsnTest, VectorSaturatingRoundingDoublingMultiplyReturningHighHalfI16x1) {
  __uint128_t arg1 = MakeUInt128(0x4000ULL, 0ULL);
  __uint128_t arg2 = MakeUInt128(0x4000ULL, 0ULL);
  auto [res1, fpsr1] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %h0, %h2, %h3")(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2000ULL, 0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000ULL, 0ULL);
  __uint128_t arg4 = MakeUInt128(0x8000ULL, 0ULL);
  auto [res2, fpsr2] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %h0, %h2, %h3")(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fffULL, 0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, VectorSaturatingRoundingDoublingMultiplyReturningHighHalfI32x1) {
  __uint128_t arg1 = MakeUInt128(0x4000'0000ULL, 0ULL);
  __uint128_t arg2 = MakeUInt128(0x4000'0000ULL, 0ULL);
  auto [res1, fpsr1] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %s0, %s2, %s3")(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2000'0000ULL, 0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000ULL, 0ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0000ULL, 0ULL);
  auto [res2, fpsr2] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %s0, %s2, %s3")(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffffULL, 0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, VectorSaturatingRoundingDoublingMultiplyReturningHighHalfI32x2) {
  __uint128_t arg1 = MakeUInt128(0x4000'0000'4000'0000ULL, 0ULL);
  __uint128_t arg2 = MakeUInt128(0x4000'0000'4000'0000ULL, 0ULL);
  auto [res1, fpsr1] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.2s, %2.2s, %3.2s")(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2000'0000'2000'0000ULL, 0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x4000'0000'8000'0000ULL, 0ULL);
  __uint128_t arg4 = MakeUInt128(0x4000'0000'8000'0000ULL, 0ULL);
  auto [res2, fpsr2] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.2s, %2.2s, %3.2s")(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x2000'0000'7fff'ffffULL, 0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, VectorSaturatingRoundingDoublingMultiplyReturningHighHalfI32x4) {
  __uint128_t arg1 = MakeUInt128(0x4000'0000'4000'0000ULL, 0x4000'0000'4000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x4000'0000'4000'0000ULL, 0x4000'0000'4000'0000ULL);
  auto [res1, fpsr1] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.4s, %2.4s, %3.4s")(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2000'0000'2000'0000ULL, 0x2000'0000'2000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x4000'0000'4000'0000ULL, 0x4000'0000'8000'0000ULL);
  __uint128_t arg4 = MakeUInt128(0x4000'0000'4000'0000ULL, 0x4000'0000'8000'0000ULL);
  auto [res2, fpsr2] = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.4s, %2.4s, %3.4s")(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x2000'0000'2000'0000ULL, 0x2000'0000'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

}  // namespace
