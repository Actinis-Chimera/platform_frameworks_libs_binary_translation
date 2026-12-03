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

TEST(Arm64InsnTest, ArithmeticRoundingShiftRightAccumulateInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9894'6715'4357'8468ULL, 0x7886'1444'5812'3145ULL);
  __uint128_t arg2 = MakeUInt128(0x1412'1478'0573'4551ULL, 0x0500'8019'0869'9603ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("srsra %0.8h, %1.8h, #12")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x140c'147e'0577'4549ULL, 0x0508'801a'086f'9606ULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightAccumulateInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9276'4579'3106'5792ULL, 0x2955'2498'8727'5846ULL);
  __uint128_t arg2 = MakeUInt128(0x0101'6552'5637'5678ULL, 0x5667'2279'6619'8857ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.8h, %1.8h, #12")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x00fa'6556'563a'567dULL, 0x5669'227b'6611'885cULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightAccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9667'1796'4346'8760ULL, 0x0770'4799'9537'8833ULL);
  __uint128_t arg2 = MakeUInt128(0x2557'1769'0819'6030ULL, 0x9201'8240'1884'2705ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %d0, %d1, #40")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2557'1769'07af'c747ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightBy64AccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9223'3436'5779'1601ULL, 0x2809'3179'4017'1859ULL);
  __uint128_t arg2 = MakeUInt128(0x3498'0252'4990'6698ULL, 0x4233'0173'5035'8044ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %d0, %d1, #64")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3498'0252'4990'6697ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightBy64Int64x1) {
  __uint128_t arg = MakeUInt128(0x9176'0426'0176'3387ULL, 0x0454'9901'7614'3641ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %d0, %d1, #64")(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightInt64x1) {
  __uint128_t arg = MakeUInt128(0x9486'0150'4665'2681ULL, 0x4398'7705'1615'3170ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %d0, %d1, #39")(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ff29'0c02ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ArithmeticShiftRightInt64x2) {
  __uint128_t arg = MakeUInt128(0x7501'1164'9832'7856ULL, 0x3531'6145'1684'5769ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshr %0.2d, %1.2d, #35")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0ea0'222cULL, 0x0000'0000'06a6'2c28ULL));
}

TEST(Arm64InsnTest, LogicalRoundingShiftRightAccumulateInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9843'4522'5161'0507ULL, 0x0270'5623'5266'0127ULL);
  __uint128_t arg2 = MakeUInt128(0x6286'5403'6036'7453ULL, 0x2865'1057'0658'7488ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("srsra %0.8h, %1.8h, #12")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x6280'5407'603b'7453ULL, 0x2865'105c'065d'7488ULL));
}

TEST(Arm64InsnTest, LogicalShiftRightAccumulateInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9984'3452'2516'1050ULL, 0x7027'0562'3526'6012ULL);
  __uint128_t arg2 = MakeUInt128(0x4628'6540'3603'6745ULL, 0x3286'5105'7065'8748ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("usra %0.8h, %1.8h, #12")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4631'6543'3605'6746ULL, 0x328d'5105'7068'874eULL));
}

TEST(Arm64InsnTest, LogicalShiftRightAccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9004'1124'5379'0153ULL, 0x3296'6156'9705'2237ULL);
  __uint128_t arg2 = MakeUInt128(0x0499'9395'3221'5362ULL, 0x2748'4766'0361'3677ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("usra %d0, %d1, #40")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0499'9395'32b1'5773ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, LogicalShiftRightBy64AccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9886'5925'7866'2856ULL, 0x1249'6655'2353'3829ULL);
  __uint128_t arg2 = MakeUInt128(0x3559'1525'3478'4459ULL, 0x8183'1341'1290'0199ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("usra %d0, %d1, #64")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3559'1525'3478'4459ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, LogicalShiftRightBy64Int64x1) {
  __uint128_t arg = MakeUInt128(0x9474'6961'3436'0928ULL, 0x6148'4941'7850'1718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushr %d0, %d1, #64")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, LogicalShiftRightInt64x1) {
  __uint128_t arg = MakeUInt128(0x9859'7719'2180'5158ULL, 0x5321'4739'2653'2515ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushr %d0, %d1, #33")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'4c2c'bb8cULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, LogicalShiftRightInt64x2) {
  __uint128_t op = MakeUInt128(0x3962'6579'7877'1855ULL, 0x6084'5529'6541'2665ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushr %0.2d, %1.2d, #33")(op);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0000'1cb1'32bcULL, 0x0000'0000'3042'2a94ULL));
}

TEST(Arm64InsnTest, RoundingShiftRightNarrowI16x8) {
  __uint128_t arg = MakeUInt128(0x9303'7746'8809'9929ULL, 0x6877'5824'4104'7878ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rshrn %0.8b, %1.8h, #2")(arg);
  ASSERT_EQ(res, MakeUInt128(0x1e09'411e'c1d2'024aULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, RoundingShiftRightNarrowI16x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9314'5076'0716'7064ULL, 0x3556'8274'3774'3965ULL);
  __uint128_t arg2 = MakeUInt128(0x2103'0986'0409'2717ULL, 0x0909'5128'0863'0902ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("rshrn2 %0.16b, %1.8h, #2")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2103'0986'0409'2717ULL, 0x569d'dd59'c51e'c619ULL));
}

TEST(Arm64InsnTest, RoundingShiftRightNarrowI32x4) {
  __uint128_t arg = MakeUInt128(0x9303'7746'8809'9929ULL, 0x6877'5824'4104'7878ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rshrn %0.4h, %1.4s, #2")(arg);
  ASSERT_EQ(res, MakeUInt128(0xd609'1e1e'ddd2'664aULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftInsertInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x3763'5269'6934'4354ULL, 0x4004'7306'7198'8689ULL);
  __uint128_t arg2 = MakeUInt128(0x6369'4985'6730'2175ULL, 0x2313'2529'2653'7589ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sli %d0, %d1, #23")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x34b4'9a21'aa30'2175ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftInsertInt64x2) {
  __uint128_t arg1 = MakeUInt128(0x3270'2069'0287'2323ULL, 0x3005'3862'1634'7988ULL);
  __uint128_t arg2 = MakeUInt128(0x5094'6954'7200'4795ULL, 0x2311'2015'0432'9322ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sli %0.2d, %1.2d, #21")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0d20'50e4'6460'4795ULL, 0x0c42'c68f'3112'9322ULL));
}

TEST(Arm64InsnTest, ShiftLeftInt64x1) {
  __uint128_t arg = MakeUInt128(0x3903'5946'6469'1623ULL, 0x5396'8092'0139'4578ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shl %d0, %d1, #35")(arg);
  ASSERT_EQ(res, MakeUInt128(0x2348'b118'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftInt64x2) {
  __uint128_t arg = MakeUInt128(0x0750'1116'4983'2785ULL, 0x6353'1614'5168'4576ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shl %0.2d, %1.2d, #37")(arg);
  ASSERT_EQ(res, MakeUInt128(0x3064'f0a0'0000'0000ULL, 0x2d08'aec0'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftInt8x8) {
  __uint128_t arg = MakeUInt128(0x0402'9560'4734'6131ULL, 0x1382'6387'8897'5517ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shl %0.8b, %1.8b, #6")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0080'4000'c000'4040ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftLongInt32x2) {
  __uint128_t arg = MakeUInt128(0x9094'3346'7685'1422ULL, 0x1447'7379'3937'5170ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushll %0.2d, %1.2s, #9")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'00ed'0a28'4400ULL, 0x0000'0121'2866'8c00ULL));
}

TEST(Arm64InsnTest, ShiftLeftLongInt32x2By0) {
  __uint128_t arg = MakeUInt128(0x9945'6815'0652'6530ULL, 0x5371'8294'1270'3369ULL);
  // UXTL is an alias for USHLL for the shift count being zero.
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uxtl %0.2d, %1.2s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0652'6530ULL, 0x0000'0000'9945'6815ULL));
}

TEST(Arm64InsnTest, ShiftLeftLongInt32x2Upper) {
  __uint128_t arg = MakeUInt128(0x7096'8340'8005'3559ULL, 0x8491'7541'7381'8839ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushll2 %0.2d, %1.4s, #17")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'e703'1072'0000ULL, 0x0001'0922'ea82'0000ULL));
}

TEST(Arm64InsnTest, ShiftLeftLongInt8x8) {
  __uint128_t arg = MakeUInt128(0x2650'6976'2020'1995ULL, 0x5484'1265'0005'3944ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shll %0.8h, %1.8b, #8")(arg);
  ASSERT_EQ(res, MakeUInt128(0x2000'2000'1900'9500ULL, 0x2600'5000'6900'7600ULL));
}

TEST(Arm64InsnTest, ShiftLeftLongInt8x8Upper) {
  __uint128_t arg = MakeUInt128(0x9050'4292'2597'8771ULL, 0x0667'8738'4000'0616ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shll2 %0.8h, %1.16b, #8")(arg);
  ASSERT_EQ(res, MakeUInt128(0x4000'0000'0600'1600ULL, 0x0600'6700'8700'3800ULL));
}

TEST(Arm64InsnTest, ShiftRightInsertInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9112'2326'1879'4059ULL, 0x9415'5406'3270'1319ULL);
  __uint128_t arg2 = MakeUInt128(0x1537'6751'1583'0432ULL, 0x0849'8720'9202'8092ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sri %d0, %d1, #20")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1537'6911'2232'6187ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftRightInsertInt64x2) {
  __uint128_t arg1 = MakeUInt128(0x7332'3356'0348'4653ULL, 0x1873'0293'0266'5964ULL);
  __uint128_t arg2 = MakeUInt128(0x5013'7183'7542'8897ULL, 0x5579'7144'9924'6540ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sri %0.2d, %1.2d, #21")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5013'7399'919a'b01aULL, 0x5579'70c3'9814'9813ULL));
}

TEST(Arm64InsnTest, ShiftRightInsertInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9112'2326'1879'4059ULL, 0x9415'5406'3270'1319ULL);
  __uint128_t arg2 = MakeUInt128(0x1537'6751'1583'0432ULL, 0x0849'8720'9202'8092ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sri %0.8b, %1.8b, #4")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1931'6252'1187'0435ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftRightNarrowI16x8) {
  __uint128_t arg = MakeUInt128(0x9378'5417'8610'9696ULL, 0x9202'5388'6503'4577ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("shrn %0.8b, %1.8h, #2")(arg);
  ASSERT_EQ(res, MakeUInt128(0x80e2'405d'de05'84a5ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, ShiftRightNarrowI16x8Upper) {
  __uint128_t arg1 = MakeUInt128(0x9779'9400'1260'1642ULL, 0x2760'9260'8234'9304ULL);
  __uint128_t arg2 = MakeUInt128(0x3879'1582'9984'8645ULL, 0x9271'7340'5922'5620ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("shrn2 %0.16b, %1.8h, #2")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3879'1582'9984'8645ULL, 0xd898'8dc1'de00'9890ULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftLeftInt16x8) {
  constexpr auto AsmSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srshl %0.8h, %1.8h, %2.8h");
  __uint128_t arg1 = MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'000f'0002'0001ULL, 0xffff'fff1'fff0'ffefULL);
  ASSERT_EQ(AsmSrshl(arg1, arg2), MakeUInt128(0x0000'8000'6664'3332ULL, 0xcccd'ffff'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg1, 0), MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftLeftInt32x4) {
  constexpr auto AsmSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srshl %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'4321ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'ffff'fffcULL, 0xffff'fffc'ffff'ffe9ULL);
  ASSERT_EQ(AsmSrshl(arg1, arg2), MakeUInt128(0x2345'6780'0123'4568ULL, 0xf876'5432'ffff'ff0fULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftLeftInt64x1) {
  constexpr auto AsmSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srshl %d0, %d1, %d2");
  __uint128_t arg = MakeUInt128(0x9276'4579'3106'5792ULL, 0x2955'2498'8727'5846ULL);
  ASSERT_EQ(AsmSrshl(arg, -65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, -64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, -63), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, -1), MakeUInt128(0xc93b'22bc'9883'2bc9ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, 0), MakeUInt128(0x9276'4579'3106'5792ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, 1), MakeUInt128(0x24ec'8af2'620c'af24ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, 63), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, 64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSrshl(arg, 65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftRightAccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9946'0165'2057'7405ULL, 0x2942'3053'6017'8031ULL);
  __uint128_t arg2 = MakeUInt128(0x3960'1880'1378'2542ULL, 0x1927'0947'6733'7191ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("srsra %d0, %d1, #33")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3960'187f'e01b'25f5ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftRightInt64x1) {
  __uint128_t arg = MakeUInt128(0x9323'6857'8558'5581ULL, 0x9555'6042'1562'5088ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("srshr %d0, %d1, #40")(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ff93'2368ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedRoundingShiftRightInt64x2) {
  __uint128_t arg = MakeUInt128(0x8714'8783'9890'8107ULL, 0x4295'3094'1060'5969ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("srshr %0.2d, %1.2d, #36")(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'f871'4878ULL, 0x0000'0000'0429'5309ULL));
}

TEST(Arm64InsnTest, SignedShiftLeftInt16x8) {
  constexpr auto AsmSshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sshl %0.8h, %1.8h, %2.8h");
  __uint128_t arg1 = MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'000f'0002'0001ULL, 0xffff'fff1'fff0'ffefULL);
  ASSERT_EQ(AsmSshl(arg1, arg2), MakeUInt128(0x0000'8000'6664'3332ULL, 0xcccc'ffff'ffff'ffffULL));
  ASSERT_EQ(AsmSshl(arg1, 0), MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL));
}

TEST(Arm64InsnTest, SignedShiftLeftInt32x4) {
  constexpr auto AsmSshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sshl %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'4321ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'ffff'fffcULL, 0xffff'fffc'ffff'ffe9ULL);
  ASSERT_EQ(AsmSshl(arg1, arg2), MakeUInt128(0x2345'6780'0123'4567ULL, 0xf876'5432'ffff'ff0eULL));
}

TEST(Arm64InsnTest, SignedShiftLeftInt64x1) {
  constexpr auto AsmSshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sshl %d0, %d1, %d2");
  __uint128_t arg = MakeUInt128(0x9007'4972'9736'3549ULL, 0x6453'3288'8698'4406ULL);
  ASSERT_EQ(AsmSshl(arg, -65), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, -64), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, -63), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, -1), MakeUInt128(0xc803'a4b9'4b9b'1aa4ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, 0), MakeUInt128(0x9007'4972'9736'3549ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, 1), MakeUInt128(0x200e'92e5'2e6c'6a92ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, 63), MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, 64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmSshl(arg, 65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedShiftLeftLongInt32x2) {
  __uint128_t arg = MakeUInt128(0x9075'4079'2342'4023ULL, 0x0092'5900'7017'3196ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshll %0.2d, %1.2s, #9")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0046'8480'4600ULL, 0xffff'ff20'ea80'f200ULL));
}

TEST(Arm64InsnTest, SignedShiftLeftLongInt32x2By0) {
  __uint128_t arg = MakeUInt128(0x9008'7776'9776'3127ULL, 0x9572'2672'6555'6259ULL);
  // SXTL is an alias for SSHLL for the shift count being zero.
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sxtl %0.2d, %1.2s")(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'9776'3127ULL, 0xffff'ffff'9008'7776ULL));
}

TEST(Arm64InsnTest, SignedShiftLeftLongInt32x2Upper) {
  __uint128_t arg = MakeUInt128(0x9382'4322'2718'8515ULL, 0x9740'5470'2148'2897ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sshll2 %0.2d, %1.4s, #9")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0042'9051'2e00ULL, 0xffff'ff2e'80a8'e000ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftLeftInt16x8) {
  constexpr auto AsmUrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urshl %0.8h, %1.8h, %2.8h");
  __uint128_t arg1 = MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'000f'0002'0001ULL, 0xffff'fff1'fff0'ffefULL);
  ASSERT_EQ(AsmUrshl(arg1, arg2), MakeUInt128(0x0000'8000'6664'3332ULL, 0x4ccd'0001'0001'0000ULL));
  ASSERT_EQ(AsmUrshl(arg1, 0), MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftLeftInt32x4) {
  constexpr auto AsmSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urshl %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'4321ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'ffff'fffcULL, 0xffff'fffc'ffff'ffe9ULL);
  ASSERT_EQ(AsmSrshl(arg1, arg2), MakeUInt128(0x2345'6780'0123'4568ULL, 0x0876'5432'0000'010fULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftLeftInt64x1) {
  constexpr auto AsmUrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urshl %d0, %d1, %d2");
  __uint128_t arg = MakeUInt128(0x9023'4529'2440'7736ULL, 0x5949'5630'5100'7421ULL);
  ASSERT_EQ(AsmUrshl(arg, -65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, -64), MakeUInt128(0x0000'0000'0000'0001ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, -63), MakeUInt128(0x0000'0000'0000'0001ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, -1), MakeUInt128(0x4811'a294'9220'3b9bULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, 0), MakeUInt128(0x9023'4529'2440'7736ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, 1), MakeUInt128(0x2046'8a52'4880'ee6cULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, 63), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, 64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUrshl(arg, 65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftLeftInt64x2) {
  constexpr auto AsmSrshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urshl %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'432fULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0004ULL, 0xffff'ffff'ffff'fffcULL);
  ASSERT_EQ(AsmSrshl(arg1, arg2), MakeUInt128(0x2345'6781'2345'6780ULL, 0x0876'5432'1876'5433ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftRightAccumulateInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x9616'1432'0400'6381ULL, 0x3224'6584'1111'1577ULL);
  __uint128_t arg2 = MakeUInt128(0x7184'7281'4751'9983ULL, 0x5050'4781'2977'1859ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ursra %d0, %d1, #33")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7184'7281'925c'a39cULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftRightInt64x1) {
  __uint128_t arg = MakeUInt128(0x9713'5522'0844'5285ULL, 0x2640'0812'5202'7665ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("urshr %d0, %d1, #33")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'4b89'aa91ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedRoundingShiftRightInt64x2) {
  __uint128_t arg = MakeUInt128(0x6653'3985'7388'8786ULL, 0x6147'6294'4341'4010ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("urshr %0.2d, %1.2d, #34")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'1994'ce61ULL, 0x0000'0000'1851'd8a5ULL));
}

TEST(Arm64InsnTest, UnsignedShiftLeftInt16x8) {
  constexpr auto AsmUshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ushl %0.8h, %1.8h, %2.8h");
  __uint128_t arg1 = MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'000f'0002'0001ULL, 0xffff'fff1'fff0'ffefULL);
  ASSERT_EQ(AsmUshl(arg1, arg2), MakeUInt128(0x0000'8000'6664'3332ULL, 0x4ccc'0001'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg1, 0), MakeUInt128(0x9999'9999'9999'9999ULL, 0x9999'9999'9999'9999ULL));
}

TEST(Arm64InsnTest, UnsignedShiftLeftInt32x4) {
  constexpr auto AsmUshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ushl %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'4321ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'ffff'fffcULL, 0xffff'fffc'ffff'ffe9ULL);
  ASSERT_EQ(AsmUshl(arg1, arg2), MakeUInt128(0x2345'6780'0123'4567ULL, 0x0876'5432'0000'010eULL));
}

TEST(Arm64InsnTest, UnsignedShiftLeftInt64x1) {
  constexpr auto AsmUshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ushl %d0, %d1, %d2");
  __uint128_t arg = MakeUInt128(0x9138'2966'8246'8185ULL, 0x7103'1887'9065'2870ULL);
  ASSERT_EQ(AsmUshl(arg, -65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, -64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, -63), MakeUInt128(0x0000'0000'0000'0001ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, -1), MakeUInt128(0x489c'14b3'4123'40c2ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, 0), MakeUInt128(0x9138'2966'8246'8185ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, 1), MakeUInt128(0x2270'52cd'048d'030aULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, 63), MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, 64), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmUshl(arg, 65), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedShiftLeftInt64x2) {
  constexpr auto AsmUshl = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ushl %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8765'4321'8765'432fULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0004ULL, 0xffff'ffff'ffff'fffcULL);
  ASSERT_EQ(AsmUshl(arg1, arg2), MakeUInt128(0x2345'6781'2345'6780ULL, 0x0876'5432'1876'5432ULL));
}

TEST(Arm64InsnTest, UnsignedShiftLeftLongInt8x8) {
  __uint128_t arg = MakeUInt128(0x2650'6976'2020'1995ULL, 0x5484'1265'0005'3944ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("ushll %0.8h, %1.8b, #4")(arg);
  ASSERT_EQ(res, MakeUInt128(0x200'0200'0190'0950ULL, 0x260'0500'0690'0760ULL));
}

TEST(Arm64InsnTest, VectorShiftRightByScalarAccumulateI32x4) {
  __uint128_t arg1 = MakeUInt128(0x0000'0001'0000'0002ULL, 0x0000'0003'0000'0004ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0080'0000'00c0ULL, 0x0000'0100'0000'0140ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("ssra %0.4s, %1.4s, #6")(arg2, arg1);
  ASSERT_EQ(res, MakeUInt128(0x0000'0003'0000'0005ULL, 0x0000'0007'0000'0009ULL));
}

TEST(Arm64InsnTest, VectorShiftRightByScalarAccumulateU16x8) {
  __uint128_t arg1 = MakeUInt128(0x0001'0002'0003'0004ULL, 0x0005'0006'0007'0008ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'0020'0030'0040ULL, 0x0050'0060'0070'0080ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("usra %0.8h, %1.8h, #4")(arg2, arg1);
  ASSERT_EQ(res, MakeUInt128(0x0002'0004'0006'0008ULL, 0x000a'000c'000e'0010ULL));
}

}  // namespace
