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
#include <cstring>
#include <limits>
#include <tuple>

#include "utility.h"

namespace {

// --- SQADD (Signed Saturating Add) Tests ---

constexpr auto Sqadd_s = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %s0, %s2, %s3");
constexpr auto Sqadd_d = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %d0, %d2, %d3");
constexpr auto Sqadd_8b = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %0.8b, %2.8b, %3.8b");
constexpr auto Sqadd_4s = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %0.4s, %2.4s, %3.4s");
constexpr auto Sqadd_2d = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %0.2d, %2.2d, %3.2d");

TEST(Arm64InsnTest, Sqadd_Scalar32) {
  // 10 + 20 = 30
  {
    auto [res, fpsr] = Sqadd_s(MakeUInt128(10, 0), MakeUInt128(20, 0));
    EXPECT_EQ(res, MakeUInt128(30, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
  }

  // INT32_MAX - 5 + 10 = INT32_MAX (saturated)
  {
    uint32_t arg1_val = static_cast<uint32_t>(std::numeric_limits<int32_t>::max() - 5);
    auto [res, fpsr] = Sqadd_s(MakeUInt128(arg1_val, 0), MakeUInt128(10, 0));
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }

  // INT32_MIN + 5 - 10 = INT32_MIN (saturated)
  {
    uint32_t arg1_val = static_cast<uint32_t>(std::numeric_limits<int32_t>::min() + 5);
    uint32_t arg2_val = static_cast<uint32_t>(-10);
    auto [res, fpsr] = Sqadd_s(MakeUInt128(arg1_val, 0), MakeUInt128(arg2_val, 0));
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }
}

TEST(Arm64InsnTest, Sqadd_Scalar64) {
  // 10 + 20 = 30
  {
    auto [res, fpsr] = Sqadd_d(MakeUInt128(10, 0), MakeUInt128(20, 0));
    EXPECT_EQ(res, MakeUInt128(30, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
  }

  // INT64_MAX - 5 + 10 = INT64_MAX (saturated)
  {
    uint64_t arg1_val = static_cast<uint64_t>(std::numeric_limits<int64_t>::max() - 5);
    auto [res, fpsr] = Sqadd_d(MakeUInt128(arg1_val, 0), MakeUInt128(10, 0));
    uint64_t expected = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }

  // INT64_MIN + 5 - 10 = INT64_MIN (saturated)
  {
    uint64_t arg1_val = static_cast<uint64_t>(std::numeric_limits<int64_t>::min() + 5);
    uint64_t arg2_val = static_cast<uint64_t>(-10);
    auto [res, fpsr] = Sqadd_d(MakeUInt128(arg1_val, 0), MakeUInt128(arg2_val, 0));
    uint64_t expected = static_cast<uint64_t>(std::numeric_limits<int64_t>::min());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }
}

TEST(Arm64InsnTest, Sqadd_Vector8B) {
  // Lane 0: 10 + 20 = 30 (no sat)
  // Lane 1: 120 + 10 = 127 (pos sat)
  // Lane 2: -120 - 10 = -128 (neg sat)
  // Lane 3: -10 + 5 = -5 (no sat)
  __uint128_t arg1 = Simd128{.u8_x16 = {10,
                                        120,
                                        static_cast<uint8_t>(-120),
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
  __uint128_t arg2 =
      Simd128{.u8_x16 = {20, 10, static_cast<uint8_t>(-10), 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}}
          .u128;
  __uint128_t expected = Simd128{.u8_x16 = {30,
                                            127,
                                            static_cast<uint8_t>(-128),
                                            static_cast<uint8_t>(-5),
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

  auto [res, fpsr] = Sqadd_8b(arg1, arg2);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Sqadd_Vector4S) {
  uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
  uint32_t i_min = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());

  __uint128_t arg1 = MakeU32x4(10, i_max - 5, i_min + 5, -10);
  __uint128_t arg2 = MakeU32x4(20, 10, -10, 5);
  __uint128_t expected = MakeU32x4(30, i_max, i_min, -5);

  auto [res, fpsr] = Sqadd_4s(arg1, arg2);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Sqadd_Vector2D) {
  uint64_t i_max = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
  uint64_t i_min = static_cast<uint64_t>(std::numeric_limits<int64_t>::min());

  __uint128_t arg1 = MakeUInt128(i_max - 5, i_min + 5);
  __uint128_t arg2 = MakeUInt128(10, -10);
  __uint128_t expected = MakeUInt128(i_max, i_min);

  auto [res, fpsr] = Sqadd_2d(arg1, arg2);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

}  // namespace
