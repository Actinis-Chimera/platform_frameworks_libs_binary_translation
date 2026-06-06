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
#include <limits>

#include "utility.h"

namespace {

// FCVTNS (Floating-point Convert to Signed integer, rounding to Nearest with ties to Even) Tests

constexpr auto Fcvtns_2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcvtns %0.2s, %1.2s");
constexpr auto Fcvtns_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcvtns %0.4s, %1.4s");
constexpr auto Fcvtns_2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcvtns %0.2d, %1.2d");

TEST(Arm64InsnTest, Fcvtns_Vector2S_Ties) {
  // Ties to even rounding
  __uint128_t arg = MakeF32x4(0.5f, 1.5f, 0.0f, 0.0f);
  __uint128_t expected = MakeU32x4(0, 2, 0, 0);
  EXPECT_EQ(Fcvtns_2s(arg), expected);

  arg = MakeF32x4(-0.5f, -1.5f, 0.0f, 0.0f);
  expected = MakeU32x4(0, static_cast<uint32_t>(-2), 0, 0);
  EXPECT_EQ(Fcvtns_2s(arg), expected);
}

TEST(Arm64InsnTest, Fcvtns_Vector2S_Standard) {
  __uint128_t arg = MakeF32x4(0.4f, 0.6f, 0.0f, 0.0f);
  __uint128_t expected = MakeU32x4(0, 1, 0, 0);
  EXPECT_EQ(Fcvtns_2s(arg), expected);

  arg = MakeF32x4(-0.4f, -0.6f, 0.0f, 0.0f);
  expected = MakeU32x4(0, static_cast<uint32_t>(-1), 0, 0);
  EXPECT_EQ(Fcvtns_2s(arg), expected);
}

TEST(Arm64InsnTest, Fcvtns_Vector4S_Special) {
  float inf = std::numeric_limits<float>::infinity();
  float nan = std::numeric_limits<float>::quiet_NaN();
  // 2e10f is out of range for 32-bit signed int
  __uint128_t arg = MakeF32x4(inf, -inf, nan, 2e10f);

  uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
  uint32_t i_min = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());
  __uint128_t expected = MakeU32x4(i_max, i_min, 0, i_max);
  EXPECT_EQ(Fcvtns_4s(arg), expected);
}

TEST(Arm64InsnTest, Fcvtns_Vector2D_Ties) {
  __uint128_t arg = MakeF64x2(0.5, 1.5);
  __uint128_t expected = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0002ULL);
  EXPECT_EQ(Fcvtns_2d(arg), expected);

  arg = MakeF64x2(-0.5, -1.5);
  expected = MakeUInt128(0x0000'0000'0000'0000ULL, 0xffff'ffff'ffff'fffeULL);
  EXPECT_EQ(Fcvtns_2d(arg), expected);
}

TEST(Arm64InsnTest, Fcvtns_Vector2D_Special) {
  double inf = std::numeric_limits<double>::infinity();
  double nan = std::numeric_limits<double>::quiet_NaN();
  // 2e19 is out of range for 64-bit signed int
  __uint128_t arg = MakeF64x2(nan, 2e19);

  uint64_t i_max = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
  __uint128_t expected = MakeUInt128(0ULL, i_max);
  EXPECT_EQ(Fcvtns_2d(arg), expected);

  arg = MakeF64x2(inf, -inf);
  uint64_t i_min = static_cast<uint64_t>(std::numeric_limits<int64_t>::min());
  expected = MakeUInt128(i_max, i_min);
  EXPECT_EQ(Fcvtns_2d(arg), expected);
}

}  // namespace
