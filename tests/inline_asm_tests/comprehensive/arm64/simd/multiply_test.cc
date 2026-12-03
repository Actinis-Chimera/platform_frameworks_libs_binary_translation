/*
 * Copyright (C) 2019 The Android Open Source Project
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

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

#include "utility.h"

namespace {

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

TEST(Arm64InsnTest, MulAddF32IndexedElem) {
  constexpr auto AsmFmla = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmla %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(1.0f, 2.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 1.0f, 2.0f, 4.0f);
  __uint128_t arg3 = MakeF32x4(2.0f, 3.0f, 1.0f, 2.0f);
  // 2 + (1 * 2)
  ASSERT_EQ(AsmFmla(arg1, arg2, arg3), std::bit_cast<uint32_t>(4.0f));
}

TEST(Arm64InsnTest, MulAddF32x4) {
  constexpr auto AsmFmla = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmla %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.0f, 2.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 1.0f, 2.0f, 4.0f);
  __uint128_t arg3 = MakeF32x4(2.0f, 3.0f, 1.0f, 2.0f);
  ASSERT_EQ(AsmFmla(arg1, arg2, arg3), MakeF32x4(5.0f, 5.0f, 9.0f, 14.0f));
}

TEST(Arm64InsnTest, MulAddF32x4IndexedElem) {
  constexpr auto AsmFmla = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("fmla %0.4s, %1.4s, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(1.0f, 2.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 1.0f, 2.0f, 4.0f);
  __uint128_t arg3 = MakeF32x4(2.0f, 3.0f, 1.0f, 2.0f);
  ASSERT_EQ(AsmFmla(arg1, arg2, arg3), MakeF32x4(4.0f, 7.0f, 9.0f, 8.0f));
}

TEST(Arm64InsnTest, MulAddF64IndexedElem) {
  constexpr auto AsmFmla = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("fmla %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(4.0, 5.0);
  __uint128_t arg3 = MakeF64x2(6.0, 7.0);
  // 6 + (2 * 5)
  ASSERT_EQ(AsmFmla(arg1, arg2, arg3), std::bit_cast<uint64_t>(16.0));
}

TEST(Arm64InsnTest, MulAddF64x2) {
  constexpr auto AsmFmla = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmla %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(1.0f, 2.0f);
  __uint128_t arg2 = MakeF64x2(3.0f, 1.0f);
  __uint128_t arg3 = MakeF64x2(2.0f, 3.0f);
  ASSERT_EQ(AsmFmla(arg1, arg2, arg3), MakeF64x2(5.0f, 5.0f));
}

// --- FMULX / FMUL (scalar, element) ---
// Enabled on VIXL with early-clobber to avoid the upstream VIXL simulator in-place register
// aliasing bug.
TEST(Arm64InsnTest, MulExtendedF32IndexedElem) {
  constexpr auto AsmFmulx =
      ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG("fmulx %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmulx(arg1, arg2), std::bit_cast<uint32_t>(34.0f));
}

// Disabled on VIXL: standard output constraint without early-clobber allows destination/source
// register collisions which triggers the upstream VIXL simulator aliasing bug (clearing dst before
// reading src2).
TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MulExtendedF32IndexedElem_NoEarlyClobber)) {
  constexpr auto AsmFmulx = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmulx %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmulx(arg1, arg2), std::bit_cast<uint32_t>(34.0f));
}

TEST(Arm64InsnTest, MulExtendedF32x4) {
  constexpr auto AsmFmulx = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmulx %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmulx(arg1, arg2), MakeF32x4(22.0f, 39.0f, 85.0f, 133.0f));
}

TEST(Arm64InsnTest, MulExtendedF32x4IndexedElem) {
  constexpr auto AsmFmulx = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmulx %0.4s, %1.4s, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmulx(arg1, arg2), MakeF32x4(34.0f, 51.0f, 85.0f, 119.0f));
}

TEST(Arm64InsnTest, MulExtendedF64IndexedElem) {
  constexpr auto AsmFmulx =
      ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG("fmulx %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(5.0, 4.0);
  ASSERT_EQ(AsmFmulx(arg1, arg2), std::bit_cast<uint64_t>(8.0));
}

// Disabled on VIXL: standard output constraint without early-clobber allows destination/source
// register collisions which triggers the upstream VIXL simulator aliasing bug (clearing dst before
// reading src2).
TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MulExtendedF64IndexedElem_NoEarlyClobber)) {
  constexpr auto AsmFmulx = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmulx %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(5.0, 4.0);
  ASSERT_EQ(AsmFmulx(arg1, arg2), std::bit_cast<uint64_t>(8.0));
}

TEST(Arm64InsnTest, MulF32IndexedElem) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG("fmul %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmul(arg1, arg2), std::bit_cast<uint32_t>(34.0f));
}

// Disabled on VIXL: standard output constraint without early-clobber allows destination/source
// register collisions which triggers the upstream VIXL simulator aliasing bug (clearing dst before
// reading src2).
TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MulF32IndexedElem_NoEarlyClobber)) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmul %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(AsmFmul(arg1, arg2), std::bit_cast<uint32_t>(34.0f));
}

TEST(Arm64InsnTest, MulF32x4) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmul %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.0f, -2.0f, 3.0f, -4.0f);
  __uint128_t arg2 = MakeF32x4(-3.0f, -1.0f, 4.0f, 1.0f);
  ASSERT_EQ(AsmFmul(arg1, arg2), MakeF32x4(-3.0f, 2.0f, 12.0f, -4.0f));
}

TEST(Arm64InsnTest, MulF32x4ByScalar) {
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 4.0f, 5.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 7.0f, 8.0f, 9.0f);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmul %0.4s, %1.4s, %2.s[3]")(arg1, arg2);
  ASSERT_EQ(res, MakeF32x4(18.0f, 27.0f, 36.0f, 45.0f));
}

TEST(Arm64InsnTest, MulF64IndexedElem) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG("fmul %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(5.0, 4.0);
  ASSERT_EQ(AsmFmul(arg1, arg2), std::bit_cast<uint64_t>(8.0));
}

// Disabled on VIXL: standard output constraint without early-clobber allows destination/source
// register collisions which triggers the upstream VIXL simulator aliasing bug (clearing dst before
// reading src2).
TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MulF64IndexedElem_NoEarlyClobber)) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmul %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(5.0, 4.0);
  ASSERT_EQ(AsmFmul(arg1, arg2), std::bit_cast<uint64_t>(8.0));
}

TEST(Arm64InsnTest, MulF64x2) {
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmul %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-4.0, 2.0);
  __uint128_t arg2 = MakeF64x2(2.0, 3.0);
  ASSERT_EQ(AsmFmul(arg1, arg2), MakeF64x2(-8.0, 6.0));
}

TEST(Arm64InsnTest, MulF64x2ByScalar) {
  __uint128_t arg1 = MakeF64x2(2.0, 3.0);
  __uint128_t arg2 = MakeF64x2(5.0, 4.0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("fmul %0.2d, %1.2d, %2.d[1]")(arg1, arg2);
  ASSERT_EQ(res, MakeF64x2(8.0, 12.0));
}

TEST(Arm64InsnTest, MulSubF32IndexedElem) {
  constexpr auto AsmFmls = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("fmls %s0, %s1, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(2.0f, 1.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(4.0f, 3.0f, 2.0f, 1.0f);
  __uint128_t arg3 = MakeF32x4(8.0f, 3.0f, 1.0f, 2.0f);
  // 8 - (2 * 2)
  ASSERT_EQ(AsmFmls(arg1, arg2, arg3), std::bit_cast<uint32_t>(4.0f));
}

TEST(Arm64InsnTest, MulSubF32x4) {
  constexpr auto AsmFmls = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmls %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.0f, 2.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 1.0f, 2.0f, 4.0f);
  __uint128_t arg3 = MakeF32x4(2.0f, 3.0f, 1.0f, 2.0f);
  ASSERT_EQ(AsmFmls(arg1, arg2, arg3), MakeF32x4(-1.0f, 1.0f, -7.0f, -10.0f));
}

TEST(Arm64InsnTest, MulSubF32x4IndexedElem) {
  constexpr auto AsmFmls = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("fmls %0.4s, %1.4s, %2.s[2]");
  __uint128_t arg1 = MakeF32x4(1.0f, 2.0f, 4.0f, 3.0f);
  __uint128_t arg2 = MakeF32x4(3.0f, 1.0f, 2.0f, 4.0f);
  __uint128_t arg3 = MakeF32x4(2.0f, 3.0f, 1.0f, 2.0f);
  ASSERT_EQ(AsmFmls(arg1, arg2, arg3), MakeF32x4(0.0f, -1.0f, -7.0f, -4.0f));
}

TEST(Arm64InsnTest, MulSubF64IndexedElem) {
  constexpr auto AsmFmls = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("fmls %d0, %d1, %2.d[1]");
  __uint128_t arg1 = MakeF64x2(2.0, 5.0);
  __uint128_t arg2 = MakeF64x2(4.0, 1.0);
  __uint128_t arg3 = MakeF64x2(6.0, 7.0f);
  // 6 - (2 * 1)
  ASSERT_EQ(AsmFmls(arg1, arg2, arg3), std::bit_cast<uint64_t>(4.0));
}

TEST(Arm64InsnTest, MulSubF64x2) {
  constexpr auto AsmFmls = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("fmls %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(1.0f, 2.0f);
  __uint128_t arg2 = MakeF64x2(3.0f, 1.0f);
  __uint128_t arg3 = MakeF64x2(2.0f, 3.0f);
  ASSERT_EQ(AsmFmls(arg1, arg2, arg3), MakeF64x2(-1.0f, 1.0f));
}

TEST(Arm64InsnTest, MultiplyAndAccumulateI16x4IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x4143'3345'4776'2416ULL, 0x8625'1898'3569'4855ULL);
  __uint128_t arg2 = MakeUInt128(0x5346'4620'8046'6842ULL, 0x5906'9491'2933'1367ULL);
  __uint128_t arg3 = MakeUInt128(0x0355'8764'0247'4964ULL, 0x7326'3914'1992'7260ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("mla %0.4h, %1.4h, %2.h[0]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x0e9b'c72e'5eb3'8710ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MultiplyAndAccumulateI32x2IndexedElemPosition2) {
  __uint128_t arg1 = MakeUInt128(0x1431'4298'0919'0659ULL, 0x2509'3722'1696'4615ULL);
  __uint128_t arg2 = MakeUInt128(0x2686'8386'8942'7741ULL, 0x5599'1855'9252'4595ULL);
  __uint128_t arg3 = MakeUInt128(0x6099'1246'0805'1243ULL, 0x8843'9045'1244'1365ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("mla %0.2s, %1.2s, %2.s[2]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x6ce7'ccbe'dccd'c110ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MultiplyAndAccumulateI8x8) {
  __uint128_t arg1 = MakeUInt128(0x5848'4063'5342'2072ULL, 0x2258'2848'8648'1584ULL);
  __uint128_t arg2 = MakeUInt128(0x7823'9864'5659'6116ULL, 0x3548'8623'0577'4564ULL);
  __uint128_t arg3 = MakeUInt128(0x8797'1089'3145'6691ULL, 0x3686'7228'7489'4056ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("mla %0.8b, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xc76f'1035'1337'865dULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MultiplyAndSubtractI16x4IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x8297'4555'7067'4983ULL, 0x8505'4945'8858'6926ULL);
  __uint128_t arg2 = MakeUInt128(0x6549'9119'8818'3479ULL, 0x7753'5663'6980'7426ULL);
  __uint128_t arg3 = MakeUInt128(0x4524'9192'1732'1721ULL, 0x4772'3501'4144'1973ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("mls %0.4h, %1.4h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xcefc'e99a'd58a'9ad9ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MultiplyAndSubtractI8x8) {
  __uint128_t arg1 = MakeUInt128(0x0635'3422'0722'2582ULL, 0x8488'6481'5845'6028ULL);
  __uint128_t arg2 = MakeUInt128(0x9864'5659'6116'3548ULL, 0x8623'0577'4564'9803ULL);
  __uint128_t arg3 = MakeUInt128(0x1089'3145'6691'3686ULL, 0x7228'7489'4056'0101ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("mls %0.8b, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x80d5'b973'bfa5'8df6ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MultiplyI32x4IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x143'3345'4776'2416ULL, 0x8625'1898'3569'4855ULL);
  __uint128_t arg2 = MakeUInt128(0x627'2327'9178'6085ULL, 0x7843'8382'7967'9766ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("mul %0.4s, %1.4s, %2.s[1]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xcec2'3e83'0d48'815aULL, 0xd12b'8728'8ae0'a3f3ULL));
}

TEST(Arm64InsnTest, PolynomialMultiplyLongU64x2) {
  __uint128_t arg1 = MakeUInt128(0x1000'1000'1000'1000ULL, 0xffff'eeee'ffff'eeeeULL);
  __uint128_t arg2 = MakeUInt128(0x1'0001ULL, 0xffff'eeee'ffff'eeeeULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmull %0.1q, %1.1d, %2.1d")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1000ULL, 0x1000ULL));
}

TEST(Arm64InsnTest, PolynomialMultiplyLongU64x2Upper) {
  __uint128_t arg1 = MakeUInt128(0xffff'eeee'ffff'eeeeULL, 0x1000'1000'1000'1000ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'eeee'ffff'eeeeULL, 0x1'0001ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmull2 %0.1q, %1.2d, %2.2d")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1000ULL, 0x1000ULL));
}

TEST(Arm64InsnTest, PolynomialMultiplyLongU8x8) {
  __uint128_t arg1 = MakeUInt128(0x1327'6561'8093'7734ULL, 0x4403'0707'4692'1120ULL);
  __uint128_t arg2 = MakeUInt128(0x9838'9522'8684'7831ULL, 0x2355'2658'2131'4495ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmull %0.8h, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4300'4bcc'17e8'05f4ULL, 0x0828'07a8'3521'0ce2ULL));
}

TEST(Arm64InsnTest, PolynomialMultiplyLongU8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x4439'6582'5337'5438ULL, 0x8569'0941'1303'1509ULL);
  __uint128_t arg2 = MakeUInt128(0x1865'6196'7337'8623ULL, 0x6256'1252'1632'0862ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmull2 %0.8h, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x015a'0056'00a8'0372ULL, 0x30ea'1da6'0082'14d2ULL));
}

TEST(Arm64InsnTest, PolynomialMultiplyU8x8) {
  __uint128_t arg1 = MakeUInt128(0x1862'0564'7693'1257ULL, 0x0586'3566'2018'5581ULL);
  __uint128_t arg2 = MakeUInt128(0x1668'0396'2657'9787ULL, 0x7185'5608'4552'9654ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("pmul %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xd0d0'0f18'f409'5e25ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongElemI16x4) {
  __uint128_t arg1 = MakeUInt128(0x9463'2295'6398'9898ULL, 0x9358'2116'7456'2701ULL);
  __uint128_t arg2 = MakeUInt128(0x0218'3564'6220'1349ULL, 0x6715'1881'9097'3038ULL);
  __uint128_t arg3 = MakeUInt128(0x1198'0049'7340'7239ULL, 0x6103'6854'0664'3193ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlal %0.4s, %1.4h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x37c4'a349'4b9d'b539ULL, 0x37c3'dab4'13a5'8e33ULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongElemI16x4Upper) {
  __uint128_t arg1 = MakeUInt128(0x9478'2218'1852'8624ULL, 0x0851'4006'6604'4332ULL);
  __uint128_t arg2 = MakeUInt128(0x5888'5698'6705'4315ULL, 0x4706'9657'4745'8550ULL);
  __uint128_t arg3 = MakeUInt128(0x3323'2334'2107'3015ULL, 0x4594'0516'5537'9068ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlal2 %0.4s, %1.8h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5c30'bd48'3c11'9e0fULL, 0x48ec'c5ab'6efb'3a86ULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongElemI16x4Upper2) {
  __uint128_t arg1 = MakeUInt128(0x9968'2628'2472'7064ULL, 0x1336'2221'7892'3903ULL);
  __uint128_t arg2 = MakeUInt128(0x1760'8542'8943'7339ULL, 0x3561'8891'6512'5042ULL);
  __uint128_t arg3 = MakeUInt128(0x4404'0089'5271'9837ULL, 0x8738'6480'5847'2689ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlal2 %0.4s, %1.8h, %2.h[7]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5d27'e9db'5e54'd15aULL, 0x8b39'd9f6'5f64'ea0aULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x9779'9400'1260'1642ULL, 0x2760'9260'8234'9304ULL);
  __uint128_t arg2 = MakeUInt128(0x1180'6438'2913'8347ULL, 0x3546'7972'5399'2623ULL);
  __uint128_t arg3 = MakeUInt128(0x3879'1582'9984'8645ULL, 0x9271'7340'5922'5620ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal %0.4s, %1.4h, %2.4h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x3b6b'd2a2'8eac'7893ULL, 0x8b4c'38c0'2eda'b620ULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9779'9400'1260'1642ULL, 0x2760'9260'8234'9304ULL);
  __uint128_t arg2 = MakeUInt128(0x1180'6438'2913'8347ULL, 0x3546'7972'5399'2623ULL);
  __uint128_t arg3 = MakeUInt128(0x3879'1582'9984'8645ULL, 0x9271'7340'5922'5620ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal %0.8h, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x3b5b'1ca2'8ec6'9893ULL, 0x8b78'36c0'2ef2'5620ULL));
}

TEST(Arm64InsnTest, SignedMultiplyAddLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x5514'4350'2182'8702ULL, 0x6685'6106'6500'3531ULL);
  __uint128_t arg2 = MakeUInt128(0x0502'1631'8206'0176ULL, 0x0921'7984'6849'3686ULL);
  __uint128_t arg3 = MakeUInt128(0x3161'2937'2795'1873ULL, 0x0789'7263'7353'7171ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlal2 %0.8h, %1.16b, %2.16b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5a69'2937'32c3'0119ULL, 0x0b1f'6288'a12c'6e89ULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt16x4IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x9293'4595'8897'0695ULL, 0x3653'4940'6034'0216ULL);
  __uint128_t arg2 = MakeUInt128(0x6544'3755'8900'4563ULL, 0x2882'2505'4525'5640ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull %0.4s, %1.4h, %2.h[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xdfa2'8565'01c8'b49fULL, 0xe257'4dd9'12dc'119fULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt16x4IndexedElemPosition2) {
  __uint128_t arg1 = MakeUInt128(0x9293'4595'8897'0695ULL, 0x3653'4940'6034'0216ULL);
  __uint128_t arg2 = MakeUInt128(0x6544'3755'8900'4563ULL, 0x2882'2505'4525'5640ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull %0.4s, %1.4h, %2.h[2]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xe630'cb23'016c'3279ULL, 0xe859'3fcf'0f0a'1d79ULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt16x4IndexedElemUpper) {
  __uint128_t arg1 = MakeUInt128(0x9279'0682'1207'3883ULL, 0x7781'4233'5628'2360ULL);
  __uint128_t arg2 = MakeUInt128(0x8963'2080'6822'2468ULL, 0x0122'4826'1177'1858ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull2 %0.4s, %1.8h, %2.h[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0c40'a040'0507'df00ULL, 0x10fe'b068'096a'10b8ULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt16x8IndexedElemUpperPosition2) {
  __uint128_t arg1 = MakeUInt128(0x9279'0682'1207'3883ULL, 0x7781'4233'5628'2360ULL);
  __uint128_t arg2 = MakeUInt128(0x8963'2080'6822'2468ULL, 0x0122'4826'1177'1858ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull2 %0.4s, %1.8h, %2.h[2]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0af0'1400'047d'b000ULL, 0x0f2b'e080'0867'7980ULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt32x2) {
  __uint128_t arg1 = MakeUInt128(0x8765'4321'1234'5678ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'0000'0002ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smull %0.2d, %1.2s, %2.2s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'2468'acf0ULL, 0x0000'0000'789a'bcdfULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt32x2IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x8293'4595'4897'0695ULL, 0x3653'4940'6034'0216ULL);
  __uint128_t arg2 = MakeUInt128(0x6544'3755'0900'4563ULL, 0x2882'2505'4525'5640ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull %0.2d, %1.2s, %2.s[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x028d'62e8'042d'b49fULL, 0xfb97'0b73'6db5'119fULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt32x2IndexedElemUpper) {
  __uint128_t arg1 = MakeUInt128(0x9279'0682'1207'3883ULL, 0x7781'4233'5628'2360ULL);
  __uint128_t arg2 = MakeUInt128(0x8963'2080'6822'2468ULL, 0x0122'4826'1177'1858ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("smull2 %0.2d, %1.4s, %2.s[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x230b'cbf4'5807'df00ULL, 0x309c'730e'3c98'10b8ULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9191'7915'5224'1718ULL, 0x9585'3616'8059'4741ULL);
  __uint128_t arg2 = MakeUInt128(0x2341'9339'8420'2187ULL, 0x4564'9256'4434'6239ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smull %0.8h, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xd848'0480'02f7'f4a8ULL, 0xf0d3'e3d1'cc7b'04adULL));
}

TEST(Arm64InsnTest, SignedMultiplyLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9314'0529'7634'7574ULL, 0x8119'3567'0911'0137ULL);
  __uint128_t arg2 = MakeUInt128(0x7517'2100'8031'5590ULL, 0x2485'3090'6692'0376ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smull2 %0.8h, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0396'f8b2'0003'195aULL, 0xee24'f3fd'09f0'd2f0ULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongElemI16x4) {
  __uint128_t arg1 = MakeUInt128(0x9143'4478'8636'0410ULL, 0x3182'3507'3650'2778ULL);
  __uint128_t arg2 = MakeUInt128(0x5908'9757'8272'7313ULL, 0x0504'8893'9890'0992ULL);
  __uint128_t arg3 = MakeUInt128(0x3913'5033'7325'0855ULL, 0x9826'5586'7089'2426ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlsl %0.4s, %1.4h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xfd58'2027'7523'1935ULL, 0x61d6'9fb0'921d'b6b6ULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongElemI16x4Upper) {
  __uint128_t arg1 = MakeUInt128(0x9320'1991'9968'8285ULL, 0x1718'3953'6691'3452ULL);
  __uint128_t arg2 = MakeUInt128(0x2244'4708'0459'2396ULL, 0x6028'1715'6551'5656ULL);
  __uint128_t arg3 = MakeUInt128(0x6611'1359'8231'1225ULL, 0x0628'9058'5491'4509ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlsl2 %0.4s, %1.8h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x6453'26f0'814d'99a3ULL, 0x05c4'2900'5398'0b2eULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongElemI32x2) {
  __uint128_t arg1 = MakeUInt128(0x9143'4478'8636'0410ULL, 0x3182'3507'3650'2778ULL);
  __uint128_t arg2 = MakeUInt128(0x5908'9757'8272'7313ULL, 0x0504'8893'9890'0992ULL);
  __uint128_t arg3 = MakeUInt128(0x3913'5033'7325'0855ULL, 0x9826'5586'7089'2426ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlsl %0.2d, %1.2s, %2.s[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x636e'9f19'49e4'36e5ULL, 0xbea9'aa15'898a'175eULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongElemI32x2Upper) {
  __uint128_t arg1 = MakeUInt128(0x9320'1991'9968'8285ULL, 0x1718'3953'6691'3452ULL);
  __uint128_t arg2 = MakeUInt128(0x2244'4708'0459'2396ULL, 0x6028'1715'6551'5656ULL);
  __uint128_t arg3 = MakeUInt128(0x6611'1359'8231'1225ULL, 0x0628'9058'5491'4509ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("smlsl2 %0.2d, %1.4s, %2.s[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5856'6f5f'3e5c'b195ULL, 0x311'2fe3'a3dd'7571ULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9662'5393'3953'8092ULL, 0x2195'5919'1818'8552ULL);
  __uint128_t arg2 = MakeUInt128(0x6780'6214'9923'1727ULL, 0x6316'3218'3398'9693ULL);
  __uint128_t arg3 = MakeUInt128(0x8075'6168'5591'1752ULL, 0x9984'5013'2067'1293ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlsl %0.8h, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x9764'560f'6111'2814ULL, 0xc42a'8113'00a1'1b17ULL));
}

TEST(Arm64InsnTest, SignedMultiplySubtractLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9826'9030'8911'1856ULL, 0x8798'6929'4705'1352ULL);
  __uint128_t arg2 = MakeUInt128(0x4816'0917'4324'3015ULL, 0x3836'8470'7292'8989ULL);
  __uint128_t arg3 = MakeUInt128(0x8284'6022'2373'0145ULL, 0x2655'6798'9862'7767ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("smlsl2 %0.8h, %1.16b, %2.16b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x62e6'6248'2c48'2763ULL, 0x40cd'7d88'cb3e'6577ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyAddLongElemI16x4) {
  __uint128_t arg1 = MakeUInt128(0x9027'6018'3484'0306ULL, 0x8113'8185'5105'9797ULL);
  __uint128_t arg2 = MakeUInt128(0x0566'4007'5094'2608ULL, 0x7885'7357'9603'7324ULL);
  __uint128_t arg3 = MakeUInt128(0x5141'4678'6703'6880ULL, 0x9880'6097'1642'5849ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlal %0.4s, %1.4h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x61c8'e2c8'67f7'07f8ULL, 0xc5df'e723'3481'6629ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyAddLongElemI16x4Upper) {
  __uint128_t arg1 = MakeUInt128(0x9454'2368'2886'0613ULL, 0x4084'1486'3776'7009ULL);
  __uint128_t arg2 = MakeUInt128(0x6120'7151'2491'4043ULL, 0x0272'5386'0764'8236ULL);
  __uint128_t arg3 = MakeUInt128(0x3414'3346'2351'8975ULL, 0x7664'5216'4137'6796ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlal2 %0.4s, %1.8h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x3c00'351c'3352'428eULL, 0x7f9b'6cda'4425'df7cULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyAddLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9696'9202'5388'6503ULL, 0x4577'1831'7668'6885ULL);
  __uint128_t arg2 = MakeUInt128(0x9236'8148'8475'2764ULL, 0x9846'8821'9497'3972ULL);
  __uint128_t arg3 = MakeUInt128(0x9707'7371'8718'8400ULL, 0x4143'2312'7636'5048ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("umlal %0.8h, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xc1d3'b199'967b'852cULL, 0x96cf'42b6'bfc8'50d8ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyAddLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9055'6376'9525'2326ULL, 0x5361'4424'7802'3082ULL);
  __uint128_t arg2 = MakeUInt128(0x6811'8310'3773'5887ULL, 0x0892'4061'3031'3364ULL);
  __uint128_t arg3 = MakeUInt128(0x7737'1011'6282'1461ULL, 0x4661'6794'0409'0518ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("umlal2 %0.8h, %1.16b, %2.16b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x8db7'1073'6c12'4729ULL, 0x48f9'9ee6'1509'12bcULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt16x4IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x9086'9960'3302'7634ULL, 0x7870'8108'1754'5011ULL);
  __uint128_t arg2 = MakeUInt128(0x9307'1412'2339'0866ULL, 0x3938'3395'2942'5786ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull %0.4s, %1.4h, %2.h[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x01ac'62cc'03e0'b8b8ULL, 0x04bd'c564'0508'1c40ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt16x4IndexedElemPosition2) {
  __uint128_t arg1 = MakeUInt128(0x9086'9960'3302'7634ULL, 0x7870'8108'1754'5011ULL);
  __uint128_t arg2 = MakeUInt128(0x9307'1412'2339'0866ULL, 0x3938'3395'2942'5786ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull %0.4s, %1.4h, %2.h[2]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x03ff'be24'0944'5fa8ULL, 0x0b54'a16c'0c06'48c0ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt16x4IndexedElemPosition4) {
  __uint128_t arg1 = MakeUInt128(0x9132'7104'9547'8599ULL, 0x1801'9696'7835'3214ULL);
  __uint128_t arg2 = MakeUInt128(0x6444'1189'2606'3152ULL, 0x6618'1674'4319'3550ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull %0.4s, %1.4h, %2.h[4]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1f16'5930'1bd2'6cd0ULL, 0x1e3c'b9a0'1789'2540ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt16x8IndexedElemPosition2Upper) {
  __uint128_t arg1 = MakeUInt128(0x9815'7936'7897'6697ULL, 0x4220'5750'5968'3440ULL);
  __uint128_t arg2 = MakeUInt128(0x8697'3502'0141'0206ULL, 0x7235'8502'0072'4522ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull2 %0.4s, %1.8h, %2.h[2]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1283'3ad0'0ad1'a880ULL, 0x0db1'2440'1214'3ea0ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt16x8IndexedElemUpperPosition2) {
  __uint128_t arg1 = MakeUInt128(0x9815'7936'7897'6697ULL, 0x4220'5750'5968'3440ULL);
  __uint128_t arg2 = MakeUInt128(0x8697'3502'0141'0206ULL, 0x7235'8502'0072'4522ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull2 %0.4s, %1.8h, %2.h[2]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1283'3ad0'0ad1'a880ULL, 0x0db1'2440'1214'3ea0ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt32x2) {
  __uint128_t arg1 = MakeUInt128(0x8765'4321'1234'5678ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'0000'0002ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umull %0.2d, %1.2s, %2.2s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'2468'acf0ULL, 0x8765'4320'789a'bcdfULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt32x2IndexedElem) {
  __uint128_t arg1 = MakeUInt128(0x9086'9960'3302'7634ULL, 0x7870'8108'1754'5011ULL);
  __uint128_t arg2 = MakeUInt128(0x9307'1412'2339'0866ULL, 0x3938'3395'2942'5786ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull %0.2d, %1.2s, %2.s[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0704'b361'd440'b8b8ULL, 0x13e2'99ae'10cc'1c40ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt32x2IndexedElemUpper) {
  __uint128_t arg1 = MakeUInt128(0x9815'7936'7897'6697ULL, 0x4220'5750'5968'3440ULL);
  __uint128_t arg2 = MakeUInt128(0x8697'3502'0141'0206ULL, 0x7235'8502'0072'4522ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WX_ARG("umull2 %0.2d, %1.4s, %2.s[0]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0070'1c5e'6d19'b980ULL, 0x0052'eb13'48c0'abe0ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9149'0556'2842'5039ULL, 0x1275'7710'2840'2799ULL);
  __uint128_t arg2 = MakeUInt128(0x8066'3658'2548'8926ULL, 0x4880'2545'6610'1729ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umull %0.8h, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x05c8'1290'2ad0'0876ULL, 0x4880'1d16'010e'1d90ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplyLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9709'6834'0800'5355ULL, 0x9849'1754'1738'1883ULL);
  __uint128_t arg2 = MakeUInt128(0x9994'4697'4867'6265ULL, 0x5165'8276'5848'3588ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umull2 %0.8h, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x07e8'0fc0'04f8'4598ULL, 0x3018'1ccd'0bae'26b8ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongElemI16x4) {
  __uint128_t arg1 = MakeUInt128(0x9128'0092'8252'5619ULL, 0x0205'2630'1639'1147ULL);
  __uint128_t arg2 = MakeUInt128(0x7247'3314'8573'9107ULL, 0x7758'7442'5387'6117ULL);
  __uint128_t arg3 = MakeUInt128(0x4657'8671'1694'1477ULL, 0x6421'4411'1126'3583ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlsl %0.4s, %1.4h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x0268'619b'e9b2'6a3cULL, 0x1876'4719'10da'19edULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongElemI16x4Upper) {
  __uint128_t arg1 = MakeUInt128(0x9420'7571'3627'5167ULL, 0x4573'1891'8945'6283ULL);
  __uint128_t arg2 = MakeUInt128(0x5257'0441'3354'3758ULL, 0x5753'4269'8699'4725ULL);
  __uint128_t arg3 = MakeUInt128(0x4703'1656'6139'9199ULL, 0x9682'6282'4727'0641ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlsl2 %0.4s, %1.8h, %2.h[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x2b7d'4cb2'4d79'259dULL, 0x8895'afc6'423a'13adULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongElemI32x2) {
  __uint128_t arg1 = MakeUInt128(0x9128'0092'8252'5619ULL, 0x0205'2630'1639'1147ULL);
  __uint128_t arg2 = MakeUInt128(0x7247'3314'8573'9107ULL, 0x7758'7442'5387'6117ULL);
  __uint128_t arg3 = MakeUInt128(0x4657'8671'1694'1477ULL, 0x6421'4411'1126'3583ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlsl %0.2d, %1.2s, %2.s[0]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x267'eae5'3954'90c8ULL, 0x1875'f491'5525'7f85ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongElemI32x2Upper) {
  __uint128_t arg1 = MakeUInt128(0x9420'7571'3627'5167ULL, 0x4573'1891'8945'6283ULL);
  __uint128_t arg2 = MakeUInt128(0x5257'0441'3354'3758ULL, 0x5753'4269'8699'4725ULL);
  __uint128_t arg3 = MakeUInt128(0x4703'1656'6139'9199ULL, 0x9682'6282'4727'0641ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG("umlsl2 %0.2d, %1.4s, %2.s[1]")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x1adc'33ec'008c'8256ULL, 0x802b'e95f'0d44'8570ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x4577'7724'5752'0386ULL, 0x5437'5428'2825'6714ULL);
  __uint128_t arg2 = MakeUInt128(0x1288'5834'5444'3513ULL, 0x2562'0544'6424'1011ULL);
  __uint128_t arg3 = MakeUInt128(0x0379'5546'4190'5811ULL, 0x6862'3059'6447'6958ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("umlsl %0.8h, %1.8b, %2.8b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xe6ed'3f7e'40f1'4e1fULL, 0x6388'f121'3b5f'6208ULL));
}

TEST(Arm64InsnTest, UnsignedMultiplySubtractLongInt8x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x4739'3765'6433'6319ULL, 0x7978'6803'6718'7307ULL);
  __uint128_t arg2 = MakeUInt128(0x9693'9242'3632'1448ULL, 0x4503'5477'6315'6702ULL);
  __uint128_t arg3 = MakeUInt128(0x5539'0065'4231'1792ULL, 0x0153'4649'7792'9066ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("umlsl2 %0.8h, %1.16b, %2.16b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x2d64'fe6d'13ec'1784ULL, 0xe0b6'44e1'5572'8f01ULL));
}

}  // namespace
