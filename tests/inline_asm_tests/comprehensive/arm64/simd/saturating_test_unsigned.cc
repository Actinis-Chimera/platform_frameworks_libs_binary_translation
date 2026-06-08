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

TEST(Arm64InsnTest, UnsignedSaturatingAccumulateOfSignedValueInt32x1) {
  constexpr auto AsmUsqadd = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("usqadd %s0, %s2");

  __uint128_t arg1 = MakeUInt128(0x9052'5232'4234'8615ULL, 0x3152'0976'9384'6104ULL);
  __uint128_t arg2 = MakeUInt128(0x2582'8497'1496'3475ULL, 0x3418'3756'2003'0149ULL);
  auto [res1, fpsr1] = AsmUsqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'56ca'ba8aULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9887'1253'8780'1719ULL, 0x6071'8164'0781'2484ULL);
  __uint128_t arg4 = MakeUInt128(0x7847'2579'1240'7824ULL, 0x5443'6168'2345'2395ULL);
  auto [res2, fpsr2] = AsmUsqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg5 = MakeUInt128(0x9708'5839'7076'1645ULL, 0x8229'6303'2442'4328ULL);
  __uint128_t arg6 = MakeUInt128(0x2377'3745'9517'0285ULL, 0x6069'8067'8895'2176ULL);
  auto [res3, fpsr3] = AsmUsqadd(arg5, arg6);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, UnsignedSaturatingAccumulateOfSignedValueInt32x4) {
  constexpr auto AsmUsqadd = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("usqadd %0.4s, %2.4s");

  __uint128_t arg1 = MakeUInt128(0x4129'1370'7498'2305ULL, 0x7592'9091'6629'3919ULL);
  __uint128_t arg2 = MakeUInt128(0x5014'7211'5758'6067ULL, 0x2700'9254'7718'0257ULL);
  auto [res1, fpsr1] = AsmUsqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x913d'8581'cbf0'836cULL, 0x9c93'22e5'dd41'3b70ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7816'4228'2882'3274ULL, 0x6866'1065'9273'2197ULL);
  __uint128_t arg4 = MakeUInt128(0x9071'6238'4642'1534ULL, 0x8985'2476'2167'8905ULL);
  auto [res2, fpsr2] = AsmUsqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'6ec4'47a8ULL, 0xf1eb'34db'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingAddInt32x4) {
  constexpr auto AsmUqadd = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqadd %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeUInt128(0x9737'4257'0073'5921ULL, 0x0031'5415'0893'6793ULL);
  __uint128_t arg2 = MakeUInt128(0x0081'6998'0536'5202ULL, 0x7600'7277'4967'4584ULL);
  auto [res1, fpsr1] = AsmUqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x97b8'abef'05a9'ab23ULL, 0x7631'c68c'51fa'ad17ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9727'8564'7198'3963ULL, 0x0878'1543'2211'6691ULL);
  __uint128_t arg4 = MakeUInt128(0x8654'5222'6812'6887ULL, 0x2684'4596'8442'4161ULL);
  auto [res2, fpsr2] = AsmUqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'd9aa'a1eaULL, 0x2efc'5ad9'a653'a7f2ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingAddInt64x1) {
  constexpr auto AsmUqadd = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqadd %d0, %d2, %d3");

  __uint128_t arg1 = MakeUInt128(0x0606'8851'3723'4627ULL, 0x0799'7327'2331'3469ULL);
  __uint128_t arg2 = MakeUInt128(0x3971'4562'8554'2615ULL, 0x4676'5063'2465'6766ULL);
  auto [res1, fpsr1] = AsmUqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x3f77'cdb3'bc77'6c3cULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9534'9570'1860'0154ULL, 0x1262'3962'2864'1389ULL);
  __uint128_t arg4 = MakeUInt128(0x7796'7333'2907'0567ULL, 0x3769'6215'6498'1845ULL);
  auto [res2, fpsr2] = AsmUqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingAddInt8x1) {
  constexpr auto AsmUqadd = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqadd %b0, %b2, %b3");

  __uint128_t arg1 = MakeUInt128(0x6017'1742'2996'0273ULL, 0x5310'2768'7194'4944ULL);
  __uint128_t arg2 = MakeUInt128(0x4917'9397'8514'4631ULL, 0x5973'1443'5351'8504ULL);
  auto [res1, fpsr1] = AsmUqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'00a4ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x3306'2636'9562'6490ULL, 0x9108'2762'7115'9038ULL);
  __uint128_t arg4 = MakeUInt128(0x5699'5051'2465'2999ULL, 0x6062'8554'4383'8330ULL);
  auto [res2, fpsr2] = AsmUqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'00ffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingExtractNarrow2Int64x2ToInt32x4) {
  constexpr auto AsmUqxtn2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("uqxtn2 %0.4s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x6121'8656'1967'3378ULL, 0x6236'2561'2521'6320ULL);
  auto [res1, fpsr1] = AsmUqxtn2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x6121'8656'1967'3378ULL, 0xffff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'fecd'ba98LL);
  __uint128_t arg4 = MakeUInt128(0x6121'8656'1967'3378ULL, 0x6236'2561'2521'6320ULL);
  auto [res2, fpsr2] = AsmUqxtn2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x6121'8656'1967'3378ULL, 0xfecd'ba98'0123'4567ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingExtractNarrowInt64x1ToInt32x1) {
  constexpr auto AsmUqxtn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqxtn %s0, %d2");

  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x0ULL);
  auto [res1, fpsr1] = AsmUqxtn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'8765'4321ULL, 0x0ULL);
  auto [res2, fpsr2] = AsmUqxtn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'8765'4321ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingExtractNarrowInt64x2ToInt32x2) {
  constexpr auto AsmUqstn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqxtn %0.2s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmUqstn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'fecd'ba98LL);
  auto [res2, fpsr2] = AsmUqstn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xfecd'ba98'0123'4567ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingRoundingShiftLeftInt16x8) {
  constexpr auto AsmUqrshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqrshl %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = MakeUInt128(0x0000'0000'0000'0099ULL, 0x9999'0999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0011'0010'000f'0001ULL, 0xffff'fff1'fff0'ffefULL);
  auto [res1, fpsr1] = AsmUqrshl(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0132ULL, 0x4ccd'0000'0001'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0099'0099'0099'0099ULL, 0x0099'0099'0099'0099ULL);
  auto [res2, fpsr2] = AsmUqrshl(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'ffff'0132ULL, 0x004d'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingRoundingShiftLeftInt32x1) {
  constexpr auto AsmUqrshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqrshl %s0, %s2, %s3");

  __uint128_t res;
  uint32_t fpsr;

  __uint128_t arg = MakeUInt128(0x9984'1248'4826'2367ULL, 0x3771'4672'2606'1633ULL);
  std::tie(res, fpsr) = AsmUqrshl(arg, -33);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, -32);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, -31);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0001ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, -1);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'2413'11b4ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, 0);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'4826'2367ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, 1);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'904c'46ceULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, 31);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, 32);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqrshl(arg, 33);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);
}

