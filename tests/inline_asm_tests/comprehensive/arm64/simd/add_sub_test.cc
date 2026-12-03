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

TEST(Arm64InsnTest, AddAcrossInt16x4) {
  __uint128_t arg = MakeUInt128(0x0001'0002'0003'0004ULL, 0x0ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %h0, %1.4h")(arg);
  // Sum of 1 to 4 is 10 (0xa)
  ASSERT_EQ(res, MakeUInt128(0x000aULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x0001'0002'0003'0004ULL, 0x0005'0006'0007'0008ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %h0, %1.8h")(arg);
  // Sum of 1 to 8 is 36 (0x24)
  ASSERT_EQ(res, MakeUInt128(0x0024ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddAcrossInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0001'0000'0002ULL, 0x0000'0003'0000'0004ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %s0, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'000aULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddAcrossInt8x16) {
  __uint128_t arg = MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %b0, %1.16b")(arg);
  // Sum of 1 to 16 is (16 * 17) / 2 = 136 (0x88)
  ASSERT_EQ(res, MakeUInt128(0x88ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddAcrossInt8x8) {
  __uint128_t arg = MakeUInt128(0x0681'2160'2876'4962ULL, 0x8674'4604'7746'4915ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %b0, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x51ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddHighNarrowInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x2296'6171'1963'7792ULL, 0x1337'5751'1495'9501ULL);
  __uint128_t arg2 = MakeUInt128(0x0941'2147'2213'1794ULL, 0x7647'7726'2241'4254ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addhn %0.8b, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x89ce'36d7'2b82'3b8fULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddHighNarrowUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x6561'8093'7734'4403ULL, 0x0707'4692'1120'1913ULL);
  __uint128_t arg2 = MakeUInt128(0x6095'7527'0695'7220ULL, 0x9175'6711'6722'9109ULL);
  __uint128_t arg3 = MakeUInt128(0x5797'8771'8556'0845ULL, 0x5296'5412'6654'0853ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("addhn2 %0.16b, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5797'8771'8556'0845ULL, 0x98ad'78aa'c5f5'7db6ULL));
}

TEST(Arm64InsnTest, AddInt32x2) {
  __uint128_t op1 = MakeUInt128(0x8000'0003'8000'0001ULL, 0x8000'0007'8000'0005ULL);
  __uint128_t op2 = MakeUInt128(0x8000'0004'8000'0002ULL, 0x8000'0008'8000'0006ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("add %0.2s, %1.2s, %2.2s")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0007'0000'0003ULL, 0));
}

TEST(Arm64InsnTest, AddInt32x4) {
  // The "add" below adds two vectors, each with four 32-bit elements.  We set the sign
  // bit for each element to verify that the carry does not affect any lane.
  __uint128_t op1 = MakeUInt128(0x8000'0003'8000'0001ULL, 0x8000'0007'8000'0005ULL);
  __uint128_t op2 = MakeUInt128(0x8000'0004'8000'0002ULL, 0x8000'0008'8000'0006ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("add %0.4s, %1.4s, %2.4s")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0007'0000'0003ULL, 0x0000'000f'0000'000bULL));
}

TEST(Arm64InsnTest, AddInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x0080'0000'0000'0003ULL, 0xdead'beef'0123'4567ULL);
  __uint128_t arg2 = MakeUInt128(0x0080'0000'0000'0005ULL, 0x0123'dead'beef'4567ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("add %d0, %d1, %d2")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0100'0000'0000'0008ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AddInt64x2) {
  __uint128_t op1 = MakeUInt128(0x8000'0003'8000'0001ULL, 0x8000'0007'8000'0005ULL);
  __uint128_t op2 = MakeUInt128(0x8000'0004'8000'0002ULL, 0x8000'0008'8000'0006ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("add %0.2d, %1.2d, %2.2d")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0008'0000'0003ULL, 0x0000'0010'0000'000bULL));
}

TEST(Arm64InsnTest, PairwiseAddInt64x2) {
  __uint128_t op1 = MakeUInt128(1ULL, 2ULL);
  __uint128_t op2 = MakeUInt128(3ULL, 4ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.2d, %1.2d, %2.2d")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(3ULL, 7ULL));
}

TEST(Arm64InsnTest, PairwiseAddInt8x16) {
  __uint128_t op1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t op2 = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0xeda9'6521'dd99'5511ULL, 0x1d19'1511'0d09'0501ULL));
}

TEST(Arm64InsnTest, PairwiseAddInt8x8) {
  __uint128_t op1 = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  __uint128_t op2 = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0d09'0501'dd99'5511ULL, 0));
}

TEST(Arm64InsnTest, ScalarPairwiseAddInt8x2) {
  __uint128_t arg = MakeUInt128(0x6257'5916'3330'3910ULL, 0x7225'3837'4218'2140ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addp %d0, %1.2d")(arg);
  ASSERT_EQ(res, MakeUInt128(0xd47c'914d'7548'5a50ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedAddAccumulateLongPairwiseInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x1991'6463'8414'2707ULL, 0x7988'7088'7422'9277ULL);
  __uint128_t arg2 = MakeUInt128(0x7217'8260'3050'0994ULL, 0x5108'2478'3572'9056ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sadalp %0.4s, %1.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7218'0054'304f'b4afULL, 0x5109'0e88'3572'96efULL));
}

TEST(Arm64InsnTest, SignedAddAccumulateLongPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x1991'6463'8414'2707ULL, 0x7988'7088'7422'9277ULL);
  __uint128_t arg2 = MakeUInt128(0x7217'8260'3050'0994ULL, 0x5108'2478'3572'9056ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("sadalp %0.8h, %1.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x71c1'8327'2fe8'09c2ULL, 0x5109'2470'3608'905fULL));
}

TEST(Arm64InsnTest, SignedAddLong) {
  __uint128_t arg1 = MakeUInt128(0x3478'0745'8506'7606ULL, 0x3048'2294'0965'3041ULL);
  __uint128_t arg2 = MakeUInt128(0x1183'0667'1081'8930ULL, 0x3110'8871'7281'6751ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'9587'ffff'ff36ULL, 0x0000'45fb'0000'0dacULL));
}

TEST(Arm64InsnTest, SignedAddLongAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x9699'5573'7727'3756ULL, 0x6761'5527'1139'2258ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlv %s0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0001'8aa2ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedAddLongPairwiseInt16x4) {
  __uint128_t arg = MakeUInt128(0x6164'4110'9625'6633ULL, 0x7305'4092'1951'9675ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlp %0.2s, %1.4h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'a274'ffff'fc58ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedAddLongPairwiseInt16x8) {
  __uint128_t arg = MakeUInt128(0x6164'4110'9625'6633ULL, 0x7305'4092'1951'9675ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlp %0.4s, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0xa274'ffff'fc58ULL, 0xb397'ffff'afc6ULL));
}

TEST(Arm64InsnTest, SignedAddLongPairwiseInt8x16) {
  __uint128_t arg = MakeUInt128(0x6164'4110'9625'6633ULL, 0x7305'4092'1951'9675ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlp %0.8h, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x00c5'0051'ffbb'0099ULL, 0x0078'ffd2'006a'000bULL));
}

TEST(Arm64InsnTest, SignedAddLongPairwiseInt8x8) {
  __uint128_t arg = MakeUInt128(0x6164'4110'9625'6633ULL, 0x7305'4092'1951'9675ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlp %0.4h, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x00c5'0051'ffbb'0099ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedAddLongUpper) {
  __uint128_t arg1 = MakeUInt128(0x3160'6831'5867'9946ULL, 0x0165'2057'7405'2942ULL);
  __uint128_t arg2 = MakeUInt128(0x3053'6017'8031'3357ULL, 0x2632'6705'4790'3384ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'bb95'0000'5cc6ULL, 0x0000'2797'0000'875cULL));
}

TEST(Arm64InsnTest, SignedAddWide16x4) {
  __uint128_t arg1 = MakeUInt128(0x7844'5981'8313'4112ULL, 0x9001'9992'0598'1352ULL);
  __uint128_t arg2 = MakeUInt128(0x2051'1733'6585'6407ULL, 0x8264'8494'2764'4113ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddw %0.4s, %1.4s, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7844'bf06'8313'a519ULL, 0x9001'b9e3'0598'2a85ULL));
}

TEST(Arm64InsnTest, SignedAddWide32x2) {
  __uint128_t arg1 = MakeUInt128(0x7844'5981'8313'4112ULL, 0x9001'9992'0598'1352ULL);
  __uint128_t arg2 = MakeUInt128(0x2051'1733'6585'6407ULL, 0x8264'8494'2764'4113ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddw %0.2d, %1.2d, %2.2s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7844'5981'e898'a519ULL, 0x9001'9992'25e9'2a85ULL));
}

TEST(Arm64InsnTest, SignedAddWide8x8) {
  __uint128_t arg1 = MakeUInt128(0x7844'5981'8313'4112ULL, 0x9001'9992'0598'1352ULL);
  __uint128_t arg2 = MakeUInt128(0x2051'1733'6585'6407ULL, 0x8264'8494'2764'4113ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddw %0.8h, %1.8h, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x78a9'5906'8377'4119ULL, 0x9021'99e3'05af'1385ULL));
}

TEST(Arm64InsnTest, SignedAddWideUpper) {
  __uint128_t arg1 = MakeUInt128(0x3407'0922'3343'6577ULL, 0x9160'1280'9317'9401ULL);
  __uint128_t arg2 = MakeUInt128(0x7185'9859'9933'8492ULL, 0x3549'5640'0570'9955ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("saddw2 %0.4s, %1.4s, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3407'0e92'3342'feccULL, 0x9160'47c9'9317'ea41ULL));
}

TEST(Arm64InsnTest, SignedHalvingAddInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x1021'9447'1971'3869ULL, 0x2560'8416'2451'1239ULL);
  __uint128_t arg2 = MakeUInt128(0x8062'0113'1845'4124ULL, 0x4782'0501'1079'8760ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xc841'caad'18db'3cc6ULL, 0x3671'c48b'1a65'ccccULL));
}

TEST(Arm64InsnTest, SignedHalvingSubInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9041'2108'7303'2402ULL, 0x0106'8534'1947'2304ULL);
  __uint128_t arg2 = MakeUInt128(0x7666'6721'7498'6986ULL, 0x8547'0767'8120'5124ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shsub %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8ced'dcf3'ff35'dd3eULL, 0x3ddf'bee6'4c13'e8f0ULL));
}

TEST(Arm64InsnTest, SignedSubLong) {
  __uint128_t arg1 = MakeUInt128(0x8566'7462'6087'9482ULL, 0x0186'4748'7672'7272ULL);
  __uint128_t arg2 = MakeUInt128(0x2206'2676'4653'3809ULL, 0x9801'9668'8368'0994ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ssubl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'1a34'ffff'5c79ULL, 0xffff'6360'0000'4decULL));
}

TEST(Arm64InsnTest, SignedSubLongUpper) {
  __uint128_t arg1 = MakeUInt128(0x3011'3317'5330'5329ULL, 0x8020'1668'8817'4813ULL);
  __uint128_t arg2 = MakeUInt128(0x4298'8681'5855'7781ULL, 0x0343'2317'5306'4784ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ssubl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'3511'0000'008fULL, 0xffff'7cdd'ffff'f351ULL));
}

TEST(Arm64InsnTest, SignedSubWide) {
  __uint128_t arg1 = MakeUInt128(0x2302'8470'0731'2065ULL, 0x8032'6264'1711'6165ULL);
  __uint128_t arg2 = MakeUInt128(0x9576'1327'2351'5666ULL, 0x6253'6672'7189'9853ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ssubw %0.4s, %1.4s, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2302'611f'0730'c9ffULL, 0x8032'ccee'1711'4e3eULL));
}

TEST(Arm64InsnTest, SignedSubWideUpper) {
  __uint128_t arg1 = MakeUInt128(0x4510'8247'8357'2905ULL, 0x6919'8855'5467'8860ULL);
  __uint128_t arg2 = MakeUInt128(0x7946'2805'3712'2704ULL, 0x2466'5431'9214'5281ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("ssubw2 %0.4s, %1.4s, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4510'f033'8356'd684ULL, 0x6919'63ef'5467'342fULL));
}

TEST(Arm64InsnTest, SubHighNarrowInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x4978'1893'1297'8482ULL, 0x1682'9989'4872'2658ULL);
  __uint128_t arg2 = MakeUInt128(0x1210'8357'9151'3698ULL, 0x8209'1444'2100'6751ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("subhn %0.8b, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9485'27bf'3795'814dULL, 0x0ULL));
}

TEST(Arm64InsnTest, SubHighNarrowUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x5324'9441'6680'3962ULL, 0x6579'7877'1855'6084ULL);
  __uint128_t arg2 = MakeUInt128(0x1066'5879'6998'1635ULL, 0x7473'6384'0525'7145ULL);
  __uint128_t arg3 = MakeUInt128(0x3142'9809'1906'5925ULL, 0x0937'2216'9646'1515ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("subhn2 %0.16b, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x3142'9809'1906'5925ULL, 0xf114'13ef'423b'fc23ULL));
}

TEST(Arm64InsnTest, SubInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x8888'7777'6666'5555ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x1111'2222'3333'4444ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7777'5555'3333'1111ULL, 0));
}

TEST(Arm64InsnTest, SubInt32x2) {
  __uint128_t op1 = MakeUInt128(0x0000'0000'0000'0005ULL, 0x0000'0000'0000'0c45ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0000'0000'0003ULL, 0x0000'0000'0000'0c45ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %0.2s, %1.2s, %2.2s")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0000'0000'0002ULL, 0x0'0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SubInt32x4) {
  __uint128_t op1 = MakeUInt128(0x0000'000a'0000'0005ULL, 0x0000'000c'0000'0c45ULL);
  __uint128_t op2 = MakeUInt128(0x0000'0005'0000'0003ULL, 0x0000'0002'0000'0c45ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %0.4s, %1.4s, %2.4s")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0005'0000'0002ULL, 0x0'0000'000a'0000'0000ULL));
}

TEST(Arm64InsnTest, SubInt64x1) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'0000'0002ULL, 0x0011'2233'4455'6677ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0003ULL, 0x0123'4567'89ab'cdefULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %d0, %d1, %d2")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0ULL));
}

TEST(Arm64InsnTest, SubInt64x2) {
  constexpr auto AsmSub = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sub %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeUInt128(0x6873'1159'5628'6388ULL, 0x2353'7875'9375'1957ULL);
  __uint128_t arg2 = MakeUInt128(0x7818'5778'0532'1712ULL, 0x2680'6613'0019'2787ULL);
  __uint128_t res = AsmSub(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xf05a'b9e1'50f6'4c76ULL, 0xfcd3'1262'935b'f1d0ULL));
}

TEST(Arm64InsnTest, UnsignedAddAccumulateLongPairwiseInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x10ULL, 0x20ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0004'0000'0003ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("uadalp %0.2d, %1.4s")(arg2, arg1);
  ASSERT_EQ(res, MakeUInt128(0x13ULL, 0x27ULL));
}

TEST(Arm64InsnTest, UnsignedAddAccumulateLongPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x9348'1546'9163'1162ULL, 0x4928'8735'7471'8824ULL);
  __uint128_t arg2 = MakeUInt128(0x5207'6657'3882'5139ULL, 0x6391'6357'6723'1510ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("uadalp %0.8h, %1.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x52e2'66b2'3976'51acULL, 0x6402'6413'6808'15bcULL));
}

TEST(Arm64InsnTest, UnsignedAddLong) {
  __uint128_t arg1 = MakeUInt128(0x3126'0595'0577'7727ULL, 0x5424'7124'1648'3128ULL);
  __uint128_t arg2 = MakeUInt128(0x3298'2072'3617'5057ULL, 0x4673'8701'2820'9575ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'3b8e'0000'c77eULL, 0x0000'63be'0000'2607ULL));
}

TEST(Arm64InsnTest, UnsignedAddLongAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x7986'3965'2296'1312ULL, 0x8017'8267'9717'2898ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uaddlv %s0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0002'aac0ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedAddLongPairwiseInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0004'0000'0003ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uaddlp %0.2d, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(3ULL, 7ULL));
}

TEST(Arm64InsnTest, UnsignedAddLongPairwiseInt8x16) {
  __uint128_t arg = MakeUInt128(0x1483'2873'4808'9574ULL, 0x7777'5278'3442'2109ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uaddlp %0.8h, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0097'009b'0050'0109ULL, 0x00ee'00ca'0076'002aULL));
}

TEST(Arm64InsnTest, UnsignedAddLongUpper) {
  __uint128_t arg1 = MakeUInt128(0x3384'6984'9977'8726ULL, 0x7065'5519'1854'4686ULL);
  __uint128_t arg2 = MakeUInt128(0x9846'9478'4957'3462ULL, 0x2606'2942'1962'4557ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'31b6'0000'8bddULL, 0x0000'966b'0000'7e5bULL));
}

TEST(Arm64InsnTest, UnsignedAddWide16x4) {
  __uint128_t arg1 = MakeUInt128(0x5870'7859'5129'8344ULL, 0x1729'5351'9537'8855ULL);
  __uint128_t arg2 = MakeUInt128(0x3457'3742'6085'9029ULL, 0x0817'6515'5780'3905ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddw %0.4s, %1.4s, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5870'd8de'512a'136dULL, 0x1729'87a8'9537'bf97ULL));
}

TEST(Arm64InsnTest, UnsignedAddWide32x2) {
  __uint128_t arg1 = MakeUInt128(0x5870'7859'5129'8344ULL, 0x1729'5351'9537'8855ULL);
  __uint128_t arg2 = MakeUInt128(0x3457'3742'6085'9029ULL, 0x0817'6515'5780'3905ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddw %0.2d, %1.2d, %2.2s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5870'7859'b1af'136dULL, 0x1729'5351'c98e'bf97ULL));
}

TEST(Arm64InsnTest, UnsignedAddWide8x8) {
  __uint128_t arg1 = MakeUInt128(0x5870'7859'5129'8344ULL, 0x1729'5351'9537'8855ULL);
  __uint128_t arg2 = MakeUInt128(0x3457'3742'6085'9029ULL, 0x0817'6515'5780'3905ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddw %0.8h, %1.8h, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x58d0'78de'51b9'836dULL, 0x175d'53a8'956e'8897ULL));
}

TEST(Arm64InsnTest, UnsignedAddWideUpper) {
  __uint128_t arg1 = MakeUInt128(0x7516'4932'7095'0493ULL, 0x4639'3824'3222'7188ULL);
  __uint128_t arg2 = MakeUInt128(0x5159'7405'4702'1482ULL, 0x8971'1177'7923'7612ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uaddw2 %0.4s, %1.4s, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7516'c255'7095'7aa5ULL, 0x4639'c195'3222'82ffULL));
}

TEST(Arm64InsnTest, UnsignedHalvingAddInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x4775'3798'5379'9732ULL, 0x2344'5612'2785'8432ULL);
  __uint128_t arg2 = MakeUInt128(0x9684'6647'5133'3657ULL, 0x3692'3872'0146'4723ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uhadd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x6efc'4eef'5256'66c4ULL, 0x2ceb'4742'1465'65aaULL));
}

