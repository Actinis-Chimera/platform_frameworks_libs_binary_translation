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
#include <tuple>

#include "utility.h"

namespace {

// --- SUQADD (Signed Saturating Accumulate of Unsigned Value) Tests ---

constexpr auto Suqadd_s = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %s0, %s2");
constexpr auto Suqadd_8b = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %0.8b, %2.8b");
constexpr auto Suqadd_4s = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %0.4s, %2.4s");
constexpr auto Suqadd_2d = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %0.2d, %2.2d");

TEST(Arm64InsnTest, Suqadd_Scalar32) {
  // 10 (signed) + 20 (unsigned) = 30
  {
    __uint128_t dest = MakeUInt128(10, 0);
    __uint128_t src = MakeUInt128(20, 0);
    auto [res, fpsr] = Suqadd_s(src, dest);
    EXPECT_EQ(res, MakeUInt128(30, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
  }

  // INT32_MAX - 5 (signed) + 10 (unsigned) = INT32_MAX (saturated)
  {
    uint32_t dest_val = static_cast<uint32_t>(std::numeric_limits<int32_t>::max() - 5);
    __uint128_t dest = MakeUInt128(dest_val, 0);
    __uint128_t src = MakeUInt128(10, 0);
    auto [res, fpsr] = Suqadd_s(src, dest);
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }

  // -10 (signed) + 5 (unsigned) = -5
  {
    uint32_t dest_val = static_cast<uint32_t>(-10);
    __uint128_t dest = MakeUInt128(dest_val, 0);
    __uint128_t src = MakeUInt128(5, 0);
    auto [res, fpsr] = Suqadd_s(src, dest);
    uint32_t expected = static_cast<uint32_t>(-5);
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
  }

  // -10 (signed) + 0xffffffff (unsigned max) = INT32_MAX (saturated)
  {
    uint32_t dest_val = static_cast<uint32_t>(-10);
    __uint128_t dest = MakeUInt128(dest_val, 0);
    __uint128_t src = MakeUInt128(0xffff'ffffU, 0);
    auto [res, fpsr] = Suqadd_s(src, dest);
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }
}

TEST(Arm64InsnTest, Suqadd_Vector8B) {
  // Lane 0: 10 + 20 = 30
  // Lane 1: 120 + 10 = 127 (saturated)
  // Lane 2: -10 + 255 = 127 (saturated)
  // Lane 3: -10 + 5 = -5
  // Other lanes: 0 + 0 = 0
  __uint128_t dest = Simd128{.u8_x16 = {10,
                                        120,
                                        static_cast<uint8_t>(-10),
                                        static_cast<uint8_t>(-10),
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0}}
                         .u128;
  __uint128_t src = Simd128{.u8_x16 = {20, 10, 255, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;
  __uint128_t expected =
      Simd128{
          .u8_x16 = {30, 127, 127, static_cast<uint8_t>(-5), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}
          .u128;

  // We only care about lower 64 bits (8 bytes) for 8B variant.
  // But wait, the memcpy copies 16 bytes. The upper 64 bits of dest/src will be 0.
  // The expected upper 64 bits should also be 0 because 8B variant zeroes the upper 64 bits of
  // destination. Let's verify this.
  auto [res, fpsr] = Suqadd_8b(src, dest);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Suqadd_Vector4S) {
  // Lane 0: 10 + 20 = 30 (no sat)
  // Lane 1: INT32_MAX - 5 + 10 = INT32_MAX (sat)
  // Lane 2: -10 + 5 = -5 (no sat)
  // Lane 3: -10 + 0xffffffff = INT32_MAX (sat)
  uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());

  __uint128_t dest = MakeU32x4(10, i_max - 5, -10, -10);
  __uint128_t src = MakeU32x4(20, 10, 5, 0xffff'ffffU);
  __uint128_t expected = MakeU32x4(30, i_max, -5, i_max);

  auto [res, fpsr] = Suqadd_4s(src, dest);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Suqadd_Vector2D) {
  uint64_t i_max = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
  __uint128_t dest = MakeUInt128(10, i_max - 5);
  __uint128_t src = MakeUInt128(20, 10);
  __uint128_t expected = MakeUInt128(30, i_max);

  auto [res, fpsr] = Suqadd_2d(src, dest);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

}  // namespace
