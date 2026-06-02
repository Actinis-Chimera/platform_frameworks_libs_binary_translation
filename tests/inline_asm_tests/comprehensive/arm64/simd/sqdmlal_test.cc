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

// --- SQDMLAL (Signed Saturating Doubling Multiply-Add Long) Tests ---

constexpr auto Sqdmlal_s = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %s0, %h2, %h3");
constexpr auto Sqdmlal_4s = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %0.4s, %2.4h, %3.4h");
constexpr auto Sqdmlal_2d = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %0.2d, %2.2s, %3.2s");

constexpr auto Sqdmlal2_4s = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal2 %0.4s, %2.8h, %3.8h");
constexpr auto Sqdmlal_4s_elem = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %0.4s, %2.4h, %3.h[7]");

TEST(Arm64InsnTest, Sqdmlal_Scalar16to32) {
  // Standard: 10 + 2 * (5 * 6) = 70
  {
    __uint128_t qd = MakeUInt128(10, 0);
    __uint128_t vn = MakeUInt128(5, 0);
    __uint128_t vm = MakeUInt128(6, 0);
    auto [res, fpsr] = Sqdmlal_s(vn, vm, qd);
    EXPECT_EQ(res, MakeUInt128(70, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
  }

  // Positive Saturation: 200000 + 2 * (32767 * 32767) = INT32_MAX (saturated)
  {
    __uint128_t qd = MakeUInt128(200000, 0);
    __uint128_t vn = MakeUInt128(32767, 0);
    __uint128_t vm = MakeUInt128(32767, 0);
    auto [res, fpsr] = Sqdmlal_s(vn, vm, qd);
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }

  // Negative Saturation: -200000 + 2 * (-32768 * 32767) = INT32_MIN (saturated)
  {
    uint32_t qd_val = static_cast<uint32_t>(-200000);
    __uint128_t qd = MakeUInt128(qd_val, 0);
    uint32_t vn_val = static_cast<uint32_t>(static_cast<int16_t>(-32768));
    __uint128_t vn = MakeUInt128(vn_val, 0);
    __uint128_t vm = MakeUInt128(32767, 0);
    auto [res, fpsr] = Sqdmlal_s(vn, vm, qd);
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }

  // Doubling Saturation: 2 * (-32768 * -32768) -> saturates to INT32_MAX, then
  // add -10 -> INT32_MAX - 10
  {
    uint32_t qd_val = static_cast<uint32_t>(-10);
    __uint128_t qd = MakeUInt128(qd_val, 0);
    uint32_t vn_val = static_cast<uint32_t>(static_cast<int16_t>(-32768));
    __uint128_t vn = MakeUInt128(vn_val, 0);
    __uint128_t vm = MakeUInt128(vn_val, 0);
    auto [res, fpsr] = Sqdmlal_s(vn, vm, qd);
    uint32_t expected = static_cast<uint32_t>(std::numeric_limits<int32_t>::max() - 10);
    EXPECT_EQ(res, MakeUInt128(expected, 0));
    EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
  }
}

TEST(Arm64InsnTest, Sqdmlal_Vector4S) {
  // Lane 0: 10 + 2 * (5 * 6) = 70 (no sat)
  // Lane 1: 200000 + 2 * (32767 * 32767) = INT32_MAX (sat)
  // Lane 2: -10 + 2 * (0 * 0) = -10 (no sat)
  // Lane 3: -200000 + 2 * (-32768 * 32767) = INT32_MIN (sat)
  uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
  uint32_t i_min = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());

  __uint128_t qd = MakeU32x4(10, 200000, -10, -200000);
  // Construct Vn and Vm (4H, so 4 elements of 16-bit: [5, 32767, 0, -32768])
  uint16_t vn_lanes[8] = {5, 32767, 0, static_cast<uint16_t>(-32768), 0, 0, 0, 0};
  uint16_t vm_lanes[8] = {6, 32767, 0, 32767, 0, 0, 0, 0};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_lanes, 16);
  std::memcpy(&vm, vm_lanes, 16);

  __uint128_t expected = MakeU32x4(70, i_max, -10, i_min);

  auto [res, fpsr] = Sqdmlal_4s(vn, vm, qd);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Sqdmlal_Vector2D) {
  // 32-bit to 64-bit
  // Lane 0: 10 + 2 * (5 * 6) = 70
  // Lane 1: INT64_MAX - 5 + 2 * (2147483647 * 2147483647) -> wait!
  // 2147483647 is INT32_MAX.
  // 2 * (INT32_MAX * INT32_MAX) = 2 * 4611686014132420609 = 9223372028264841218.
  // INT64_MAX = 9223372036854775807.
  // So it doesn't overflow by itself, but if we add dest = 100000000:
  // 9000000000 + 9223372028264841218 = 9232372028264841218 > INT64_MAX.
  // So it will saturate to INT64_MAX!
  uint64_t i_max = static_cast<uint64_t>(std::numeric_limits<int64_t>::max());

  __uint128_t qd = MakeUInt128(10, 9000000000ULL);
  __uint128_t vn = MakeU32x4(5, 2147483647U, 0, 0);
  __uint128_t vm = MakeU32x4(6, 2147483647U, 0, 0);

  __uint128_t expected = MakeUInt128(70, i_max);

  auto [res, fpsr] = Sqdmlal_2d(vn, vm, qd);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, kFpsrQcBit);
}

TEST(Arm64InsnTest, Sqdmlal2_Vector4S) {
  // Upper half of 8H: lanes 4-7
  // Vn upper: [5, 6, 7, 8]
  // Vm upper: [50, 60, 70, 80]
  // Qd: [0, 0, 0, 0]
  // Expected: [500, 720, 980, 1280]
  uint16_t vn_lanes[8] = {1, 2, 3, 4, 5, 6, 7, 8};
  uint16_t vm_lanes[8] = {10, 20, 30, 40, 50, 60, 70, 80};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_lanes, 16);
  std::memcpy(&vm, vm_lanes, 16);

  __uint128_t qd = MakeU32x4(0, 0, 0, 0);
  __uint128_t expected = MakeU32x4(500, 720, 980, 1280);

  auto [res, fpsr] = Sqdmlal2_4s(vn, vm, qd);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
}

TEST(Arm64InsnTest, Sqdmlal_Vector4SElem) {
  // Vn: [1, 2, 3, 4] (16-bit)
  // Vm element 7 is 10 (16-bit)
  // Qd: [0, 0, 0, 0]
  // Expected: [20, 40, 60, 80]
  uint16_t vn_lanes[8] = {1, 2, 3, 4, 0, 0, 0, 0};
  __uint128_t vn;
  std::memcpy(&vn, vn_lanes, 16);

  // Vm: element 7 is 10.
  __uint128_t vm = MakeUInt128(0ULL, 10ULL << 48);

  __uint128_t qd = MakeU32x4(0, 0, 0, 0);
  __uint128_t expected = MakeU32x4(20, 40, 60, 80);

  auto [res, fpsr] = Sqdmlal_4s_elem(vn, vm, qd);
  EXPECT_EQ(res, expected);
  EXPECT_EQ(fpsr & kFpsrQcBit, 0U);
}

}  // namespace
