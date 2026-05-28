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

// --- SSHR (Signed Shift Right) Tests ---

constexpr auto Sshr_8b_shift1 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.8b, %1.8b, #1");
constexpr auto Sshr_8b_shift8 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.8b, %1.8b, #8");
constexpr auto Sshr_16b_shift4 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.16b, %1.16b, #4");

constexpr auto Sshr_4h_shift1 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.4h, %1.4h, #1");
constexpr auto Sshr_8h_shift16 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.8h, %1.8h, #16");

constexpr auto Sshr_2s_shift16 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.2s, %1.2s, #16");
constexpr auto Sshr_4s_shift32 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.4s, %1.4s, #32");

constexpr auto Sshr_2d_shift32 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.2d, %1.2d, #32");
constexpr auto Sshr_scalar_shift64 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %d0, %d1, #64");

TEST(Arm64InsnTest, Sshr_Vector8B_16B) {
  // 8B Shift 1
  {
    int8_t arg_bytes[16] = {10, -10, 127, -128, 0, 1, -1, 100, 0, 0, 0, 0, 0, 0, 0, 0};
    int8_t expected_bytes[16] = {5, -5, 63, -64, 0, 0, -1, 50, 0, 0, 0, 0, 0, 0, 0, 0};
    __uint128_t arg, expected;
    std::memcpy(&arg, arg_bytes, 16);
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Sshr_8b_shift1(arg), expected);
  }

  // 8B Shift 8 (all sign bits)
  {
    int8_t arg_bytes[16] = {10, -10, 127, -128, 0, 1, -1, 100, 0, 0, 0, 0, 0, 0, 0, 0};
    int8_t expected_bytes[16] = {0, -1, 0, -1, 0, 0, -1, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    __uint128_t arg, expected;
    std::memcpy(&arg, arg_bytes, 16);
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Sshr_8b_shift8(arg), expected);
  }

  // 16B Shift 4
  {
    int8_t arg_bytes[16] = {
        16, -16, 32, -32, 64, -64, 127, -128, 0, 16, -16, 32, -32, 64, -64, 127};
    int8_t expected_bytes[16] = {1, -1, 2, -2, 4, -4, 7, -8, 0, 1, -1, 2, -2, 4, -4, 7};
    __uint128_t arg, expected;
    std::memcpy(&arg, arg_bytes, 16);
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Sshr_16b_shift4(arg), expected);
  }
}

TEST(Arm64InsnTest, Sshr_Vector4H_8H) {
  // 4H Shift 1
  {
    int16_t arg_lanes[8] = {1000, -1000, 32767, -32768, 0, 0, 0, 0};
    int16_t expected_lanes[8] = {500, -500, 16383, -16384, 0, 0, 0, 0};
    __uint128_t arg, expected;
    std::memcpy(&arg, arg_lanes, 16);
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Sshr_4h_shift1(arg), expected);
  }

  // 8H Shift 16 (all sign bits)
  {
    int16_t arg_lanes[8] = {1000, -1000, 32767, -32768, 0, 1, -1, 10000};
    int16_t expected_lanes[8] = {0, -1, 0, -1, 0, 0, -1, 0};
    __uint128_t arg, expected;
    std::memcpy(&arg, arg_lanes, 16);
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Sshr_8h_shift16(arg), expected);
  }
}

TEST(Arm64InsnTest, Sshr_Vector2S_4S) {
  // 2S Shift 16
  {
    __uint128_t arg = MakeU32x4(0x0001'0000U, static_cast<uint32_t>(-0x0001'0000), 0U, 0U);
    __uint128_t expected = MakeU32x4(1U, static_cast<uint32_t>(-1), 0U, 0U);
    EXPECT_EQ(Sshr_2s_shift16(arg), expected);
  }

  // 4S Shift 32 (all sign bits)
  {
    uint32_t i_max = static_cast<uint32_t>(std::numeric_limits<int32_t>::max());
    uint32_t i_min = static_cast<uint32_t>(std::numeric_limits<int32_t>::min());
    __uint128_t arg = MakeU32x4(100000, -100000, i_max, i_min);
    __uint128_t expected = MakeU32x4(0, -1, 0, -1);
    EXPECT_EQ(Sshr_4s_shift32(arg), expected);
  }
}

TEST(Arm64InsnTest, Sshr_Vector2D) {
  // 2D Shift 32
  __uint128_t arg = MakeUInt128(0x0000'0001'0000'0000ULL, -0x0000'0001'0000'0000ULL);
  __uint128_t expected = MakeUInt128(1ULL, -1ULL);
  EXPECT_EQ(Sshr_2d_shift32(arg), expected);
}

TEST(Arm64InsnTest, Sshr_Scalar) {
  // Scalar Shift 64 (all sign bits)
  __uint128_t arg = MakeUInt128(-1000LL, 0);
  __uint128_t expected = MakeUInt128(-1LL, 0);
  EXPECT_EQ(Sshr_scalar_shift64(arg), expected);
}

}  // namespace
