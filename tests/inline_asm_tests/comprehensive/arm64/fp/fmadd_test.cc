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

// --- FMADD (Floating-point Multiply-Add) Tests ---

constexpr auto Fmadd_s = ASM_INSN_WRAP_FUNC_W_RES_WWW_ARG("fmadd %s0, %s1, %s2, %s3");
constexpr auto Fmadd_d = ASM_INSN_WRAP_FUNC_W_RES_WWW_ARG("fmadd %d0, %d1, %d2, %d3");

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Fmadd_Scalar32) {
  // Standard: 2.0f * 3.0f + 4.0f = 10.0f
  EXPECT_EQ(
      Fmadd_s(
          MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(3.0f), 0), MakeUInt128(AsU32(4.0f), 0)),
      MakeUInt128(AsU32(10.0f), 0));

  // Sign: 2.0f * -3.0f + 4.0f = -2.0f
  EXPECT_EQ(
      Fmadd_s(
          MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(-3.0f), 0), MakeUInt128(AsU32(4.0f), 0)),
      MakeUInt128(AsU32(-2.0f), 0));

  // Inf/Zero: 0.0f * Inf + 4.0f -> NaN
  float inf = std::numeric_limits<float>::infinity();
  uint32_t res_nan = static_cast<uint32_t>(Fmadd_s(
      MakeUInt128(AsU32(0.0f), 0), MakeUInt128(AsU32(inf), 0), MakeUInt128(AsU32(4.0f), 0)));
  EXPECT_TRUE(std::isnan(std::bit_cast<float>(res_nan)));
}

TEST(Arm64InsnTest, Fmadd_Scalar64) {
  // Standard: 2.0 * 3.0 + 4.0 = 10.0
  EXPECT_EQ(
      Fmadd_d(MakeUInt128(AsU64(2.0), 0), MakeUInt128(AsU64(3.0), 0), MakeUInt128(AsU64(4.0), 0)),
      MakeUInt128(AsU64(10.0), 0));
}

}  // namespace