TEST(Arm64InsnTest, UnsignedSaturatingRoundingShiftRightNarrowInt16x1) {
  constexpr auto AsmUqrshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqrshrn %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x9614'2365'8595'0920ULL, 0x9083'0733'2335'6034ULL);
  auto [res1, fpsr1] = AsmUqrshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0092ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x8465'3187'3029'9026ULL, 0x6596'4501'3718'3754ULL);
  auto [res2, fpsr2] = AsmUqrshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'00ffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingRoundingShiftRightNarrowInt16x8) {
  constexpr auto AsmUqrshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqrshrn %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0301'0676'0386'0240ULL, 0x0011'0304'0247'0073ULL);
  auto [res1, fpsr1] = AsmUqrshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0130'2407'3067'3824ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x5085'0828'7246'2713ULL, 0x4946'3685'0181'5469ULL);
  auto [res2, fpsr2] = AsmUqrshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xffff'18ff'ff83'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingRoundingShiftRightNarrowInt16x8Upper) {
  constexpr auto AsmUqrshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("uqrshrn2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0388'0990'0573'0661ULL, 0x0237'0223'0478'0112ULL);
  __uint128_t arg2 = MakeUInt128(0x0392'2691'1027'7722ULL, 0x6102'5441'4922'1576ULL);
  auto [res1, fpsr1] = AsmUqrshrn(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0392'2691'1027'7722ULL, 0x2322'4811'3999'5766ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9254'0696'1760'0504ULL, 0x7974'9280'6072'1268ULL);
  __uint128_t arg4 = MakeUInt128(0x8414'6957'2639'7884ULL, 0x2560'0845'3121'4065ULL);
  auto [res2, fpsr2] = AsmUqrshrn(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8414'6957'2639'7884ULL, 0xffff'ffff'ff69'ff50ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftLeftByRegisterImmInt16x8) {
  constexpr auto AsmUqshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqshl %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = 0U;
  __uint128_t arg2 = MakeUInt128(0xffdf'ffe0'ffe1'ffffULL, 0x0001'001f'0020'0021ULL);
  auto [res1, fpsr1] = AsmUqshl(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7777'7777'7777'7777ULL, 0x7777'7777'7777'7777ULL);
  auto [res2, fpsr2] = AsmUqshl(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'3bbbULL, 0xeeee'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftLeftByRegisterImmInt32x1) {
  constexpr auto AsmUqshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqshl %s0, %s2, %s3");

  __uint128_t res;
  uint32_t fpsr;
  __uint128_t arg1 = MakeUInt128(0x9714'9785'0741'4585ULL, 0x3085'7813'3915'6270ULL);

  std::tie(res, fpsr) = AsmUqshl(arg1, -33);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, -32);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, -31);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, -1);
  ASSERT_EQ(res, MakeUInt128(0x03a0'a2c2ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, 0);
  ASSERT_EQ(res, MakeUInt128(0x0741'4585ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, 1);
  ASSERT_EQ(res, MakeUInt128(0x0e82'8b0aULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, 31);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, 32);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmUqshl(arg1, 33);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftLeftImmInt32x4) {
  constexpr auto AsmUqshl = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqshl %0.4s, %2.4s, #12");

  __uint128_t arg1 = MakeUInt128(0x0000'3263'0009'6218ULL, 0x0004'5659'0006'6853ULL);
  auto [res1, fpsr1] = AsmUqshl(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0326'3000'9621'8000ULL, 0x4565'9000'6685'3000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0009'9113'1401'0804ULL, 0x0009'7323'3544'9090ULL);
  auto [res2, fpsr2] = AsmUqshl(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x9911'3000'ffff'ffffULL, 0x9732'3000'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftLeftImmInt64x1) {
  constexpr auto AsmUqshl = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqshl %d0, %d2, #28");

  __uint128_t arg1 = MakeUInt128(0x0000'0009'6157'3564ULL, 0x8883'4431'8528'0853ULL);
  auto [res1, fpsr1] = AsmUqshl(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x9615'7356'4000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x9759'2773'4433'6553ULL, 0x8418'8340'3035'1782ULL);
  auto [res2, fpsr2] = AsmUqshl(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftRightNarrowInt16x1) {
  constexpr auto AsmUqshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqshrn %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x6797'1728'9822'0360ULL, 0x7028'8069'0877'6866ULL);
  auto [res1, fpsr1] = AsmUqshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x36U, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0593'2527'4637'8405ULL, 0x3976'9184'8082'0410ULL);
  auto [res2, fpsr2] = AsmUqshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xffU, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftRightNarrowInt16x8) {
  constexpr auto AsmUqshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("uqshrn %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0867'0679'0760'0099ULL, 0x0693'0075'0949'0515ULL);
  auto [res1, fpsr1] = AsmUqshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x6907'9451'8667'7609ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x2736'0498'1189'0413ULL, 0x0433'1166'2774'7123ULL);
  auto [res2, fpsr2] = AsmUqshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x43ff'ffff'ff49'ff41ULL, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingShiftRightNarrowInt16x8Upper) {
  constexpr auto AsmUqshrn2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("uqshrn2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0441'0184'0741'0768ULL, 0x0981'0663'0724'0048ULL);
  __uint128_t arg2 = MakeUInt128(0x2393'5827'4019'4493ULL, 0x5665'1610'8846'3125ULL);
  auto [res1, fpsr1] = AsmUqshrn2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2393'5827'4019'4493ULL, 0x9866'7204'4418'7476ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0785'2977'0973'4684ULL, 0x3030'6146'2418'0358ULL);
  auto [res2, fpsr2] = AsmUqshrn2(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0x2393'5827'4019'4493ULL, 0xffff'ff35'78ff'97ffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingSubtractInt32x1) {
  constexpr auto AsmUqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqsub %s0, %s2, %s3");

  __uint128_t arg1 = MakeUInt128(0x2548'1560'9137'2812ULL, 0x8406'3330'3937'3562ULL);
  __uint128_t arg2 = MakeUInt128(0x4200'1604'5664'5574ULL, 0x1458'8166'0521'6660ULL);
  auto [res1, fpsr1] = AsmUqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x3ad2'd29eULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x1259'9602'8183'9309ULL, 0x5487'0905'9073'8613ULL);
  __uint128_t arg4 = MakeUInt128(0x5191'4591'8195'1029ULL, 0x7327'8755'7104'9729ULL);
  auto [res2, fpsr2] = AsmUqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0U, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingSubtractInt32x4) {
  constexpr auto AsmUqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqsub %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeUInt128(0x6884'9625'7866'5885ULL, 0x9991'7986'7520'5545ULL);
  __uint128_t arg2 = MakeUInt128(0x5809'9004'5564'6117ULL, 0x8755'2493'7012'4553ULL);
  auto [res1, fpsr1] = AsmUqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x107b'0621'2301'f76eULL, 0x123c'54f3'050e'0ff2ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x5032'6783'4058'6301ULL, 0x9301'9324'2996'3972ULL);
  __uint128_t arg4 = MakeUInt128(0x0444'5179'2881'2285ULL, 0x4478'2119'5353'0898ULL);
  auto [res2, fpsr2] = AsmUqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x4bee'160a'17d7'407cULL, 0x4e89'720b'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, UnsignedSaturatingSubtractInt64x1) {
  constexpr auto AsmUqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("uqsub %d0, %d2, %d3");

  __uint128_t arg1 = MakeUInt128(0x9691'0775'4257'6474ULL, 0x8832'5341'4121'3280ULL);
  __uint128_t arg2 = MakeUInt128(0x0626'7170'9400'9098ULL, 0x2235'2965'7957'9978ULL);
  auto [res1, fpsr1] = AsmUqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x906a'9604'ae56'd3dcULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7752'9291'0692'5043ULL, 0x2614'4695'0109'8610ULL);
  __uint128_t arg4 = MakeUInt128(0x8889'9914'6585'5188ULL, 0x1873'5825'2816'4302ULL);
  auto [res2, fpsr2] = AsmUqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

}  // namespace
