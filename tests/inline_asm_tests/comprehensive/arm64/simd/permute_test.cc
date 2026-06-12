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

TEST(Arm64InsnTest, DuplicateInt32x4FromElem) {
  __uint128_t arg = MakeUInt128(0x0000'0014'0000'000aULL, 0x0000'0028'0000'001eULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4s, %1.s[2]")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'001e'0000'001eULL, 0x0000'001e'0000'001eULL));
}

TEST(Arm64InsnTest, DuplicateInt32x4FromGpr) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_R_ARG("dup %0.4s, %w1")(0x1234'5678U);
  ASSERT_EQ(res, MakeUInt128(0x1234'5678'1234'5678ULL, 0x1234'5678'1234'5678ULL));
}

TEST(Arm64InsnTest, DuplicateRegIntoSimd128) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_R_ARG("dup %0.16b, %w1")(0xabU);
  ASSERT_EQ(res, MakeUInt128(0xabab'abab'abab'ababULL, 0xabab'abab'abab'ababULL));
}

TEST(Arm64InsnTest, ExtractNarrow2Int16x8ToInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x1844'3965'8253'3754ULL, 0x3885'6909'4113'0315ULL);
  __uint128_t arg2 = MakeUInt128(0x6121'8656'1967'3378ULL, 0x6236'2561'2521'6320ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("xtn2 %0.16b, %1.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x6121'8656'1967'3378ULL, 0x8509'1315'4465'5354ULL));
}

TEST(Arm64InsnTest, ExtractNarrowI16x8ToI8x8) {
  __uint128_t arg = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x0011'2233'4455'6677ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("xtn %0.8b, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x1133'5577'2367'abefULL, 0x0ULL));
}

TEST(Arm64InsnTest, ExtractNarrowI32x4ToI16x4) {
  __uint128_t arg = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x0011'2233'4455'6677ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("xtn %0.4h, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x2233'6677'4567'cdefULL, 0x0ULL));
}

