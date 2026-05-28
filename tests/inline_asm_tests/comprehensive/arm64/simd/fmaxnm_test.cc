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

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>

#include "utility.h"

namespace {

// --- FMAXNM (Floating-point Maximum Number) Tests ---

constexpr auto Fmaxnm_3s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %s0, %s1, %s2");
constexpr auto Fmaxnm_3d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %d0, %d1, %d2");

constexpr auto Fmaxnm_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %0.4s, %1.4s, %2.4s");
constexpr auto Fmaxnm_2d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %0.2d, %1.2d, %2.2d");

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Fmaxnm_Scalar32) {
  // Standard: max(2.0, 3.0) = 3.0
  EXPECT_EQ(Fmaxnm_3s(MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(3.0f), 0)),
            MakeUInt128(AsU32(3.0f), 0));

  // +0.0 vs -0.0 -> +0.0
  EXPECT_EQ(Fmaxnm_3s(MakeUInt128(AsU32(-0.0f), 0), MakeUInt128(AsU32(0.0f), 0)),
            MakeUInt128(AsU32(0.0f), 0));

  // NaN vs Number -> Number
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_EQ(Fmaxnm_3s(MakeUInt128(AsU32(nan), 0), MakeUInt128(AsU32(5.0f), 0)),
            MakeUInt128(AsU32(5.0f), 0));
  EXPECT_EQ(Fmaxnm_3s(MakeUInt128(AsU32(5.0f), 0), MakeUInt128(AsU32(nan), 0)),
            MakeUInt128(AsU32(5.0f), 0));

  // NaN vs NaN -> NaN
  uint32_t res_nan =
      static_cast<uint32_t>(Fmaxnm_3s(MakeUInt128(AsU32(nan), 0), MakeUInt128(AsU32(nan), 0)));
  EXPECT_TRUE(std::isnan(std::bit_cast<float>(res_nan)));
}

TEST(Arm64InsnTest, Fmaxnm_Scalar64) {
  // Standard: max(2.0, 3.0) = 3.0
  EXPECT_EQ(Fmaxnm_3d(MakeUInt128(AsU64(2.0), 0), MakeUInt128(AsU64(3.0), 0)),
            MakeUInt128(AsU64(3.0), 0));

  // +0.0 vs -0.0 -> +0.0
  EXPECT_EQ(Fmaxnm_3d(MakeUInt128(AsU64(-0.0), 0), MakeUInt128(AsU64(0.0), 0)),
            MakeUInt128(AsU64(0.0), 0));

  // NaN vs Number -> Number
  double nan = std::numeric_limits<double>::quiet_NaN();
  EXPECT_EQ(Fmaxnm_3d(MakeUInt128(AsU64(nan), 0), MakeUInt128(AsU64(5.0), 0)),
            MakeUInt128(AsU64(5.0), 0));
}

TEST(Arm64InsnTest, Fmaxnm_Vector4S) {
  float nan = std::numeric_limits<float>::quiet_NaN();
  __uint128_t arg1 = MakeF32x4(2.0f, -0.0f, nan, 5.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 0.0f, 4.0f, nan);
  __uint128_t expected = MakeF32x4(3.0f, 0.0f, 4.0f, 5.0f);
  EXPECT_EQ(Fmaxnm_4s(arg1, arg2), expected);
}

TEST(Arm64InsnTest, Fmaxnm_Vector2D) {
  double nan = std::numeric_limits<double>::quiet_NaN();
  __uint128_t arg1 = MakeF64x2(2.0, nan);
  __uint128_t arg2 = MakeF64x2(3.0, 5.0);
  __uint128_t expected = MakeF64x2(3.0, 5.0);
  EXPECT_EQ(Fmaxnm_2d(arg1, arg2), expected);
}

}  // namespace
