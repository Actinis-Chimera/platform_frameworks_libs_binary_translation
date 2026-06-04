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

// --- TBL (Table Lookup) Tests ---

constexpr auto Tbl_1reg_8b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("tbl %0.8b, {%1.16b}, %2.8b");
constexpr auto Tbl_1reg_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("tbl %0.16b, {%1.16b}, %2.16b");

// 2 Table Registers: move arg1->v0, arg2->v1, use {v0, v1}
constexpr auto Tbl_2reg_16b = ASM_INSN_WRAP_FUNC_W_RES_WWW_CLOBBER(
    "mov v0.16b, %1.16b\n\t"
    "mov v1.16b, %2.16b\n\t"
    "tbl %0.16b, {v0.16b, v1.16b}, %3.16b",
    ("v0", "v1"));

// 3 Table Registers: move arg1->v0, arg2->v1, arg3->v2, use {v0, v1, v2}
constexpr auto Tbl_3reg_16b = ASM_INSN_WRAP_FUNC_W_RES_WWWW_CLOBBER(
    "mov v0.16b, %1.16b\n\t"
    "mov v1.16b, %2.16b\n\t"
    "mov v2.16b, %3.16b\n\t"
    "tbl %0.16b, {v0.16b-v2.16b}, %4.16b",
    ("v0", "v1", "v2"));

// 4 Table Registers: move arg1->v0, arg2->v1, arg3->v2, arg4->v3, use {v0, v1, v2, v3}
constexpr auto Tbl_4reg_16b = ASM_INSN_WRAP_FUNC_W_RES_WWWWW_CLOBBER(
    "mov v0.16b, %1.16b\n\t"
    "mov v1.16b, %2.16b\n\t"
    "mov v2.16b, %3.16b\n\t"
    "mov v3.16b, %4.16b\n\t"
    "tbl %0.16b, {v0.16b-v3.16b}, %5.16b",
    ("v0", "v1", "v2", "v3"));

TEST(Arm64InsnTest, Tbl_1TableRegister) {
  // Table: 0x00 to 0x0f
  __uint128_t table = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);

  // Indices: [0, 5, 15, 16, 255, 7, 8, 12, 0, 0, 0, 0, 0, 0, 0, 0]
  // 16 and 255 are out of range, should return 0.
  __uint128_t idx = Simd128{.u8_x16 = {0, 5, 15, 16, 255, 7, 8, 12, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;

  // 8B dest (only lower 8 bytes of result are valid, upper 8 bytes zeroed)
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x00, 0x05, 0x0f, 0x00, 0x00, 0x07, 0x08, 0x0c, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Tbl_1reg_8b(table, idx), expected);
  }

  // 16B dest (all 16 bytes of result are valid, wait, the index vector has trailing zeros so they
  // will lookup index 0 which is 0x00)
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x00,
                                              0x05,
                                              0x0f,
                                              0x00,
                                              0x00,
                                              0x07,
                                              0x08,
                                              0x0c,
                                              0x00,
                                              0x00,
                                              0x00,
                                              0x00,
                                              0x00,
                                              0x00,
                                              0x00,
                                              0x00}}
                               .u128;
    EXPECT_EQ(Tbl_1reg_16b(table, idx), expected);
  }
}

TEST(Arm64InsnTest, Tbl_2TableRegisters) {
  // Table 0: 0x00 to 0x0f
  __uint128_t t0 = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);
  // Table 1: 0x10 to 0x1f
  __uint128_t t1 = MakeUInt128(0x1716'1514'1312'1110ULL, 0x1f1e'1d1c'1b1a'1918ULL);

  // Indices: [0, 15, 16, 31, 32, 255, 5, 20, 0, 0, 0, 0, 0, 0, 0, 0] (32 and 255 are out of range)
  __uint128_t idx = Simd128{.u8_x16 = {0, 15, 16, 31, 32, 255, 5, 20, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;

  __uint128_t expected = Simd128{.u8_x16 = {0x00,
                                            0x0f,
                                            0x10,
                                            0x1f,
                                            0x00,
                                            0x00,
                                            0x05,
                                            0x14,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00}}
                             .u128;

  EXPECT_EQ(Tbl_2reg_16b(t0, t1, idx), expected);
}

TEST(Arm64InsnTest, Tbl_3TableRegisters) {
  __uint128_t t0 = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);
  __uint128_t t1 = MakeUInt128(0x1716'1514'1312'1110ULL, 0x1f1e'1d1c'1b1a'1918ULL);
  __uint128_t t2 = MakeUInt128(0x2726'2524'2322'2120ULL, 0x2f2e'2d2c'2b2a'2928ULL);

  // Indices: [0, 31, 32, 47, 48, 255, 5, 40, 0, 0, 0, 0, 0, 0, 0, 0] (48 and 255 are out of range)
  __uint128_t idx = Simd128{.u8_x16 = {0, 31, 32, 47, 48, 255, 5, 40, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;

  __uint128_t expected = Simd128{.u8_x16 = {0x00,
                                            0x1f,
                                            0x20,
                                            0x2f,
                                            0x00,
                                            0x00,
                                            0x05,
                                            0x28,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00}}
                             .u128;

  EXPECT_EQ(Tbl_3reg_16b(t0, t1, t2, idx), expected);
}

TEST(Arm64InsnTest, Tbl_4TableRegisters) {
  __uint128_t t0 = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);
  __uint128_t t1 = MakeUInt128(0x1716'1514'1312'1110ULL, 0x1f1e'1d1c'1b1a'1918ULL);
  __uint128_t t2 = MakeUInt128(0x2726'2524'2322'2120ULL, 0x2f2e'2d2c'2b2a'2928ULL);
  __uint128_t t3 = MakeUInt128(0x3736'3534'3332'3130ULL, 0x3f3e'3d3c'3b3a'3938ULL);

  // Indices: [0, 47, 48, 63, 64, 255, 5, 60, 0, 0, 0, 0, 0, 0, 0, 0] (64 and 255 are out of range)
  __uint128_t idx = Simd128{.u8_x16 = {0, 47, 48, 63, 64, 255, 5, 60, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;

  __uint128_t expected = Simd128{.u8_x16 = {0x00,
                                            0x2f,
                                            0x30,
                                            0x3f,
                                            0x00,
                                            0x00,
                                            0x05,
                                            0x3c,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00,
                                            0x00}}
                             .u128;

  EXPECT_EQ(Tbl_4reg_16b(t0, t1, t2, t3, idx), expected);
}

}  // namespace
