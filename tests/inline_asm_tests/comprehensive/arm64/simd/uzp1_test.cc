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

// --- UZP1 (Unzip 1) Tests ---

constexpr auto Uzp1_8b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.8b, %1.8b, %2.8b");
constexpr auto Uzp1_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.16b, %1.16b, %2.16b");

constexpr auto Uzp1_4h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.4h, %1.4h, %2.4h");
constexpr auto Uzp1_8h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.8h, %1.8h, %2.8h");

constexpr auto Uzp1_2s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.2s, %1.2s, %2.2s");
constexpr auto Uzp1_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.4s, %1.4s, %2.4s");

constexpr auto Uzp1_2d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.2d, %1.2d, %2.2d");

TEST(Arm64InsnTest, Uzp1_Vector8B_16B) {
  __uint128_t vn = Simd128{.u8_x16 = {0x00,
                                      0x01,
                                      0x02,
                                      0x03,
                                      0x04,
                                      0x05,
                                      0x06,
                                      0x07,
                                      0x08,
                                      0x09,
                                      0x0a,
                                      0x0b,
                                      0x0c,
                                      0x0d,
                                      0x0e,
                                      0x0f}}
                       .u128;
  __uint128_t vm = Simd128{.u8_x16 = {0x10,
                                      0x11,
                                      0x12,
                                      0x13,
                                      0x14,
                                      0x15,
                                      0x16,
                                      0x17,
                                      0x18,
                                      0x19,
                                      0x1a,
                                      0x1b,
                                      0x1c,
                                      0x1d,
                                      0x1e,
                                      0x1f}}
                       .u128;

  // 8B
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x00, 0x02, 0x04, 0x06, 0x10, 0x12, 0x14, 0x16, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Uzp1_8b(vn, vm), expected);
  }

  // 16B
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x00,
                                              0x02,
                                              0x04,
                                              0x06,
                                              0x08,
                                              0x0a,
                                              0x0c,
                                              0x0e,
                                              0x10,
                                              0x12,
                                              0x14,
                                              0x16,
                                              0x18,
                                              0x1a,
                                              0x1c,
                                              0x1e}}
                               .u128;
    EXPECT_EQ(Uzp1_16b(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Uzp1_Vector4H_8H) {
  // Vn: [0, 1, 2, 3, 4, 5, 6, 7]
  // Vm: [16, 17, 18, 19, 20, 21, 22, 23]
  __uint128_t vn = Simd128{.s16_x8 = {0, 1, 2, 3, 4, 5, 6, 7}}.u128;
  __uint128_t vm = Simd128{.s16_x8 = {16, 17, 18, 19, 20, 21, 22, 23}}.u128;

  // 4H
  {
    __uint128_t expected = MakeUInt128(0x0012'0010'0002'0000ULL, 0ULL);  // [0, 2, 16, 18]
    EXPECT_EQ(Uzp1_4h(vn, vm), expected);
  }

  // 8H
  {
    __uint128_t expected = MakeUInt128(0x0006'0004'0002'0000ULL,
                                       0x0016'0014'0012'0010ULL);  // [0, 2, 4, 6, 16, 18, 20, 22]
    EXPECT_EQ(Uzp1_8h(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Uzp1_Vector2S_4S) {
  __uint128_t vn = MakeU32x4(0, 1, 2, 3);
  __uint128_t vm = MakeU32x4(16, 17, 18, 19);

  // 2S
  {
    __uint128_t expected = MakeU32x4(0, 16, 0, 0);
    EXPECT_EQ(Uzp1_2s(vn, vm), expected);
  }

  // 4S
  {
    __uint128_t expected = MakeU32x4(0, 2, 16, 18);
    EXPECT_EQ(Uzp1_4s(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Uzp1_Vector2D) {
  __uint128_t vn = MakeUInt128(0, 1);
  __uint128_t vm = MakeUInt128(16, 17);
  __uint128_t expected = MakeUInt128(0, 16);
  EXPECT_EQ(Uzp1_2d(vn, vm), expected);
}

}  // namespace
