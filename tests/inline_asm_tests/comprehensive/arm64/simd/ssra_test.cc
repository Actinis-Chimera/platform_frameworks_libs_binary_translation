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

#include "utility.h"

namespace {

// --- SSRA (Signed Shift Right and Accumulate) Tests ---

constexpr auto Ssra_8b = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.8b, %1.8b, #1");
constexpr auto Ssra_16b_max = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.16b, %1.16b, #8");

constexpr auto Ssra_4h = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.4h, %1.4h, #4");
constexpr auto Ssra_8h_max = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.8h, %1.8h, #16");

constexpr auto Ssra_2s = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.2s, %1.2s, #16");
constexpr auto Ssra_4s_max = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.4s, %1.4s, #32");

constexpr auto Ssra_2d = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.2d, %1.2d, #32");
constexpr auto Ssra_scalar_max = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %d0, %d1, #64");

TEST(Arm64InsnTest, Ssra_Vector8B_16B) {
  // 8B Shift 1
  {
    int8_t vn_bytes[16] = {10, -10, 127, -128, 0, 1, -1, 100, 0, 0, 0, 0, 0, 0, 0, 0};
    int8_t qd_bytes[16] = {100, 100, 100, 100, 100, 100, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0};
    int8_t expected_bytes[16] = {105, 95, -93, 36, 100, 100, 99, -106, 0, 0, 0, 0, 0, 0, 0, 0};

    __uint128_t vn, qd, expected;
    std::memcpy(&vn, vn_bytes, 16);
    std::memcpy(&qd, qd_bytes, 16);
    std::memcpy(&expected, expected_bytes, 16);

    EXPECT_EQ(Ssra_8b(vn, qd), expected);
  }

  // 16B Shift 8 (max)
  {
    int8_t vn_bytes[16] = {10, -10, 127, -128, 0, 1, -1, 100, 16, -16, 32, -32, 64, -64, 127, -128};
    int8_t qd_bytes[16] = {
        100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 100};
    int8_t expected_bytes[16] = {
        100, 99, 100, 99, 100, 100, 99, 100, 100, 99, 100, 99, 100, 99, 100, 99};

    __uint128_t vn, qd, expected;
    std::memcpy(&vn, vn_bytes, 16);
    std::memcpy(&qd, qd_bytes, 16);
    std::memcpy(&expected, expected_bytes, 16);

    EXPECT_EQ(Ssra_16b_max(vn, qd), expected);
  }
}

TEST(Arm64InsnTest, Ssra_Vector4H_8H) {
  // 4H Shift 4
  {
    int16_t vn_lanes[8] = {160, -160, 320, -320, 0, 0, 0, 0};
    int16_t qd_lanes[8] = {1000, 1000, 1000, 1000, 0, 0, 0, 0};
    int16_t expected_lanes[8] = {1010, 990, 1020, 980, 0, 0, 0, 0};

    __uint128_t vn, qd, expected;
    std::memcpy(&vn, vn_lanes, 16);
    std::memcpy(&qd, qd_lanes, 16);
    std::memcpy(&expected, expected_lanes, 16);

    EXPECT_EQ(Ssra_4h(vn, qd), expected);
  }

  // 8H Shift 16 (max)
  {
    int16_t vn_lanes[8] = {1000, -1000, 32767, -32768, 0, 1, -1, 10000};
    int16_t qd_lanes[8] = {1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000};
    int16_t expected_lanes[8] = {1000, 999, 1000, 999, 1000, 1000, 999, 1000};

    __uint128_t vn, qd, expected;
    std::memcpy(&vn, vn_lanes, 16);
    std::memcpy(&qd, qd_lanes, 16);
    std::memcpy(&expected, expected_lanes, 16);

    EXPECT_EQ(Ssra_8h_max(vn, qd), expected);
  }
}

TEST(Arm64InsnTest, Ssra_Vector2S_4S) {
  // 2S Shift 16
  {
    __uint128_t vn = MakeU32x4(0x0010'0000U, 0xfff0'0000U, 0, 0);
    __uint128_t qd = MakeU32x4(100000, 100000, 0, 0);
    __uint128_t expected = MakeU32x4(100016, 99984, 0, 0);
    EXPECT_EQ(Ssra_2s(vn, qd), expected);
  }

  // 4S Shift 32 (max)
  {
    uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    uint32_t i_min = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());
    __uint128_t vn = MakeU32x4(100000, -100000, i_max, i_min);
    __uint128_t qd = MakeU32x4(100000, 100000, 100000, 100000);
    __uint128_t expected = MakeU32x4(100000, 99999, 100000, 99999);
    EXPECT_EQ(Ssra_4s_max(vn, qd), expected);
  }
}

TEST(Arm64InsnTest, Ssra_Vector2D) {
  __uint128_t vn = MakeUInt128(0x0000'0001'0000'0000ULL, 0xffff'ffff'f000'0000ULL);
  __uint128_t qd = MakeUInt128(10000000000ULL, 10000000000ULL);
  __uint128_t expected = MakeUInt128(10000000001ULL, 9999999999ULL);
  EXPECT_EQ(Ssra_2d(vn, qd), expected);
}

TEST(Arm64InsnTest, Ssra_Scalar) {
  __uint128_t vn = MakeUInt128(static_cast<uint64_t>(-1000LL), 0);
  __uint128_t qd = MakeUInt128(10000000000ULL, 0);
  __uint128_t expected = MakeUInt128(9999999999ULL, 0);
  EXPECT_EQ(Ssra_scalar_max(vn, qd), expected);
}

}  // namespace
