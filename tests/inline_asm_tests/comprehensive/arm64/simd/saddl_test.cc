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

#include "utility.h"

namespace {

// --- SADDL (Signed Add Long) Tests ---

constexpr auto Saddl_8h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl %0.8h, %1.8b, %2.8b");
constexpr auto Saddl2_8h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl2 %0.8h, %1.16b, %2.16b");

constexpr auto Saddl_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl %0.4s, %1.4h, %2.4h");
constexpr auto Saddl2_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl2 %0.4s, %1.8h, %2.8h");

constexpr auto Saddl_2d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl %0.2d, %1.2s, %2.2s");
constexpr auto Saddl2_2d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl2 %0.2d, %1.4s, %2.4s");

TEST(Arm64InsnTest, Saddl_Vector8H) {
  int8_t vn_bytes[16] = {10, -20, 30, -40, 50, -60, 70, -80, 5, -5, 15, -15, 25, -25, 35, -35};
  int8_t vm_bytes[16] = {5, 5, 5, 5, 5, 5, 5, 5, 10, 10, 10, 10, 10, 10, 10, 10};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_bytes, 16);
  std::memcpy(&vm, vm_bytes, 16);

  // saddl
  {
    int16_t expected_lanes[8] = {15, -15, 35, -35, 55, -55, 75, -75};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Saddl_8h(vn, vm), expected);
  }

  // saddl2
  {
    int16_t expected_lanes[8] = {15, 5, 25, -5, 35, -15, 45, -25};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Saddl2_8h(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Saddl_Vector4S) {
  int16_t vn_lanes[8] = {1000, -2000, 3000, -4000, 5000, -6000, 7000, -8000};
  int16_t vm_lanes[8] = {100, 100, 100, 100, 200, 200, 200, 200};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_lanes, 16);
  std::memcpy(&vm, vm_lanes, 16);

  // saddl
  {
    __uint128_t expected =
        MakeU32x4(1100, static_cast<uint32_t>(-1900), 3100, static_cast<uint32_t>(-3900));
    EXPECT_EQ(Saddl_4s(vn, vm), expected);
  }

  // saddl2
  {
    __uint128_t expected =
        MakeU32x4(5200, static_cast<uint32_t>(-5800), 7200, static_cast<uint32_t>(-7800));
    EXPECT_EQ(Saddl2_4s(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Saddl_Vector2D) {
  __uint128_t vn = MakeU32x4(100000, -200000, 300000, -400000);
  __uint128_t vm = MakeU32x4(10000, 10000, 20000, 20000);

  // saddl
  {
    __uint128_t expected = MakeUInt128(110000ULL, static_cast<uint64_t>(-190000LL));
    EXPECT_EQ(Saddl_2d(vn, vm), expected);
  }

  // saddl2
  {
    __uint128_t expected = MakeUInt128(320000ULL, static_cast<uint64_t>(-380000LL));
    EXPECT_EQ(Saddl2_2d(vn, vm), expected);
  }
}

}  // namespace
