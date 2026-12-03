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

TEST(Arm64InsnTest, AndInt8x16) {
  __uint128_t op1 = MakeUInt128(0x7781'8577'8053'2171ULL, 0x2268'0661'3001'9278ULL);
  __uint128_t op2 = MakeUInt128(0x0498'8627'2327'9178ULL, 0x6085'7843'8382'7967ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("and %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0480'8427'0003'0170ULL, 0x2000'0041'0000'1060ULL));
}

TEST(Arm64InsnTest, AndInt8x8) {
  __uint128_t op1 = MakeUInt128(0x7781'8577'8053'2171ULL, 0x2268'0661'3001'9278ULL);
  __uint128_t op2 = MakeUInt128(0x0498'8627'2327'9178ULL, 0x6085'7843'8382'7967ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("and %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0480'8427'0003'0170ULL, 0));
}

TEST(Arm64InsnTest, AndNotInt16x4Imm) {
  __uint128_t res = MakeUInt128(0x9690'3149'5019'1085ULL, 0x7598'4423'9198'6291ULL);
  constexpr auto Bic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.4h, #0x3");
  ASSERT_EQ(Bic(res), MakeUInt128(0x9690'3148'5018'1084ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, AndNotInt16x4ImmShiftedBy8) {
  __uint128_t res = MakeUInt128(0x8354'0567'0403'8674ULL, 0x3513'6222'2477'1589ULL);
  constexpr auto Bic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.4h, #0xa8, lsl #8");
  ASSERT_EQ(Bic(res), MakeUInt128(0x0354'0567'0403'0674ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, AndNotInt32x2ImmShiftedBy16) {
  __uint128_t res = MakeUInt128(0x2947'8672'4229'2465ULL, 0x4366'8009'8067'6928ULL);
  constexpr auto Bic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.2s, #0x22, lsl #16");
  ASSERT_EQ(Bic(res), MakeUInt128(0x2945'8672'4209'2465ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, AndNotInt32x2ImmShiftedBy24) {
  __uint128_t res = MakeUInt128(0x0706'9779'4223'6250ULL, 0x8221'6889'5738'3798ULL);
  constexpr auto Bic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.2s, #0x83, lsl #24");
  ASSERT_EQ(Bic(res), MakeUInt128(0x0406'9779'4023'6250ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, AndNotInt32x2ImmShiftedBy8) {
  __uint128_t res = MakeUInt128(0x1842'6312'9860'8099ULL, 0x8886'8741'3260'4721ULL);
  constexpr auto Bic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.2s, #0xd3, lsl #8");
  ASSERT_EQ(Bic(res), MakeUInt128(0x1842'2012'9860'0099ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, AndNotInt8x16) {
  __uint128_t op1 = MakeUInt128(0x0313'7838'7528'8658ULL, 0x7533'2083'8142'0617ULL);
  __uint128_t op2 = MakeUInt128(0x2327'9178'6085'7843ULL, 0x8382'7967'9766'8145ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("bic %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0010'6800'1528'8618ULL, 0x7431'0080'0000'0612ULL));
}

TEST(Arm64InsnTest, AndNotInt8x8) {
  __uint128_t op1 = MakeUInt128(0x4861'0454'3266'4821ULL, 0x2590'3600'1133'0530ULL);
  __uint128_t op2 = MakeUInt128(0x5420'1995'6112'1290ULL, 0x8572'4245'4150'6959ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("bic %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0841'0440'1264'4821ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, BicVector4SImm) {
  __uint128_t initial = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL);
  constexpr auto kBic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.4s, #0x12, lsl #8");
  EXPECT_EQ(kBic(initial), MakeUInt128(0xffff'edff'ffff'edffULL, 0xffff'edff'ffff'edffULL));
}

TEST(Arm64InsnTest, BicVector8HImm) {
  __uint128_t initial = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL);
  constexpr auto kBic = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("bic %0.8h, #0x12, lsl #8");
  EXPECT_EQ(kBic(initial), MakeUInt128(0xedff'edff'edff'edffULL, 0xedff'edff'edff'edffULL));
}

TEST(Arm64InsnTest, BitfieldLeftInsertion) {
  uint64_t arg = 0x3895'2286'8478'abcdULL;
  uint64_t res = 0x1101'0446'8232'5271ULL;
  constexpr auto Bfm = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %x0, %x1, #40, #15");
  ASSERT_EQ(Bfm(arg, res), 0x1101'04ab'cd32'5271ULL);
}

TEST(Arm64InsnTest, NotI8x8) {
  __uint128_t arg = MakeUInt128(0x6205'6476'9312'5705ULL, 0x8635'6620'1855'8100ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("not %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x9dfa'9b89'6ced'a8faULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, OrInt16x4Imm) {
  __uint128_t res = MakeUInt128(0x0841'2848'8626'9456ULL, 0x0424'1965'2850'2221ULL);
  constexpr auto Orr = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.4h, #0x5");
  ASSERT_EQ(Orr(res), MakeUInt128(0x0845'284d'8627'9457ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, OrInt8x16) {
  __uint128_t op1 = MakeUInt128(0x00ff'aa55'0011'2244ULL, 0x1248'1248'1248'1248ULL);
  __uint128_t op2 = MakeUInt128(0x4422'1100'ffaa'5500ULL, 0x1122'4488'1122'4488ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orr %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x44ff'bb55'ffbb'7744ULL, 0x136a'56c8'136a'56c8ULL));
}

TEST(Arm64InsnTest, OrInt8x8) {
  __uint128_t op1 = MakeUInt128(0x00ff'aa55'0011'2244ULL, 0x1248'1248'1248'1248ULL);
  __uint128_t op2 = MakeUInt128(0x4422'1100'ffaa'5500ULL, 0x1122'4488'1122'4488ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orr %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x44ff'bb55'ffbb'7744ULL, 0));
}

TEST(Arm64InsnTest, OrNotInt8x16) {
  __uint128_t op1 = MakeUInt128(0x5428'5844'4795'2658ULL, 0x6782'1051'1413'5473ULL);
  __uint128_t op2 = MakeUInt128(0x3558'7640'2474'9647ULL, 0x3263'9141'9927'2604ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orn %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0xdeaf'd9ff'df9f'6ff8ULL, 0xef9e'7eff'76db'ddfbULL));
}

TEST(Arm64InsnTest, OrNotInt8x8) {
  __uint128_t op1 = MakeUInt128(0x3279'1786'0857'8438ULL, 0x3827'9679'7668'1454ULL);
  __uint128_t op2 = MakeUInt128(0x6838'6894'2774'1559ULL, 0x9185'5925'2459'5395ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("orn %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0xb7ff'97ef'd8df'eebeULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, RbitInt8x8) {
  __uint128_t arg = MakeUInt128(0x4713'2962'1073'4043ULL, 0x7518'9573'5961'4589ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rbit %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0xe2c8'9446'08ce'02c2ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedBitfieldMoveNoShift) {
  uint64_t arg = 0x3952'2473'7190'7021ULL;
  constexpr auto Ubfm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfm %x0, %x1, #0, #63");
  ASSERT_EQ(Ubfm(arg), 0x3952'2473'7190'7021ULL);
}

TEST(Arm64InsnTest, XorInt8x16) {
  __uint128_t op1 = MakeUInt128(0x1050'7922'7968'9258ULL, 0x9235'4201'9956'1121ULL);
  __uint128_t op2 = MakeUInt128(0x8239'8645'6596'1163ULL, 0x5488'6230'5774'5649ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("eor %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x9269'ff67'1cfe'833bULL, 0xc6bd'2031'ce22'4768ULL));
}

TEST(Arm64InsnTest, XorInt8x8) {
  __uint128_t op1 = MakeUInt128(0x1050'7922'7968'9258ULL, 0x9235'4201'9956'1121ULL);
  __uint128_t op2 = MakeUInt128(0x8239'8645'6596'1163ULL, 0x5488'6230'5774'5649ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("eor %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x9269'ff67'1cfe'833bULL, 0));
}

}  // namespace
