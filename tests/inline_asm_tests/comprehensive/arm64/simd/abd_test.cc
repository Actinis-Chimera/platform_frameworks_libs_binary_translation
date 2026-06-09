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

TEST(Arm64InsnTest, AbdF32) {
  uint32_t arg1 = 0x4181'851fU;  // 16.19 in float
  uint32_t arg2 = 0x4121'1eb8U;  // 10.06 in float
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fabd %s0, %s1, %s2")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x40c3'd70cULL, 0U));  // 6.12 in float
}

TEST(Arm64InsnTest, AbdF32x4) {
  constexpr auto AsmFabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fabd %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(1.0f, 5.0f, -3.0f, -2.0f);
  __uint128_t arg2 = MakeF32x4(-1.0f, 2.0f, -5.0f, 3.0f);
  __uint128_t res = AsmFabd(arg1, arg2);
  ASSERT_EQ(res, MakeF32x4(2.0f, 3.0f, 2.0f, 5.0f));
}

TEST(Arm64InsnTest, AbdF64) {
  constexpr auto AsmFabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fabd %d0, %d1, %d2");
  uint64_t arg1 = 0x4038'28f5'c28f'5c29U;  // 24.16 in double
  uint64_t arg2 = 0x4027'd70a'3d70'a3d7U;  // 11.92 in double
  __uint128_t res = AsmFabd(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4028'7ae1'47ae'147bULL, 0U));  // 12.24 in double
}

TEST(Arm64InsnTest, AbdF64x2) {
  constexpr auto AsmFabd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fabd %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(5.0, -2.0);
  __uint128_t arg2 = MakeF64x2(4.0, 3.0);
  __uint128_t res = AsmFabd(arg1, arg2);
  ASSERT_EQ(res, MakeF64x2(1.0, 5.0));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceAccumulateInt16x8) {
  // The lowest element tests the overflow.
  __uint128_t arg1 = MakeUInt128(0x8967'0031'9258'7fffULL, 0x9410'5105'3358'4384ULL);
  __uint128_t arg2 = MakeUInt128(0x6560'2339'1796'8000ULL, 0x6784'4763'7084'7497ULL);
  __uint128_t arg3 = MakeUInt128(0x8333'6555'7900'5555ULL, 0x1914'7319'8862'7135ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("saba %0.8h, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5f2c'885d'fe3e'5554ULL, 0xec88'7cbb'c58e'a248ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceAccumulateInt32x4) {
  // The lowest element tests the overflow.
  __uint128_t arg1 = MakeUInt128(0x8967'0031'7fff'ffffULL, 0x9410'5105'3358'4384ULL);
  __uint128_t arg2 = MakeUInt128(0x6560'2339'8000'0000ULL, 0x6784'4763'7084'7497ULL);
  __uint128_t arg3 = MakeUInt128(0x8333'6555'aaaa'5555ULL, 0x1914'7319'8862'7135ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("saba %0.4s, %1.4s, %2.4s")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x5f2c'885d'aaaa'5554ULL, 0xec88'6977'c58e'a248ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceAccumulateLongInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x078'4641'6745'2167ULL, 0x719'0483'1096'7671ULL);
  __uint128_t arg2 = MakeUInt128(0x344'3494'8192'6268ULL, 0x110'7399'4825'0607ULL);
  __uint128_t arg3 = MakeUInt128(0x949'5073'5031'6901ULL, 0x731'8521'1955'2635ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("sabal %0.4s, %1.4h, %2.4h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x094a'3626'5031'aa02ULL, 0x0731'87ed'1955'37e2ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceAccumulateLongUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x690'9434'7048'2932ULL, 0x414'0411'1465'4092ULL);
  __uint128_t arg2 = MakeUInt128(0x988'3444'3515'9133ULL, 0x010'7739'4411'1840ULL);
  __uint128_t arg3 = MakeUInt128(0x410'7684'9810'6634ULL, 0x241'0482'3935'8274ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("sabal2 %0.4s, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x0410'a630'9810'8e86ULL, 0x0241'0886'3935'f59cULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x1349'6075'0111'6498ULL, 0x3278'5635'3161'4516ULL);
  __uint128_t arg2 = MakeUInt128(0x8457'6956'8710'9002ULL, 0x9997'6984'1263'2665ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sabd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8ef2'08e1'7a01'd496ULL, 0x98e1'134f'1efe'1eb1ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceLongInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x7419'8509'7334'6267ULL, 0x9332'1072'6868'7076ULL);
  __uint128_t arg2 = MakeUInt128(0x8062'6399'1936'1965ULL, 0x0440'9954'2167'6278ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sabdl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'59fe'0000'4902ULL, 0x0000'f3b7'0000'de90ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceLongInt32x2) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'8000'0000ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t arg3 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("sabal %0.2d, %1.2s, %2.2s")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedAbsoluteDifferenceLongUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x4980'5596'1033'0799ULL, 0x4145'3477'8457'4699ULL);
  __uint128_t arg2 = MakeUInt128(0x9921'2859'9999'3996ULL, 0x1228'1615'2193'1488ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sabdl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'9d3c'0000'3211ULL, 0x0000'2f1d'0000'1e62ULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceAccumulateInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x0857'4664'6077'2283ULL, 0x4154'0311'4415'2941ULL);
  __uint128_t arg2 = MakeUInt128(0x8804'7825'4387'6177ULL, 0x0790'4300'0156'6986ULL);
  __uint128_t arg3 = MakeUInt128(0x7767'9576'0909'9669ULL, 0x3607'5594'9651'5273ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("uaba %0.8h, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0xf714'c737'25f9'd55dULL, 0x6fcb'9583'd910'92b8ULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceAccumulateLongInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x8343'4170'4415'7348ULL, 0x2481'8333'0164'0566ULL);
  __uint128_t arg2 = MakeUInt128(0x9596'6886'6769'5634ULL, 0x9141'6328'4264'1497ULL);
  __uint128_t arg3 = MakeUInt128(0x4533'3499'9948'0002ULL, 0x6699'8758'8815'9350ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("uabal %0.4s, %1.4h, %2.4h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x4533'57ed'9948'1d16ULL, 0x6699'99ab'8815'ba66ULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceAccumulateLongUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x998'6855'4170'3188ULL, 0x778'8675'9290'2607ULL);
  __uint128_t arg2 = MakeUInt128(0x043'2126'6617'9192ULL, 0x352'0938'2278'7888ULL);
  __uint128_t arg3 = MakeUInt128(0x988'6335'9911'6081ULL, 0x235'3555'7046'4634ULL);
  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("uabal2 %0.4s, %1.8h, %2.8h")(arg1, arg2, arg3);
  ASSERT_EQ(res, MakeUInt128(0x0988'd34d'9911'b302ULL, 0x0235'397b'7046'c371ULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x8574'6646'0772'2834ULL, 0x1540'3114'4152'9418ULL);
  __uint128_t arg2 = MakeUInt128(0x8047'8254'3876'1770ULL, 0x7904'3000'1566'9867ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uabd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x052d'1c0e'3104'10c4ULL, 0x63c4'0114'2bec'044fULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceLongInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x1614'5855'0583'9727ULL, 0x4209'8090'9781'7293ULL);
  __uint128_t arg2 = MakeUInt128(0x2393'0106'7663'8682ULL, 0x4040'1113'0402'4700ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uabdl %0.4s, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'70e0'0000'10a5ULL, 0x0000'0d7f'0000'574fULL));
}

TEST(Arm64InsnTest, UnsignedAbsoluteDifferenceLongUpperInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x0347'9995'8886'7695ULL, 0x0161'2497'2282'0403ULL);
  __uint128_t arg2 = MakeUInt128(0x0399'5463'2788'3069ULL, 0x5976'2493'6151'0102ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uabdl2 %0.4s, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'3ecf'0000'0301ULL, 0x0000'5815'0000'0004ULL));
}

}  // namespace
