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

// --- EXT (Extract vector from pair) Tests ---

constexpr auto Ext_8b_idx0 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #0");
constexpr auto Ext_8b_idx1 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #1");
constexpr auto Ext_8b_idx4 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #4");
constexpr auto Ext_8b_idx7 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #7");

constexpr auto Ext_16b_idx0 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.16b, %1.16b, %2.16b, #0");
constexpr auto Ext_16b_idx1 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.16b, %1.16b, %2.16b, #1");
constexpr auto Ext_16b_idx8 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.16b, %1.16b, %2.16b, #8");
constexpr auto Ext_16b_idx15 = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.16b, %1.16b, %2.16b, #15");

TEST(Arm64InsnTest, Ext_Vector8B) {
  __uint128_t vn =
      Simd128{.u8_x16 = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0, 0, 0, 0, 0, 0, 0, 0}}
          .u128;
  __uint128_t vm =
      Simd128{.u8_x16 = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0, 0, 0, 0, 0, 0, 0, 0}}
          .u128;

  // idx 0
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Ext_8b_idx0(vn, vm), expected);
  }

  // idx 1
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Ext_8b_idx1(vn, vm), expected);
  }

  // idx 4
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Ext_8b_idx4(vn, vm), expected);
  }

  // idx 7
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Ext_8b_idx7(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Ext_Vector16B) {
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

  // idx 0
  {
    EXPECT_EQ(Ext_16b_idx0(vn, vm), vn);
  }

  // idx 1
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x01,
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
                                              0x0f,
                                              0x10}}
                               .u128;
    EXPECT_EQ(Ext_16b_idx1(vn, vm), expected);
  }

  // idx 8
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x08,
                                              0x09,
                                              0x0a,
                                              0x0b,
                                              0x0c,
                                              0x0d,
                                              0x0e,
                                              0x0f,
                                              0x10,
                                              0x11,
                                              0x12,
                                              0x13,
                                              0x14,
                                              0x15,
                                              0x16,
                                              0x17}}
                               .u128;
    EXPECT_EQ(Ext_16b_idx8(vn, vm), expected);
  }

  // idx 15
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x0f,
                                              0x10,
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
                                              0x1e}}
                               .u128;
    EXPECT_EQ(Ext_16b_idx15(vn, vm), expected);
  }
}

}  // namespace