TEST(Arm64InsnTest, UnsignedHalvingSubInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9926'8843'4959'2876ULL, 0x1240'0755'8756'9464ULL);
  __uint128_t arg2 = MakeUInt128(0x1370'5625'1400'1179ULL, 0x7133'1662'0715'3715ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uhsub %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x42db'190f'1aac'0b7eULL, 0xd086'f879'4020'2ea7ULL));
}

TEST(Arm64InsnTest, UnsignedSubLong) {
  __uint128_t arg1 = MakeUInt128(0x4378'1119'8855'6318ULL, 0x7777'9253'7201'1667ULL);
  __uint128_t arg2 = MakeUInt128(0x1853'9541'8359'8443ULL, 0x8305'2037'6281'9440ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("usubl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'04fc'ffff'ded5ULL, 0x0000'2b25'ffff'7bd8ULL));
}

TEST(Arm64InsnTest, UnsignedSubLongUpper) {
  __uint128_t arg1 = MakeUInt128(0x5228'7174'4026'6638ULL, 0x9148'8171'7308'6436ULL);
  __uint128_t arg2 = MakeUInt128(0x1113'8906'9420'2790ULL, 0x8814'3119'4487'9941ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("usubl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'2e81'ffff'caf5ULL, 0x0000'0934'0000'5058ULL));
}

TEST(Arm64InsnTest, UnsignedSubWide) {
  __uint128_t arg1 = MakeUInt128(0x0625'2479'7219'9786ULL, 0x6854'2798'9779'9233ULL);
  __uint128_t arg2 = MakeUInt128(0x9579'0575'8189'0622ULL, 0x5254'7358'2205'2364ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("usubw %0.4s, %1.4s, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0624'a2f0'7219'9164ULL, 0x6853'921f'9779'8cbeULL));
}

TEST(Arm64InsnTest, UnsignedSubWideUpper) {
  __uint128_t arg1 = MakeUInt128(0x8242'3921'9269'5062ULL, 0x0831'8381'4546'9839ULL);
  __uint128_t arg2 = MakeUInt128(0x2366'4613'6398'9101ULL, 0x2102'1770'9597'6704ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("usubw2 %0.4s, %1.4s, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8241'a38a'9268'e95eULL, 0x0831'627f'4546'80c9ULL));
}

}  // namespace
