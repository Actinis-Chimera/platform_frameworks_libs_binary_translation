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

// --- FRINTN (Floating-point Round to Integral, to Nearest with ties to Even) Tests ---

constexpr auto Frintn_s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %s0, %s1");
constexpr auto Frintn_d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %d0, %d1");

constexpr auto Frintn_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %0.4s, %1.4s");
constexpr auto Frintn_2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %0.2d, %1.2d");

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Frintn_Scalar32) {
  // Ties to even
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(0.5f), 0)), MakeUInt128(AsU32(0.0f), 0));
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(1.5f), 0)), MakeUInt128(AsU32(2.0f), 0));
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(-0.5f), 0)), MakeUInt128(AsU32(-0.0f), 0));
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(-1.5f), 0)), MakeUInt128(AsU32(-2.0f), 0));

  // Standard
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(0.4f), 0)), MakeUInt128(AsU32(0.0f), 0));
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(0.6f), 0)), MakeUInt128(AsU32(1.0f), 0));

  // Special
  float inf = std::numeric_limits<float>::infinity();
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(inf), 0)), MakeUInt128(AsU32(inf), 0));
  EXPECT_EQ(Frintn_s(MakeUInt128(AsU32(-inf), 0)), MakeUInt128(AsU32(-inf), 0));

  float nan = std::numeric_limits<float>::quiet_NaN();
  uint32_t res_nan = static_cast<uint32_t>(Frintn_s(MakeUInt128(AsU32(nan), 0)));
  EXPECT_TRUE(std::isnan(std::bit_cast<float>(res_nan)));
}

TEST(Arm64InsnTest, Frintn_Scalar64) {
  // Ties to even
  EXPECT_EQ(Frintn_d(MakeUInt128(AsU64(0.5), 0)), MakeUInt128(AsU64(0.0), 0));
  EXPECT_EQ(Frintn_d(MakeUInt128(AsU64(1.5), 0)), MakeUInt128(AsU64(2.0), 0));
  EXPECT_EQ(Frintn_d(MakeUInt128(AsU64(-0.5), 0)), MakeUInt128(AsU64(-0.0), 0));
  EXPECT_EQ(Frintn_d(MakeUInt128(AsU64(-1.5), 0)), MakeUInt128(AsU64(-2.0), 0));
}

TEST(Arm64InsnTest, Frintn_Vector4S) {
  __uint128_t arg = MakeF32x4(0.5f, 1.5f, -0.5f, -1.5f);
  __uint128_t expected = MakeF32x4(0.0f, 2.0f, -0.0f, -2.0f);
  EXPECT_EQ(Frintn_4s(arg), expected);
}

TEST(Arm64InsnTest, Frintn_Vector2D) {
  __uint128_t arg = MakeF64x2(0.5, 1.5);
  __uint128_t expected = MakeF64x2(0.0, 2.0);
  EXPECT_EQ(Frintn_2d(arg), expected);
}

}  // namespace
