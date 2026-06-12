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

TEST(Arm64InsnTest, SignedSaturatingAbsoluteInt32x4) {
  constexpr auto AsmSqabs = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqabs %0.4s, %2.4s");

  __uint128_t arg1 = MakeUInt128(0x9133'8205'7849'2800ULL, 0x6982'5519'5740'2018ULL);
  auto [res1, fpsr1] = AsmSqabs(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x6ecc'7dfb'7849'2800ULL, 0x6982'5519'5740'2018ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x1810'5641'2972'5083ULL, 0x6070'3568'8000'0000ULL);
  auto [res2, fpsr2] = AsmSqabs(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x1810'5641'2972'5083ULL, 0x6070'3568'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAbsoluteInt64x1) {
  constexpr auto AsmSqabs = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqabs %d0, %d2");

  __uint128_t arg1 = MakeUInt128(0x9717'3172'8131'5179ULL, 0x3290'4431'1218'1587ULL);
  auto [res1, fpsr1] = AsmSqabs(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x68e8'ce8d'7ece'ae87ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x1001'2376'8721'9447ULL);
  auto [res2, fpsr2] = AsmSqabs(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAbsoluteInt8x1) {
  constexpr auto AsmSqabs = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqabs %b0, %b2");

  __uint128_t arg1 = MakeUInt128(0x8918'0168'5572'7981ULL, 0x5642'1858'1911'9749ULL);
  auto [res1, fpsr1] = AsmSqabs(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'007fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0080ULL, 0x6464'6072'8757'4305ULL);
  auto [res2, fpsr2] = AsmSqabs(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'007fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAccumulateOfUnsignedValueInt32x1) {
  constexpr auto AsmSuqadd = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %s0, %s2");

  __uint128_t arg1 = MakeUInt128(0x9392'0231'1563'8719ULL, 0x5080'5024'6797'2579ULL);
  __uint128_t arg2 = MakeUInt128(0x2497'6057'6262'5913ULL, 0x3285'5972'6371'2112ULL);
  auto [res1, fpsr1] = AsmSuqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'77c5'e02cULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9099'7917'7668'7477ULL, 0x4481'8828'7063'2315ULL);
  __uint128_t arg4 = MakeUInt128(0x5158'6503'2898'1642ULL, 0x2828'8232'7468'6610ULL);
  auto [res2, fpsr2] = AsmSuqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAccumulateOfUnsignedValueInt32x4) {
  constexpr auto AsmSuqadd = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("suqadd %0.4s, %2.4s");

  __uint128_t arg1 = MakeUInt128(0x2590'1810'0035'0989ULL, 0x2864'1204'1951'6355ULL);
  __uint128_t arg2 = MakeUInt128(0x1108'7632'0426'7612ULL, 0x9798'2652'9425'8829ULL);
  auto [res1, fpsr1] = AsmSuqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x3698'8e42'045b'7f9bULL, 0xbffc'3856'ad76'eb7eULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9082'8889'3493'8376ULL, 0x4393'9925'6900'6040ULL);
  __uint128_t arg4 = MakeUInt128(0x6731'1422'0933'1219ULL, 0x5936'2029'8297'2351ULL);
  auto [res2, fpsr2] = AsmSuqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'3dc6'958fULL, 0x7fff'ffff'eb97'8391ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAddInt32x4) {
  constexpr auto AsmSqadd = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeUInt128(0x9883'5544'4560'2495ULL, 0x5666'8436'6029'2219ULL);
  __uint128_t arg2 = MakeUInt128(0x5124'8309'1060'5377ULL, 0x2019'8021'8310'1032ULL);
  auto [res1, fpsr1] = AsmSqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0xe9a7'd84d'55c0'780cULL, 0x7680'0457'e339'324bULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9713'3088'4461'7410ULL, 0x7959'1625'1171'4864ULL);
  __uint128_t arg4 = MakeUInt128(0x8744'6861'1247'6054ULL, 0x2867'3436'7090'4667ULL);
  auto [res2, fpsr2] = AsmSqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8000'0000'56a8'd464ULL, 0x7fff'ffff'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingAddInt64x1) {
  constexpr auto AsmSqadd = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqadd %d0, %d2, %d3");

  __uint128_t arg1 = MakeUInt128(0x4342'5277'5311'9724ULL, 0x7430'8730'4361'9511ULL);
  __uint128_t arg2 = MakeUInt128(0x3961'1908'0030'2558ULL, 0x7838'7644'2060'8504ULL);
  auto [res1, fpsr1] = AsmSqadd(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x7ca3'6b7f'5341'bc7cULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x2557'1853'0891'9284ULL, 0x4038'0507'1030'0647ULL);
  __uint128_t arg4 = MakeUInt128(0x7684'7863'2431'9100ULL, 0x0223'9297'8525'5372ULL);
  auto [res2, fpsr2] = AsmSqadd(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong16x4) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %0.4s, %2.4h, %3.4h");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x8000'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'0011'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0100'0100'0101'1100ULL, 0x03f0'0400'0402'4600ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'1111'1111'1111ULL, 0x1234'1234'1234'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'1111'1111'1111ULL, 0x1234'1234'1234'1234ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0369'cba9'0369'cba9ULL, 0x7fff'ffff'0369'cba9ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0001'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'1234'5678ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'1235'6678ULL, 0x0000'0a00'0001'3800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong32x1) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %s0, %h2, %h3");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0101'1100ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1122'3344'1122'8000ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0xaabb'ccdd'aabb'8000ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x1122'3344'1111'1111ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1122'3344'1122'0123ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0xaabb'ccdd'aabb'0044ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0xaabb'ccdd'7fff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong32x1IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal %s0, %h2, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'89bb'ca1fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'4455'8000ULL, 0xfeed'feed'feed'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0xaabb'ccdd'eeff'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'aabb'ccdd'eeffULL);
  __uint128_t arg9 = MakeUInt128(0xaabb'ccdd'7fff'ffffULL, 0x0011'2233'4455'6677ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong32x2) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %0.2d, %2.2s, %3.2s");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0100'0101'1101'1100ULL, 0x0400'0400'8c00'8c00ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'0000'0000'0002ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0800'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0800'0000'0910ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'8801'3800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong32x4IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal %0.4s, %2.4h, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x012e'b10b'89bb'ca1fULL, 0xfedf'0524'765b'0d28ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0123'4567'89a4ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0xbbbc'4567'777f'4567ULL, 0x7fff'ffff'0000'4567ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'004d'4bffULL, 0x0026'b000'0027'5600ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong64x1) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal %d0, %s2, %s3");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'1122'3344ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'2000'0000ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x1234'5678'0000'00ffULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x167c'e349'0000'00ffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1122'3344'8000'0000ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x1122'3344'1111'1111ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1122'3344'0011'1111ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0xaabb'ccdd'0022'2222ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong64x1IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal %d0, %s2, %3.s[3]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x012e'b3d4'd07f'c65fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'8000'0000ULL, 0xfeed'feed'feed'8000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'0000'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLong64x2IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal %0.2d, %2.2s, %3.s[1]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0100'0101'1101'1100ULL, 0x0400'0400'8c00'8c00ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'0000'0000'0002ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0800'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'07fc'0000'0900ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'8801'3800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLongUpper16x4) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal2 %0.4s, %2.8h, %3.8h");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x8000'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'0011'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x020d'03f8'1c24'e9e0ULL, 0x050d'06f8'1f24'ece0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1111'1111'1111'1111ULL, 0x8000'1234'1234'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x1111'1111'1111'1111ULL, 0x8000'1234'1234'1234ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x03b9'fa87'03b9'fa87ULL, 0x7fff'ffff'03b9'fa87ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0001'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x7fff'ffff'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x1341'5970'2d59'3f58ULL, 0x7fff'ffff'1b25'98e0ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLongUpper32x2) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlal2 %0.2d, %2.4s, %3.4s");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x020d'4492'6c1c'e9e0ULL, 0x050d'4792'6f1c'ece0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1234'5678'0000'0004ULL, 0x8000'0000'0110'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x1234'5678'0000'0002ULL, 0x8000'0000'0110'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0800'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0002'4a00'6600'0d00ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x7fff'ffff'ffff'ffffULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x1341'9a0a'7d51'3f58ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLongUpper32x4IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal2 %0.4s, %2.8h, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0230'485f'8a1d'9e4fULL, 0xffe9'bd90'76c6'0270ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'4455'6677ULL, 0xfeed'feed'feed'8000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0236'4567'7fff'ffffULL, 0x0236'4567'0236'4567ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'0071'd05fULL, 0x010d'0cf8'0072'8060ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyAddLongUpper64x2IndexedElem) {
  constexpr auto AsmSqdmlal = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlal2 %0.2d, %2.4s, %3.s[3]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlal(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x020d'4492'6c1c'e9e0ULL, 0x050d'4792'6f1c'ece0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x1122'3344'8000'0000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'0000'1122'3344ULL);
  __uint128_t arg6 = MakeUInt128(0x0101'0101'0202'0202ULL, 0x0303'0303'0404'0404ULL);
  auto [res2, fpsr2] = AsmSqdmlal(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0xf1e0'cfbf'0404'0404ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the addition.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x1122'3344'4433'2211ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlal(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x010d'4d92'6b1d'98e0ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x1) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %h0, %h2, %h3");

  __uint128_t arg1 = MakeUInt128(0xfeed'feed'feed'5567ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'0004ULL, 0xfeed'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0002ULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'7fffULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x1IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %h0, %h2, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0xfeed'feed'feed'5567ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x0004'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0002ULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x8000'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'7fffULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x4) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %0.4h, %2.4h, %3.4h");

  __uint128_t arg1 = MakeUInt128(0x5555'0001'7fff'1111ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg2 = MakeUInt128(0x0004'0008'4000'0000ULL, 0xdead'c0de'dead'c0deULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0002'0000'3fff'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'7000'4001'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0001'0004'0000ULL, 0xdead'c0de'dead'c0deULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'0000'0002'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x4IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %0.4h, %2.4h, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0x7fff'8000'5555'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg2 = MakeUInt128(0xdead'c0de'dead'c0deULL, 0x0004'c0de'dead'c0deULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0003'fffc'0002'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg4 = MakeUInt128(0xdead'c0de'dead'c0deULL, 0x8000'c0de'dead'c0deULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8001'7fff'ba99'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x8) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = MakeUInt128(0x2000'0001'7fff'1111ULL, 0x7eed'0003'0000'0010ULL);
  __uint128_t arg2 = MakeUInt128(0x0008'0008'4000'0000ULL, 0x7eed'0004'0000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0002'0000'3fff'0000ULL, 0x7ddc'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'7000'4001'0000ULL, 0xfeed'0003'ffff'0010ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0001'0004'0000ULL, 0xfeed'0004'ffff'0002ULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'0000'0002'0000ULL, 0x0002'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf16x8IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %0.8h, %2.8h, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xfe00'7800'2000'4001ULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x0008'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0007'fff8'0004'0000ULL, 0xffff'0007'0002'0004ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xfe00'7800'2000'4001ULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x8000'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8001'7fff'ba99'0000ULL, 0x0200'8800'e000'bfffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x1) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %s0, %s2, %s3");

  __uint128_t arg1 = MakeU32x4(0x5567'89abUL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x0UL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x1IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %s0, %s2, %3.s[2]");

  __uint128_t arg1 = MakeU32x4(0x5567'89abUL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg2 = MakeU32x4(0xfeed'feedUL, 0xfeed'feedUL, 0x0000'0004UL, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg4 = MakeU32x4(0xfeed'feedUL, 0xfeed'feedUL, 0x8000'0000UL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x2) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %0.2s, %2.2s, %3.2s");

  __uint128_t arg1 = MakeU32x4(0x5555'5555UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0x0000'0002UL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0x0000'0002UL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffff, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x2IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %0.2s, %2.2s, %3.s[0]");

  __uint128_t arg1 = MakeU32x4(0x5555'5555UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xdead'c0deUL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0xffff'fffcUL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x4) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmulh %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeU32x4(0x2000'0001UL, 0x0000'0004UL, 0x7eed'0003UL, 0x0000'0010UL);
  __uint128_t arg2 = MakeU32x4(0x0000'0008UL, 0x0000'0002UL, 0x7eed'0004UL, 0x0000'0002UL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x7ddc'4ed8UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xfeed'0003UL, 0x0000'0010UL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0x0000'0002UL, 0xfeed'0004UL, 0x0000'0002UL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0002'4ed1UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyHighHalf32x4IndexedElem) {
  constexpr auto AsmSqdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmulh %0.4s, %2.4s, %3.s[0]");

  __uint128_t arg1 = MakeU32x4(0x2000'0001UL, 0x0000'0004UL, 0x7eed'0003UL, 0x0000'0010UL);
  __uint128_t arg2 = MakeU32x4(0x0000'0008UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x7UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xfeed'0003UL, 0x0000'0010UL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0xffff'fffcUL, 0x0112'fffdUL, 0xffff'fff0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong16x4) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull %0.4s, %2.4h, %3.4h");

  __uint128_t arg1 = MakeUInt128(0x0004'0002'00f0'0004ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0x0008'0003'0080'0002ULL, 0xabcd'0123'ffff'4567ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'f000'0000'0010ULL, 0x0000'0040'0000'000cULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0002'00f0'0004ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0003'0080'0002ULL, 0xabcd'0123'ffff'4567ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'f000'0000'0010ULL, 0x7fff'ffff'0000'000cULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong32x1) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull %s0, %h2, %h3");
  __uint128_t arg1 = MakeUInt128(0x1111'1118'1111'2222ULL, 0xf000'0007'0008'0006ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0005'1000'4444ULL, 0xf000'0003'0008'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'1234'3210ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xaabb'ccdd'0000'8000ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg4 = MakeUInt128(0xff11'ff11'0000'8000ULL, 0xffff'ffff'1122'3344ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong32x1IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull %s0, %h2, %3.h[7]");
  __uint128_t arg1 = MakeUInt128(0x0000'0008'1111'2222ULL, 0x0000'0007'0000'0006ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0005'1000'0000ULL, 0x1111'0003'0000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'048d'0c84ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xaabb'ccdd'aabb'8000ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg4 = MakeUInt128(0xff11'ff11'ff00'0ff0ULL, 0x8000'aabb'1122'3344ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong32x2) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull %0.2d, %2.2s, %3.2s");

  __uint128_t arg1 = MakeUInt128(0x0000'0002'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0003'0000'0002ULL, 0xfee'd000'4000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0010ULL, 0x0000'0000'0000'000cULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0002ULL, 0xfee'd000'4000'0002ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'0010ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong32x4IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull %0.4s, %2.4h, %3.h[4]");

  __uint128_t arg1 = MakeUInt128(0x0022'0022'1122'3344ULL, 0x1122'3344'0011'0011LL);
  __uint128_t arg2 = MakeUInt128(0x000f'000f'000f'000fULL, 0x000f'000f'000f'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'4488'0000'cd10ULL, 0x0000'0088'0000'0088ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0022'0022'8000'0000ULL, 0x1122'3344'0011'8000ULL);
  __uint128_t arg4 = MakeUInt128(0x1111'1111'2222'2222ULL, 0x1122'3344'1122'8000ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'0000'0000ULL, 0xffde'0000'ffde'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong64x1) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull %d0, %s2, %s3");
  __uint128_t arg1 = MakeUInt128(0x0000'0008'1111'2222ULL, 0x0000'0007'0000'0006ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0005'1000'0000ULL, 0x0000'0003'0000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0222'2444'4000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg4 = MakeUInt128(0xff11'ff11'8000'0000ULL, 0xffff'ffff'1122'3344ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong64x1IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull %d0, %s2, %3.s[3]");
  __uint128_t arg1 = MakeUInt128(0x0000'0008'1111'2222ULL, 0x0000'0007'0000'0006ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0005'1000'0000ULL, 0x0000'0003'0000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'6666'ccccULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg4 = MakeUInt128(0xff11'ff11'ff00'0ff0ULL, 0x8000'0000'1122'3344ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLong64x2IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull %0.2d, %2.2s, %3.s[1]");

  __uint128_t arg1 = MakeUInt128(0x0022'0022'1122'3344ULL, 0x1122'3344'0011'0011LL);
  __uint128_t arg2 = MakeUInt128(0x0000'0002'0000'0000ULL, 0x000'0000'0000'0000ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'4488'cd10ULL, 0x0000'0000'0088'0088ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0022'0022'8000'0000ULL, 0x1122'3344'0011'0011LL);
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x000'0000'0000'0000ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0xffdd'ffde'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLongUpper16x4) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull2 %0.4s, %2.8h, %3.8h");

  __uint128_t arg1 = MakeUInt128(0x0004'0002'00f0'0004ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0x0008'0003'0080'0002ULL, 0xabcd'0123'ffff'4567ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0226'ff6a'e4b6ULL, 0x00b4'e592'fffd'8eceULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000'0000'0004ULL, 0x8000'0000'0000'0010ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0002ULL, 0x8000'0000'0000'0002ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'0040ULL, 0x7fff'ffff'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLongUpper32x2) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqdmull2 %0.2d, %2.4s, %3.4s");

  __uint128_t arg1 = MakeUInt128(0x0000'0002'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0003'0000'0002ULL, 0xfee'd000'4000'0002ULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0008'0000'0040ULL, 0xffdd'c4ed'7f98'e000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000'0000'0004ULL, 0x8000'0000'0000'0010ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0002ULL, 0x8000'0000'0000'0002ULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'0040ULL, 0x7fff'ffff'ffff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLongUpper32x4IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull2 %0.4s, %2.8h, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0x0022'0022'1122'3344ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0002'ffff'ffff'ffffULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0044'0000'0044ULL, 0x0000'4488'0000'cd10ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000'ffff'ffffULL, 0x1122'3344'8000'ffffULL);
  __uint128_t arg4 = MakeUInt128(0x1122'3344'1122'3344ULL, 0x8000'ffff'ffff'ffffULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'0001'0000ULL, 0xeede'0000'ccbc'0000ULL));
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplyLongUpper64x2IndexedElem) {
  constexpr auto AsmSqdmull = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqdmull2 %0.2d, %2.4s, %3.s[3]");

  __uint128_t arg1 = MakeUInt128(0x0022'0022'1122'3344ULL, 0x1122'3344'0011'0011ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0002'ffff'ffffULL);
  auto [res1, fpsr1] = AsmSqdmull(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0044'0044ULL, 0x0000'0000'4488'cd10ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'0000'ffff'ffffULL, 0x1122'3344'8000'0000ULL);
  __uint128_t arg4 = MakeUInt128(0x1122'3344'1122'3344ULL, 0x8000'0000'ffff'ffffULL);
  auto [res2, fpsr2] = AsmSqdmull(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0xeedd'ccbc'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong16x4) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl %0.4s, %2.4h, %3.4h");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x8000'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'0011'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0100'0100'00fe'f100ULL, 0x0410'0400'03fd'c200ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'1111'1111'1111ULL, 0x1234'1234'1234'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'1111'1111'1111ULL, 0x1234'1234'1234'1234ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0xfedc'bf25'fedc'bf25ULL, 0x8123'4568'fedc'bf25ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0001'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'1234'5678ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'1233'4678ULL, 0x0000'0a00'0000'2800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong32x1) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl %s0, %h2, %h3");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'00fe'f100ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1122'3344'1122'8000ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0xaabb'ccdd'aabb'8000ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x1122'3344'1111'1111ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'9111'1112ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1122'3344'1122'0123ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0xaabb'ccdd'aabb'0044ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'8000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong32x1IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl %s0, %h2, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'899b'd1bfULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'4455'8000ULL, 0xfeed'feed'feed'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'8123'4568ULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0xaabb'ccdd'eeff'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'aabb'ccdd'eeffULL);
  __uint128_t arg9 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0x0011'2233'4455'6677ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'8000'0000ULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong32x2) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl %0.2d, %2.2s, %3.2s");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0000'0000'8000'0001ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0001'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0000'1000'0000'0001ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0000'1003'ffff'fff9ULL, 0x0400'0400'0400'0400ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'0000'0000'0002ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0000'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'08f0ULL, 0x8000'0a00'0000'b001ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'09ff'7800'2800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong32x4IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl %0.4s, %2.4h, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0117'd9c3'899b'd1bfULL, 0xfeda'700c'764d'56f8ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0123'4567'89a4ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x468a'4567'8ac7'4567ULL, 0x8123'4568'0246'4567ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'ffb2'b400ULL, 0xffd9'6400'ffda'0a00ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong64x1) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl %d0, %s2, %s3");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'1122'3344ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'2000'0000ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x1234'5678'0000'00ffULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0deb'c9a7'0000'00ffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1122'3344'8000'0000ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0xaabb'ccdd'8000'0000ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x1122'3344'1111'1111ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x9122'3344'1111'1112ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1122'3344'0011'1111ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0xaabb'ccdd'0022'2222ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong64x1IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl %d0, %s2, %3.s[3]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0117'd6fa'42d7'd57fULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'8000'0000ULL, 0xfeed'feed'feed'8000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'0000'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x8123'4567'0123'4568ULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'0000'0000ULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLong64x2IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl %0.2d, %2.2s, %3.s[1]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0100'00fe'f0fe'f100ULL, 0x0400'03ff'7bff'7c00ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x8000'0000'0000'0004ULL, 0xfeed'0003'0000'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x8000'0000'0000'0002ULL, 0xfeed'0004'0000'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0800'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0804'0000'0900ULL, 0x8000'0a00'0000'b001ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'09ff'7800'2800ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLongUpper16x4) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl2 %0.4s, %2.8h, %3.8h");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x8000'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0010'0011'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0xfff2'fe08'e5db'1820ULL, 0x02f3'0108'e8db'1b20ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1111'1111'1111'1111ULL, 0x8000'1234'1234'1234ULL);
  __uint128_t arg5 = MakeUInt128(0x1111'1111'1111'1111ULL, 0x8000'1234'1234'1234ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0xfe8c'9047'fe8c'9047ULL, 0x8123'4568'fe8c'9047ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0001'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8000'0000'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x1127'5380'f70f'6d98ULL, 0x8000'0000'e4db'c720ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLongUpper32x2) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG("sqdmlsl2 %0.2d, %2.4s, %3.4s");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0xfff2'bd6d'95e3'1820ULL, 0x02f2'c06d'98e3'1b20ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x1234'5678'0000'0004ULL, 0x8000'0000'0110'0010ULL);
  __uint128_t arg5 = MakeUInt128(0x1234'5678'0000'0002ULL, 0x8000'0000'0110'0020ULL);
  __uint128_t arg6 = MakeUInt128(0x0000'0800'0000'0900ULL, 0x0000'0a00'0000'b000ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0xfffd'c5ff'9a00'0500ULL, 0x8000'0a00'0000'b001ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x8000'0000'0000'0000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x1127'12e5'a717'6d98ULL, 0x8000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLongUpper32x4IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl2 %0.4s, %2.8h, %3.h[7]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x0102'0304'0506'0708ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x1122'3344'8877'6655ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0x0016'426f'8939'fd8fULL, 0xfdcf'b7a0'75e2'61b0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0011'2233'4455'6677ULL, 0xfeed'feed'feed'8000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'fedc'ba12'3456ULL);
  __uint128_t arg6 = MakeUInt128(0x0123'4567'0123'4567ULL, 0x0123'4567'0123'4567ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x0010'4567'8123'4568ULL, 0x0010'4567'0010'4567ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x8888'1111'2222'3333ULL, 0x0123'4567'ffff'eeeeULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'ff8e'2fa0ULL, 0xfef3'0708'ff8e'dfa0ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingDoublingMultiplySubtractLongUpper64x2IndexedElem) {
  constexpr auto AsmSqdmlsl = ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG("sqdmlsl2 %0.2d, %2.4s, %3.s[3]");

  // No saturation.
  __uint128_t arg1 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0004'0000'0004ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg3 = MakeUInt128(0x0100'0100'0100'0100ULL, 0x0400'0400'0400'0400ULL);
  auto [res1, fpsr1] = AsmSqdmlsl(arg1, arg2, arg3);
  ASSERT_EQ(res1, MakeUInt128(0xfff2'bd6d'95e3'1820ULL, 0x02f2'c06d'98e3'1b20ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  // Saturates in the multiplication.
  __uint128_t arg4 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x1122'3344'8000'0000ULL);
  __uint128_t arg5 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0x8000'0000'1122'3344ULL);
  __uint128_t arg6 = MakeUInt128(0x0101'0101'0202'0202ULL, 0x0303'0303'0404'0404ULL);
  auto [res2, fpsr2] = AsmSqdmlsl(arg4, arg5, arg6);
  ASSERT_EQ(res2, MakeUInt128(0x8101'0101'0202'0203ULL, 0x1425'3647'0404'0404ULL));
  ASSERT_Q_BIT(fpsr2);

  // Saturates in the subtraction.
  __uint128_t arg7 = MakeUInt128(0x1100'1100'2200'2200ULL, 0x7654'3210'7654'3210ULL);
  __uint128_t arg8 = MakeUInt128(0x1122'3344'4433'2211ULL, 0x0123'4567'0123'4567ULL);
  __uint128_t arg9 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0a00'0000'b000ULL);
  auto [res3, fpsr3] = AsmSqdmlsl(arg7, arg8, arg9);
  ASSERT_EQ(res3, MakeUInt128(0x8000'0000'0000'0000ULL, 0xfef2'c66d'94e3'c720ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingExtractNarrow2Int64x2ToInt32x2) {
  constexpr auto AsmSqxtn2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqxtn2 %0.4s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x6121'8656'1967'3378ULL, 0x6236'2561'2521'6320ULL);
  auto [res1, fpsr1] = AsmSqxtn2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x6121'8656'1967'3378ULL, 0x8000'0000'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'7ecd'ba98LL);
  __uint128_t arg4 = MakeUInt128(0x6121'8656'1967'3378ULL, 0x6236'2561'2521'6320ULL);
  auto [res2, fpsr2] = AsmSqxtn2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x6121'8656'1967'3378ULL, 0x7ecd'ba98'0123'4567ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingExtractNarrowInt64x1ToInt32x1) {
  constexpr auto AsmSqxtn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqxtn %s0, %d2");

  __uint128_t arg1 = MakeUInt128(0x1234'5678'1234'5678ULL, 0x0ULL);
  auto [res1, fpsr1] = AsmSqxtn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'1234'5678ULL, 0x0ULL);
  auto [res2, fpsr2] = AsmSqxtn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'1234'5678ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingExtractNarrowInt64x2ToInt32x2) {
  constexpr auto AsmSqxtn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqxtn %0.2s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqxtn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x8000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'7ecd'ba98LL);
  auto [res2, fpsr2] = AsmSqxtn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7ecd'ba98'0123'4567ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingExtractUnsignedNarrow2Int64x2ToInt32x4) {
  constexpr auto AsmSqxtun2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqxtun2 %0.4s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0000'0000'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  __uint128_t arg2 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res1, fpsr1] = AsmSqxtun2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0123'4567'89ab'cdefULL, 0x0000'0000'89ab'cdefULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'fecd'ba98LL);
  __uint128_t arg4 = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL);
  auto [res2, fpsr2] = AsmSqxtun2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfecd'ba98'0123'4567ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingExtractUnsignedNarrowInt64x1ToInt32x1) {
  constexpr auto AsmSqxtun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqxtun %s0, %d2");

  __uint128_t arg1 = MakeUInt128(0x0000'0001'ff33'2211ULL, 0x0ULL);
  auto [res1, fpsr1] = AsmSqxtun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'ff33'2211ULL, 0x0ULL);
  auto [res2, fpsr2] = AsmSqxtun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'ff33'2211ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingExtractUnsignedNarrowInt64x2ToInt32x2) {
  constexpr auto AsmSqxtun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqxtun %0.2s, %2.2d");

  __uint128_t arg1 = MakeUInt128(0x0000'0000'4433'2211ULL, 0x0000'0001'aabb'ccddULL);
  auto [res1, fpsr1] = AsmSqxtun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0xffff'ffff'4433'2211ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0000'0000'0123'4567ULL, 0x0000'0000'fecd'ba98LL);
  auto [res2, fpsr2] = AsmSqxtun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xfecd'ba98'0123'4567ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingNegateInt32x1) {
  constexpr auto AsmSqneg = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqneg %s0, %s2");

  __uint128_t arg1 = MakeUInt128(0x6461'5826'9456'3802ULL, 0x3950'2837'1216'8644ULL);
  auto [res1, fpsr1] = AsmSqneg(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'6ba9'c7feULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x6561'7852'8000'0000ULL, 0x1277'1282'6918'6886ULL);
  auto [res2, fpsr2] = AsmSqneg(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingNegateInt32x4) {
  constexpr auto AsmSqneg = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqneg %0.4s, %2.4s");

  __uint128_t arg1 = MakeUInt128(0x9172'3202'0282'2291ULL, 0x4886'9593'9972'9974ULL);
  auto [res1, fpsr1] = AsmSqneg(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x6e8d'cdfe'fd7d'dd6fULL, 0xb779'6a6d'668d'668cULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x2974'7115'5371'8589ULL, 0x2423'8493'8000'0000ULL);
  auto [res2, fpsr2] = AsmSqneg(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xd68b'8eeb'ac8e'7a77ULL, 0xdbdc'7b6d'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingNegateInt64x1) {
  constexpr auto AsmSqneg = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqneg %d0, %d2");

  __uint128_t arg1 = MakeUInt128(0x9703'6007'9569'8276ULL, 0x2639'2344'1071'4658ULL);
  auto [res1, fpsr1] = AsmSqneg(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x68fc'9ff8'6a96'7d8aULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x8000'0000'0000'0000ULL, 0x4052'2953'6937'4997ULL);
  auto [res2, fpsr2] = AsmSqneg(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x1) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %h0, %h2, %h3");

  __uint128_t arg1 = MakeUInt128(0xfeed'feed'feed'5567ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'0004ULL, 0xfeed'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0003ULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'7fffULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x1IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %h0, %h2, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0xfeed'feed'feed'5567ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x0004'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  // Without rounding, result should be 2 instead of 3.
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0003ULL, 0x0ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0xfeed'feed'feed'8000ULL, 0xfeed'feed'feed'feedULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x8000'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'7fffULL, 0x0ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x4) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.4h, %2.4h, %3.4h");

  __uint128_t arg1 = MakeUInt128(0x5555'0001'7fff'1111ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg2 = MakeUInt128(0x0004'0008'4000'0000ULL, 0xdead'c0de'dead'c0deULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0003'0000'4000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'7000'4001'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0001'0004'0000ULL, 0xdead'c0de'dead'c0deULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'0001'0002'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x4IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %0.4h, %2.4h, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0x7fff'8000'5555'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg2 = MakeUInt128(0xdead'c0de'dead'c0deULL, 0x0004'c0de'dead'c0deULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0004'fffc'0003'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xdead'c0de'dead'c0deULL);
  __uint128_t arg4 = MakeUInt128(0xdead'c0de'dead'c0deULL, 0x8000'c0de'dead'c0deULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8001'7fff'ba99'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x8) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = MakeUInt128(0x2000'0001'7fff'1111ULL, 0x7eed'0003'0000'0010ULL);
  __uint128_t arg2 = MakeUInt128(0x0008'0008'4000'0000ULL, 0x7eed'0004'0000'0002ULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0002'0000'4000'0000ULL, 0x7ddc'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x8000'7000'4001'0000ULL, 0xfeed'0003'ffff'0010ULL);
  __uint128_t arg4 = MakeUInt128(0x8000'0001'0004'0000ULL, 0xfeed'0004'ffff'0002ULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'0001'0002'0000ULL, 0x0002'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf16x8IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %0.8h, %2.8h, %3.h[7]");

  __uint128_t arg1 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xfe00'7800'2000'4001ULL);
  __uint128_t arg2 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x0008'feed'feed'feedULL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0008'fff8'0004'0000ULL, 0x0000'0008'0002'0004ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7fff'8000'4567'0000ULL, 0xfe00'7800'2000'4001ULL);
  __uint128_t arg4 = MakeUInt128(0xfeed'feed'feed'feedULL, 0x8000'feed'feed'feedULL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8001'7fff'ba99'0000ULL, 0x0200'8800'e000'bfffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x1) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %s0, %s2, %s3");

  __uint128_t arg1 = MakeU32x4(0x5567'89abUL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  // Without roundings, result should be 2 instead of 3.
  ASSERT_EQ(res1, MakeU32x4(0x3UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x1IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %s0, %s2, %3.s[2]");

  __uint128_t arg1 = MakeU32x4(0x5567'89abUL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg2 = MakeU32x4(0xfeed'feedUL, 0xfeed'feedUL, 0x0000'0004UL, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  // Without rounding, result should be 2 instead of 3.
  ASSERT_EQ(res1, MakeU32x4(0x3UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  __uint128_t arg4 = MakeU32x4(0xfeed'feedUL, 0xfeed'feedUL, 0x8000'0000UL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x2) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.2s, %2.2s, %3.2s");

  __uint128_t arg1 = MakeU32x4(0x5555'5555UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0x0000'0002UL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x3, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0x0000'0002UL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x2IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %0.2s, %2.2s, %3.s[0]");

  __uint128_t arg1 = MakeU32x4(0x5555'5555UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg2 = MakeU32x4(0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x3UL, 0x0UL, 0x0UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xdead'c0deUL, 0xdead'c0deUL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xdead'c0deUL, 0xdead'c0deUL, 0xdead'c0deUL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0xffff'fffcUL, 0x0UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x4) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrdmulh %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeU32x4(0x2000'0001UL, 0x0000'0004UL, 0x7eed'0003UL, 0x0000'0010UL);
  __uint128_t arg2 = MakeU32x4(0x0000'0008UL, 0x0000'0002UL, 0x7eed'0004UL, 0x0000'0002UL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x7ddc'4ed9UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xfeed'0003UL, 0x0000'0010UL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0x0000'0002UL, 0xfeed'0004UL, 0x0000'0002UL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0x0UL, 0x0002'4ed2UL, 0x0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingDoublingMultiplyHighHalf32x4IndexedElem) {
  constexpr auto AsmSqrdmulh = ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG("sqrdmulh %0.4s, %2.4s, %3.s[0]");

  __uint128_t arg1 = MakeU32x4(0x2000'0001UL, 0x0000'0004UL, 0x7eed'0003, 0x0000'0010UL);
  __uint128_t arg2 = MakeU32x4(0x0000'0008UL, 0xfeed'feedUL, 0xfeed'feed, 0xfeed'feedUL);
  auto [res1, fpsr1] = AsmSqrdmulh(arg1, arg2);
  // Without rounding, result should be 7 instead of 8.
  ASSERT_EQ(res1, MakeU32x4(0x2UL, 0x0UL, 0x8UL, 0x0UL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeU32x4(0x8000'0000UL, 0x0000'0004UL, 0xfeed'0003UL, 0x0000'0010UL);
  __uint128_t arg4 = MakeU32x4(0x8000'0000UL, 0xfeed'feedUL, 0xfeed'feedUL, 0xfeed'feedUL);
  auto [res2, fpsr2] = AsmSqrdmulh(arg3, arg4);
  ASSERT_EQ(res2, MakeU32x4(0x7fff'ffffUL, 0xffff'fffcUL, 0x0112'fffdUL, 0xffff'fff0UL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftLeftInt16x8) {
  constexpr auto AsmSqrshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrshl %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = MakeUInt128(0x0000'0000'0000'0099ULL, 0x9999'0999'9999'9999ULL);
  __uint128_t arg2 = MakeUInt128(0x0011'0010'000f'0001ULL, 0xffff'fff1'fff0'ffefULL);
  auto [res1, fpsr1] = AsmSqrshl(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0132ULL, 0xcccd'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x0099'0099'0099'0099ULL, 0x0099'0099'0099'0099ULL);
  auto [res2, fpsr2] = AsmSqrshl(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'7fff'7fff'0132ULL, 0x004d'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftLeftInt32x1) {
  constexpr auto AsmSqrshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqrshl %s0, %s2, %s3");

  __uint128_t res;
  uint32_t fpsr;

  __uint128_t arg = MakeUInt128(0x9736'7054'3558'0445ULL, 0x8657'2022'7637'8404ULL);
  std::tie(res, fpsr) = AsmSqrshl(arg, -33);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, -32);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, -31);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, -1);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'1aac'0223ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, 0);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'3558'0445ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, 1);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'6ab0'088aULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, 31);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, 32);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqrshl(arg, 33);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightNarrowInt16x1) {
  constexpr auto AsmSqrshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqrshrn %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x9610'3307'9941'0534ULL, 0x7784'5746'9999'2128ULL);
  auto [res1, fpsr1] = AsmSqrshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'0000'0053ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x5999'9939'9612'2816ULL, 0x1521'9314'8887'6938ULL);
  auto [res2, fpsr2] = AsmSqrshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'007fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg3 = MakeUInt128(0x8022'2810'8300'9986ULL, 0x0165'4941'6542'6169ULL);
  auto [res3, fpsr3] = AsmSqrshrn(arg3);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'0000'0080ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightNarrowInt16x8) {
  constexpr auto AsmSqrshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqrshrn %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0666'0704'0170'0260ULL, 0x0520'0592'0493'0759ULL);
  auto [res1, fpsr1] = AsmSqrshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x5259'4976'6670'1726ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x4143'4081'4685'2981ULL, 0x5053'9471'7890'0451ULL);
  auto [res2, fpsr2] = AsmSqrshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7f80'7f45'7f7f'7f7fULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg3 = MakeUInt128(0x0000'0000'0000'8000ULL, 0x0000'0000'0000'0000ULL);
  auto [res3, fpsr3] = AsmSqrshrn(arg3);
  ASSERT_EQ(res3, MakeUInt128(0x0000'0000'0000'0080ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightNarrowInt16x8Upper) {
  constexpr auto AsmSqrshrn2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqrshrn2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0784'0171'0396'0497ULL, 0x0707'0725'0174'0336ULL);
  __uint128_t arg2 = MakeUInt128(0x5662'7259'2844'0620ULL, 0x4302'1411'3719'9227ULL);
  auto [res1, fpsr1] = AsmSqrshrn2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x5662'7259'2844'0620ULL, 0x7072'1733'7817'3949ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x2066'8865'1275'6882ULL, 0x6614'9730'7886'5701ULL);
  __uint128_t arg4 = MakeUInt128(0x5685'0169'1864'7488ULL, 0x5416'7915'4596'5072ULL);
  auto [res2, fpsr2] = AsmSqrshrn2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x5685'0169'1864'7488ULL, 0x7f80'7f7f'7f80'7f7fULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightUnsignedNarrowInt16x1) {
  constexpr auto AsmSqrshrun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqrshrun %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x5760'1869'4649'0886ULL, 0x8154'5285'6213'4698ULL);
  auto [res1, fpsr1] = AsmSqrshrun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x88ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x8355'4445'6024'9556ULL, 0x6684'3660'2922'1951ULL);
  auto [res2, fpsr2] = AsmSqrshrun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x00ULL, 0U));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg3 = MakeUInt128(0x2483'0910'6053'7720ULL, 0x1980'2183'1010'3270ULL);
  auto [res3, fpsr3] = AsmSqrshrun(arg3);
  ASSERT_EQ(res3, MakeUInt128(0xffULL, 0U));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightUnsignedNarrowInt16x8) {
  constexpr auto AsmSqrshrun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqrshrun %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0150'0690'0149'0702ULL, 0x0673'0338'0834'0550ULL);
  auto [res1, fpsr1] = AsmSqrshrun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x6734'8355'1569'1570ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x8363'6601'7848'7710ULL, 0x6080'9804'2692'4713ULL);
  auto [res2, fpsr2] = AsmSqrshrun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xff00'ffff'00ff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingRoundingShiftRightUnsignedNarrowInt16x8Upper) {
  constexpr auto AsmSqrshrun2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqrshrun2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0733'0495'0208'0757ULL, 0x0651'0187'0599'0498ULL);
  __uint128_t arg2 = MakeUInt128(0x5693'7956'2387'5551ULL, 0x6175'7543'8091'7805ULL);
  auto [res1, fpsr1] = AsmSqrshrun2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x5693'7956'2387'5551ULL, 0x6518'5a4a'7349'2175ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x1444'6712'9861'5527ULL, 0x5982'0145'1410'2756ULL);
  __uint128_t arg4 = MakeUInt128(0x0068'9297'5024'6304ULL, 0x0173'5148'9194'5763ULL);
  auto [res2, fpsr2] = AsmSqrshrun2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x0068'9297'5024'6304ULL, 0xff14'ffff'ffff'00ffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftByRegisterImmInt16x8) {
  constexpr auto AsmSqshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqshl %0.8h, %2.8h, %3.8h");

  __uint128_t arg1 = 0U;
  __uint128_t arg2 = MakeUInt128(0xffdf'ffe0'ffe1'ffffULL, 0x0001'001f'0020'0021ULL);
  auto [res1, fpsr1] = AsmSqshl(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL);
  auto [res2, fpsr2] = AsmSqshl(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'0000'1999ULL, 0x6666'7fff'7fff'7fffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftByRegisterImmInt32x1) {
  constexpr auto AsmSqshl = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqshl %s0, %s2, %s3");

  __uint128_t res;
  uint32_t fpsr;
  __uint128_t arg1 = MakeUInt128(0x7480'7718'1155'5330ULL, 0x9098'8702'5505'2076ULL);

  std::tie(res, fpsr) = AsmSqshl(arg1, -33);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, -32);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, -31);
  ASSERT_EQ(res, MakeUInt128(0U, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, -1);
  ASSERT_EQ(res, MakeUInt128(0x08aa'a998ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, 0);
  ASSERT_EQ(res, MakeUInt128(0x1155'5330ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, 1);
  ASSERT_EQ(res, MakeUInt128(0x22aa'a660ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, 31);
  ASSERT_EQ(res, MakeUInt128(0x7fff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, 32);
  ASSERT_EQ(res, MakeUInt128(0x7fff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);

  std::tie(res, fpsr) = AsmSqshl(arg1, 33);
  ASSERT_EQ(res, MakeUInt128(0x7fff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftImmInt32x1) {
  constexpr auto AsmSqshl = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshl %s0, %s2, #20");

  __uint128_t arg1 = MakeUInt128(0x9724'6116'0000'0181ULL, 0x0003'5098'9286'4120ULL);
  auto [res1, fpsr1] = AsmSqshl(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x0000'0000'1810'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x4195'1635'5110'8763ULL, 0x2042'6761'2979'8265ULL);
  auto [res2, fpsr2] = AsmSqshl(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftImmInt32x4) {
  constexpr auto AsmSqshl = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshl %0.4s, %2.4s, #12");

  __uint128_t arg1 = MakeUInt128(0x0007'2568'0004'2011ULL, 0x0000'3135'0003'3555ULL);
  auto [res1, fpsr1] = AsmSqshl(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x7256'8000'4201'1000ULL, 0x0313'5000'3355'5000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0944'0319'0007'2034ULL, 0x8651'0105'6104'9872ULL);
  auto [res2, fpsr2] = AsmSqshl(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'7203'4000ULL, 0x8000'0000'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftImmInt64x1) {
  constexpr auto AsmSqshl = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshl %d0, %d2, #28");

  __uint128_t arg1 = MakeUInt128(0x0000'0007'7400'0539ULL, 0x2622'7603'2365'9751ULL);
  auto [res1, fpsr1] = AsmSqshl(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x7740'0053'9000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x9938'7149'9544'9137ULL, 0x3020'5184'3669'0767ULL);
  auto [res2, fpsr2] = AsmSqshl(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x8000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftUnsignedImmInt32x1) {
  constexpr auto AsmSqshlu = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshlu %s0, %s2, #4");

  __uint128_t arg1 = MakeUInt128(0x9704'0330'0186'2556ULL, 0x1473'3211'7771'1744ULL);
  auto [res1, fpsr1] = AsmSqshlu(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x1862'5560ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x3095'7601'9694'6490ULL, 0x8868'1545'2856'2134ULL);
  auto [res2, fpsr2] = AsmSqshlu(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x0000'0000ULL, 0U));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg3 = MakeUInt128(0x1335'0281'6088'4035ULL, 0x1781'4525'4196'4320ULL);
  auto [res3, fpsr3] = AsmSqshlu(arg3);
  ASSERT_EQ(res3, MakeUInt128(0xffff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingShiftLeftUnsignedImmInt32x4) {
  constexpr auto AsmSqshlu = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshlu %0.4s, %2.4s, #4");

  __uint128_t arg1 = MakeUInt128(0x0865'1745'0787'7133ULL, 0x0813'8752'0598'0941ULL);
  auto [res1, fpsr1] = AsmSqshlu(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x8651'7450'7877'1330ULL, 0x8138'7520'5980'9410ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x2174'2273'0035'2296ULL, 0x0080'8917'9705'0682ULL);
  auto [res2, fpsr2] = AsmSqshlu(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xffff'ffff'0352'2960ULL, 0x0808'9170'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightNarrowInt16x1) {
  constexpr auto AsmSqshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshrn %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x8887'8661'4762'f943ULL, 0x4140'1049'8889'9316ULL);
  auto [res1, fpsr1] = AsmSqshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x94U, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x0051'2076'7810'3588ULL, 0x6116'6020'2961'1936ULL);
  auto [res2, fpsr2] = AsmSqshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x7fU, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightNarrowInt16x8) {
  constexpr auto AsmSqshrn = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshrn %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0625'0516'0434'0253ULL, 0x0299'0286'0267'0568ULL);
  auto [res1, fpsr1] = AsmSqshrn(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x2928'2656'6251'4325ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x2405'8060'0564'2114ULL, 0x9386'4368'6422'4724ULL);
  auto [res2, fpsr2] = AsmSqshrn(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x807f'7f7f'7f80'567fULL, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightNarrowInt16x8Upper) {
  constexpr auto AsmSqshrn2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqshrn2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0367'0347'0410'0536ULL, 0x0175'0648'0300'0078ULL);
  __uint128_t arg2 = MakeUInt128(0x3494'8192'6268'1110ULL, 0x7399'4825'0607'3949ULL);
  auto [res1, fpsr1] = AsmSqshrn2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x3494'8192'6268'1110ULL, 0x1764'3007'3634'4153ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x4641'0745'0167'3719ULL, 0x0483'1096'7671'1344ULL);
  auto [res2, fpsr2] = AsmSqshrn2(arg3, arg2);
  ASSERT_EQ(res2, MakeUInt128(0x3494'8192'6268'1110ULL, 0x487f'7f7f'7f74'167fULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightUnsignedNarrowInt16x1) {
  constexpr auto AsmSqshrun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshrun %b0, %h2, #4");

  __uint128_t arg1 = MakeUInt128(0x9143'6114'3992'0063ULL, 0x8005'0832'1409'8760ULL);
  auto [res1, fpsr1] = AsmSqshrun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x06U, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x3815'1745'7125'9975ULL, 0x4953'5802'3998'3146ULL);
  auto [res2, fpsr2] = AsmSqshrun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0x00U, 0U));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg3 = MakeUInt128(0x4599'3093'2485'1025ULL, 0x1682'9446'7260'6661ULL);
  auto [res3, fpsr3] = AsmSqshrun(arg3);
  ASSERT_EQ(res3, MakeUInt128(0xffU, 0U));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightUnsignedNarrowInt16x8) {
  constexpr auto AsmSqshrun = ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG("sqshrun %0.8b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0911'0664'0834'0874ULL, 0x0800'0741'0725'0670ULL);
  auto [res1, fpsr1] = AsmSqshrun(arg1);
  ASSERT_EQ(res1, MakeUInt128(0x8074'7267'9166'8387ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg2 = MakeUInt128(0x4792'2583'1912'9415ULL, 0x7390'8091'4383'1384ULL);
  auto [res2, fpsr2] = AsmSqshrun(arg2);
  ASSERT_EQ(res2, MakeUInt128(0xff00'ffff'ffff'ff00ULL, 0U));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingShiftRightUnsignedNarrowInt16x8Upper) {
  constexpr auto AsmSqshrun2 = ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG("sqshrun2 %0.16b, %2.8h, #4");

  __uint128_t arg1 = MakeUInt128(0x0625'0821'0174'0415ULL, 0x0233'0749'0396'0353ULL);
  __uint128_t arg2 = MakeUInt128(0x0136'1786'5367'3760ULL, 0x6421'6677'8137'7399ULL);
  auto [res1, fpsr1] = AsmSqshrun2(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x0136'1786'5367'3760ULL, 0x2374'3935'6282'1741ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x4295'8105'4565'1083ULL, 0x1046'2972'8293'7584ULL);
  __uint128_t arg4 = MakeUInt128(0x1611'6253'2562'5165ULL, 0x7249'8078'4920'9989ULL);
  auto [res2, fpsr2] = AsmSqshrun2(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x1611'6253'2562'5165ULL, 0xffff'00ff'ff00'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingSubtractInt32x1) {
  constexpr auto AsmSqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqsub %s0, %s2, %s3");

  __uint128_t arg1 = MakeUInt128(0x3178'5348'7076'0322ULL, 0x1982'9705'7975'1191ULL);
  __uint128_t arg2 = MakeUInt128(0x4405'1099'4235'8830ULL, 0x3454'6353'4923'4982ULL);
  auto [res1, fpsr1] = AsmSqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2e40'7af2ULL, 0U));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x1423'6964'8308'6410ULL, 0x2592'8874'5799'9322ULL);
  __uint128_t arg4 = MakeUInt128(0x3749'5519'1221'9519ULL, 0x0342'4452'3075'3513ULL);
  auto [res2, fpsr2] = AsmSqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8000'0000ULL, 0U));
  ASSERT_Q_BIT(fpsr2);

  __uint128_t arg5 = MakeUInt128(0x3083'5088'7958'4152ULL, 0x1489'9127'6106'5137ULL);
  __uint128_t arg6 = MakeUInt128(0x4153'9435'8072'1139ULL, 0x0328'5749'1876'9094ULL);
  auto [res3, fpsr3] = AsmSqsub(arg5, arg6);
  ASSERT_EQ(res3, MakeUInt128(0x7fff'ffffULL, 0U));
  ASSERT_Q_BIT(fpsr3);
}

TEST(Arm64InsnTest, SignedSaturatingSubtractInt32x4) {
  constexpr auto AsmSqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqsub %0.4s, %2.4s, %3.4s");

  __uint128_t arg1 = MakeUInt128(0x4485'6809'7756'9630ULL, 0x3129'5887'1916'1129ULL);
  __uint128_t arg2 = MakeUInt128(0x2946'8188'4936'3386ULL, 0x4739'2747'6012'2696ULL);
  auto [res1, fpsr1] = AsmSqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x1b3e'e681'2e20'62aaULL, 0xe9f0'3140'b903'ea93ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x9304'1271'0072'7784ULL, 0x9301'5550'3889'5360ULL);
  __uint128_t arg4 = MakeUInt128(0x3382'6192'9343'7970ULL, 0x8187'4320'9499'1415ULL);
  auto [res2, fpsr2] = AsmSqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x8000'0000'6d2e'fe14ULL, 0x117a'1230'7fff'ffffULL));
  ASSERT_Q_BIT(fpsr2);
}

TEST(Arm64InsnTest, SignedSaturatingSubtractInt64x1) {
  constexpr auto AsmSqsub = ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG("sqsub %d0, %d2, %d3");

  __uint128_t arg1 = MakeUInt128(0x4416'1252'2319'6943ULL, 0x4712'0641'7375'4912ULL);
  __uint128_t arg2 = MakeUInt128(0x1635'7008'5736'9439ULL, 0x7305'9797'0971'9726ULL);
  auto [res1, fpsr1] = AsmSqsub(arg1, arg2);
  ASSERT_EQ(res1, MakeUInt128(0x2de0'a249'cbe2'd50aULL, 0x0000'0000'0000'0000ULL));
  ASSERT_NO_Q_BIT(fpsr1);

  __uint128_t arg3 = MakeUInt128(0x7862'7664'9024'2516ULL, 0x1990'2774'7109'0335ULL);
  __uint128_t arg4 = MakeUInt128(0x9333'0930'4948'3805ULL, 0x9785'6628'8447'8744ULL);
  auto [res2, fpsr2] = AsmSqsub(arg3, arg4);
  ASSERT_EQ(res2, MakeUInt128(0x7fff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_Q_BIT(fpsr2);
}

}  // namespace