TEST(Arm64InsnTest, ExtractNarrowI64x2ToI32x2) {
  __uint128_t arg = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x0011'2233'4455'6677ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("xtn %0.2s, %1.2d")(arg);
  ASSERT_EQ(res, MakeUInt128(0x4455'6677'89ab'cdefULL, 0x0ULL));
}

TEST(Arm64InsnTest, ExtractVectorFromPair) {
  __uint128_t op1 = MakeUInt128(0x0011'2233'4455'6677ULL, 0x8899'aabb'ccdd'eeffULL);
  __uint128_t op2 = MakeUInt128(0x0001'0203'0405'0607ULL, 0x0809'0a0b'0c0d'0e0fULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.16b, %1.16b, %2.16b, #8")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x8899'aabb'ccdd'eeffULL, 0x0001'0203'0405'0607ULL));
}

TEST(Arm64InsnTest, ExtractVectorFromPairHalfWidth) {
  __uint128_t op1 = MakeUInt128(0x8138'2686'8386'8942ULL, 0x7741'5599'1855'9252ULL);
  __uint128_t op2 = MakeUInt128(0x3622'2626'0991'2460ULL, 0x8051'2438'8439'0451ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #3")(op1, op2);
  ASSERT_EQ(res, MakeUInt128(0x9124'6081'3826'8683ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ExtractVectorFromPairHalfWidthPosition1) {
  __uint128_t op1 = MakeUInt128(0x9471'3296'2107'3404ULL, 0x3751'8957'3596'1458ULL);
  __uint128_t op2 = MakeUInt128(0x9048'0109'4121'4722ULL, 0x1317'9476'4777'2622ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ext %0.8b, %1.8b, %2.8b, #1")(op1, op2);
  ASSERT_EQ(res, MakeUInt128(0x2294'7132'9621'0734ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, InsertRegPartIntoSimd128) {
  uint64_t arg = 0xffff'eeee'dddd'ccccULL;
  __uint128_t res = MakeUInt128(0x1111'aaaa'2222'bbbbULL, 0x3333'cccc'4444'ddddULL);

  constexpr auto MovByte = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("mov %0.b[3], %w1");
  res = MovByte(arg, res);
  ASSERT_EQ(res, MakeUInt128(0x1111'aaaa'cc22'bbbbULL, 0x3333'cccc'4444'ddddULL));

  constexpr auto MovDoubleWord = ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG("mov %0.d[1], %x1");
  ASSERT_EQ(MovDoubleWord(arg, res),
            MakeUInt128(0x1111'aaaa'cc22'bbbbULL, 0xffff'eeee'dddd'ccccULL));
}

TEST(Arm64InsnTest, Rev16Int8x16) {
  __uint128_t arg = MakeUInt128(0x9904'8010'9412'1472ULL, 0x2131'7947'6477'7262ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev16 %0.16b, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0499'1080'1294'7214ULL, 0x3121'4779'7764'6272ULL));
}

TEST(Arm64InsnTest, Rev32Int16x8) {
  __uint128_t arg = MakeUInt128(0x8662'2371'7215'9160ULL, 0x7716'6925'4748'7389ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev32 %0.8h, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x2371'8662'9160'7215ULL, 0x6925'7716'7389'4748ULL));
}

TEST(Arm64InsnTest, Rev64Int32x4) {
  __uint128_t arg = MakeUInt128(0x5306'7360'9657'1209ULL, 0x1807'6383'2716'6416ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.4s, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x9657'1209'5306'7360ULL, 0x2716'6416'1807'6383ULL));
}

TEST(Arm64InsnTest, SimdVectorElemDuplicate) {
  __uint128_t arg = MakeUInt128(0x3021'6471'5509'7925ULL, 0x9230'9907'9654'7376ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8b, %1.b[5]")(arg);
  ASSERT_EQ(res, MakeUInt128(0x6464'6464'6464'6464ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SimdVectorElemDuplicateInt16AtIndex7) {
  __uint128_t arg = MakeUInt128(0x2582'2620'5224'8940ULL, 0x7726'7194'7826'8482ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4h, %1.h[7]")(arg);
  ASSERT_EQ(res, MakeUInt128(0x7726'7726'7726'7726ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SimdVectorElemInsert) {
  __uint128_t arg1 = MakeUInt128(0x7120'8443'3573'2654ULL, 0x8938'2391'1932'5974ULL);
  __uint128_t arg2 = MakeUInt128(0x7656'1809'3773'4440ULL, 0x3070'7469'2112'0191ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("mov %0.s[2], %1.s[1]")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7656'1809'3773'4440ULL, 0x3070'7469'7120'8443ULL));
}

TEST(Arm64InsnTest, Tbl2Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x0224'0528'0002'0910ULL, 0x1807'2803'1900'2203ULL);
  constexpr auto Tbl2 = ASM_INSN_WRAP_FUNC_W_RES_WWW_CLOBBER(
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "tbl %0.16b, {v31.16b, v0.16b}, %3.16b",
      ("v31", "v0"));
  ASSERT_EQ(Tbl2(arg1, arg2, arg3),
            MakeUInt128(0x2200'5500'0022'99ffULL, 0x8777'0033'9800'0033ULL));
}

TEST(Arm64InsnTest, Tbl3Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x7060'5040'3020'1000ULL, 0xf0e0'd0c0'b0a0'9080ULL);
  __uint128_t arg4 = MakeUInt128(0x0718'2640'3929'1035ULL, 0x3526'1900'4021'1304ULL);
  constexpr auto Tbl3 = ASM_INSN_WRAP_FUNC_W_RES_WWWW_CLOBBER(
      "mov v30.16b, %1.16b\n\t"
      "mov v31.16b, %2.16b\n\t"
      "mov v0.16b, %3.16b\n\t"
      "tbl %0.16b, {v30.16b-v0.16b}, %4.16b",
      ("v30", "v31", "v0"));
  ASSERT_EQ(Tbl3(arg1, arg2, arg3, arg4),
            MakeUInt128(0x7787'6000'0090'ff00ULL, 0x0060'9800'0010'3244ULL));
}

TEST(Arm64InsnTest, Tbl4Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x7060'5040'3020'1000ULL, 0xf0e0'd0c0'b0a0'9080ULL);
  __uint128_t arg4 = MakeUInt128(0x7f6f'5f4f'3f2f'1fffULL, 0xffef'dfcf'bfaf'9f8fULL);
  __uint128_t arg5 = MakeUInt128(0x0718'2640'3929'1035ULL, 0x3526'1900'4021'1304ULL);
  constexpr auto Tbl4 = ASM_INSN_WRAP_FUNC_W_RES_WWWWW_CLOBBER(
      "mov v30.16b, %1.16b\n\t"
      "mov v31.16b, %2.16b\n\t"
      "mov v0.16b, %3.16b\n\t"
      "mov v1.16b, %4.16b\n\t"
      "tbl %0.16b, {v30.16b-v1.16b}, %5.16b",
      ("v30", "v31", "v0", "v1"));
  ASSERT_EQ(Tbl4(arg1, arg2, arg3, arg4, arg5),
            MakeUInt128(0x7787'6000'9f90'ff5fULL, 0x5f60'9800'0010'3244ULL));
}

TEST(Arm64InsnTest, TblInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x0905'0608'0801'0408ULL, 0x0506'0002'0603'0202ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("tbl %0.16b, {%1.16b}, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9955'6688'8811'4488ULL, 0x5566'0022'6633'2222ULL));
}

TEST(Arm64InsnTest, TblInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x0104'0115'0912'0605ULL, 0x0315'0809'0709'1312ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("tbl %0.8b, {%1.16b}, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1144'1100'9900'6655ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, Tbx2Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x0224'0528'0002'0910ULL, 0x1807'2803'1900'2203ULL);
  __uint128_t res = MakeUInt128(0x7494'0784'8844'2377ULL, 0x2175'1543'3426'0306ULL);
  constexpr auto Tbx2 = ASM_INSN_WRAP_FUNC_W_RES_WWW0_CLOBBER(
      "mov v0.16b, %1.16b\n\t"
      "mov v1.16b, %2.16b\n\t"
      "tbx %0.16b, {v0.16b, v1.16b}, %3.16b",
      ("v0", "v1"));
  ASSERT_EQ(Tbx2(arg1, arg2, arg3, res),
            MakeUInt128(0x2294'5584'0022'99ffULL, 0x8777'1533'9800'0333ULL));
}

TEST(Arm64InsnTest, Tbx3Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x7060'5040'3020'1000ULL, 0xf0e0'd0c0'b0a0'9080ULL);
  __uint128_t arg4 = MakeUInt128(0x0718'2640'3929'1035ULL, 0x3526'1900'4021'1304ULL);
  __uint128_t res = MakeUInt128(0x0136'7763'1084'9135ULL, 0x1615'6422'6984'7507ULL);
  constexpr auto Tbx3 = ASM_INSN_WRAP_FUNC_W_RES_WWWW0_CLOBBER(
      "mov v0.16b, %1.16b\n\t"
      "mov v1.16b, %2.16b\n\t"
      "mov v2.16b, %3.16b\n\t"
      "tbx %0.16b, {v0.16b, v1.16b, v2.16b}, %4.16b",
      ("v0", "v1", "v2"));
  ASSERT_EQ(Tbx3(arg1, arg2, arg3, arg4, res),
            MakeUInt128(0x7787'6063'1090'ff35ULL, 0x1660'9800'6910'3244ULL));
}

TEST(Arm64InsnTest, Tbx4Int8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x7665'5443'3221'10ffULL, 0xfeed'dccb'baa9'9887ULL);
  __uint128_t arg3 = MakeUInt128(0x7060'5040'3020'1000ULL, 0xf0e0'd0c0'b0a0'9080ULL);
  __uint128_t arg4 = MakeUInt128(0x7f6f'5f4f'3f2f'1fffULL, 0xffef'dfcf'bfaf'9f8fULL);
  __uint128_t arg5 = MakeUInt128(0x0718'2640'3929'1035ULL, 0x3526'1900'4021'1304ULL);
  __uint128_t res = MakeUInt128(0x5818'3196'3763'7076ULL, 0x1799'1919'2035'7958ULL);
  constexpr auto Tbx4 = ASM_INSN_WRAP_FUNC_W_RES_WWWWW0_CLOBBER(
      "mov v0.16b, %1.16b\n\t"
      "mov v1.16b, %2.16b\n\t"
      "mov v2.16b, %3.16b\n\t"
      "mov v3.16b, %4.16b\n\t"
      "tbx %0.16b, {v0.16b-v3.16b}, %5.16b",
      ("v0", "v1", "v2", "v3"));
  ASSERT_EQ(Tbx4(arg1, arg2, arg3, arg4, arg5, res),
            MakeUInt128(0x7787'6096'9f90'ff5fULL, 0x5f60'9800'2010'3244ULL));
}

TEST(Arm64InsnTest, TbxInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t arg2 = MakeUInt128(0x0915'0618'0801'0408ULL, 0x0516'0002'0603'1202ULL);
  __uint128_t arg3 = MakeUInt128(0x6668'5592'3356'5463ULL, 0x9138'3631'8574'5698ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("tbx %0.16b, {%1.16b}, %2.16b")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x9968'6692'8811'4488ULL, 0x5538'0022'6633'5622ULL));
}

}  // namespace
