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

// --- SMLAL (Signed Multiply-Add Long) Tests ---

constexpr auto Smlal_8h = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal %0.8h, %1.8b, %2.8b");
constexpr auto Smlal2_8h = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal2 %0.8h, %1.16b, %2.16b");

constexpr auto Smlal_4s = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal %0.4s, %1.4h, %2.4h");
constexpr auto Smlal2_4s = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal2 %0.4s, %1.8h, %2.8h");

constexpr auto Smlal_2d = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal %0.2d, %1.2s, %2.2s");
constexpr auto Smlal2_2d_elem3 = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal2 %0.2d, %1.4s, %2.s[3]");

TEST(Arm64InsnTest, Smlal_Vector8H) {
  int8_t vn_bytes[16] = {1, -2, 3, -4, 5, -6, 7, -8, 10, -10, 20, -20, 30, -30, 40, -40};
  int8_t vm_bytes[16] = {10, 20, 30, 40, 50, 60, 70, 80, 2, 2, 2, 2, 2, 2, 2, 2};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_bytes, 16);
  std::memcpy(&vm, vm_bytes, 16);

  int16_t qd_lanes[8] = {100, 100, 100, 100, 100, 100, 100, 100};
  __uint128_t qd;
  std::memcpy(&qd, qd_lanes, 16);

  // smlal
  {
    int16_t expected_lanes[8] = {110, 60, 190, -60, 350, -260, 590, -540};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Smlal_8h(vn, vm, qd), expected);
  }

  // smlal2
  {
    int16_t expected_lanes[8] = {120, 80, 140, 60, 160, 40, 180, 20};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Smlal2_8h(vn, vm, qd), expected);
  }
}

TEST(Arm64InsnTest, Smlal_Vector4S) {
  int16_t vn_lanes[8] = {100, -200, 300, -400, 500, -600, 700, -800};
  int16_t vm_lanes[8] = {10, 20, 30, 40, 5, 5, 5, 5};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_lanes, 16);
  std::memcpy(&vm, vm_lanes, 16);

  __uint128_t qd = MakeU32x4(1000, 1000, 1000, 1000);

  // smlal
  {
    __uint128_t expected =
        MakeU32x4(2000, static_cast<uint32_t>(-3000), 10000, static_cast<uint32_t>(-15000));
    EXPECT_EQ(Smlal_4s(vn, vm, qd), expected);
  }

  // smlal2
  {
    __uint128_t expected =
        MakeU32x4(3500, static_cast<uint32_t>(-2000), 4500, static_cast<uint32_t>(-3000));
    EXPECT_EQ(Smlal2_4s(vn, vm, qd), expected);
  }
}

TEST(Arm64InsnTest, Smlal_Vector2D) {
  __uint128_t vn = MakeU32x4(10000, -20000, 0, 0);
  __uint128_t vm = MakeU32x4(10, 20, 0, 0);
  __uint128_t qd = MakeUInt128(100000ULL, 100000ULL);

  // smlal
  {
    __uint128_t expected = MakeUInt128(200000ULL, static_cast<uint64_t>(-300000LL));
    EXPECT_EQ(Smlal_2d(vn, vm, qd), expected);
  }
}

TEST(Arm64InsnTest, Smlal2_Vector2D_Elem) {
  __uint128_t vn = MakeU32x4(0, 0, 30000, -40000);
  __uint128_t vm = MakeU32x4(0, 0, 0, 40);
  __uint128_t qd = MakeUInt128(100000ULL, 100000ULL);

  __uint128_t expected = MakeUInt128(1300000ULL, static_cast<uint64_t>(-1500000LL));
  EXPECT_EQ(Smlal2_2d_elem3(vn, vm, qd), expected);
}

}  // namespace
