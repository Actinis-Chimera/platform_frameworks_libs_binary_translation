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

TEST(Arm64InsnTest, AbsoluteCompareGreaterThanEqualF32x4) {
  constexpr auto AsmFacge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facge %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t arg2 = MakeF32x4(1.0f, -1.0f, -7.0f, 2.0f);
  ASSERT_EQ(AsmFacge(arg1, arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, AbsoluteCompareGreaterThanF32) {
  constexpr auto AsmFacgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facgt %s0, %s1, %s2");
  ASSERT_EQ(AsmFacgt(std::bit_cast<uint32_t>(-3.0f), std::bit_cast<uint32_t>(1.0f)),
            0xffff'ffffULL);
  ASSERT_EQ(AsmFacgt(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(-1.0f)),
            0x0000'0000ULL);
  ASSERT_EQ(AsmFacgt(std::bit_cast<uint32_t>(3.0f), std::bit_cast<uint32_t>(-7.0f)),
            0x0000'0000ULL);
}

TEST(Arm64InsnTest, AbsoluteCompareGreaterThanF32x4) {
  constexpr auto AsmFacgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facgt %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 1.0f, 3.0f, 4.0f);
  __uint128_t arg2 = MakeF32x4(1.0f, -1.0f, -7.0f, 2.0f);
  ASSERT_EQ(AsmFacgt(arg1, arg2), MakeUInt128(0x0000'0000'ffff'ffffULL, 0xffff'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, AbsoluteCompareGreaterThanOrEqualF32) {
  constexpr auto AsmFacge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("facge %s0, %s1, %s2");
  ASSERT_EQ(AsmFacge(std::bit_cast<uint32_t>(-3.0f), std::bit_cast<uint32_t>(1.0f)),
            0xffff'ffffULL);
  ASSERT_EQ(AsmFacge(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(-1.0f)),
            0xffff'ffffULL);
  ASSERT_EQ(AsmFacge(std::bit_cast<uint32_t>(3.0f), std::bit_cast<uint32_t>(-7.0f)),
            0x0000'0000ULL);
}

TEST(Arm64InsnTest, CompareEqualF32) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmeq %s0, %s1, %s2");
  uint32_t two = std::bit_cast<uint32_t>(2.0f);
  uint32_t six = std::bit_cast<uint32_t>(6.0f);
  ASSERT_EQ(AsmFcmeq(two, six), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmeq(two, two), 0xffff'ffffULL);
  ASSERT_EQ(AsmFcmeq(kDefaultNaN32AsInteger, two), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmeq(two, kDefaultNaN32AsInteger), 0x0000'0000ULL);
}

TEST(Arm64InsnTest, CompareEqualF32x4) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmeq %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 2.0f, -8.0f, 5.0f);
  __uint128_t res = AsmFcmeq(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareEqualF64) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmeq %d0, %d1, %d2");
  uint64_t two = std::bit_cast<uint64_t>(2.0);
  uint64_t six = std::bit_cast<uint64_t>(6.0);
  ASSERT_EQ(AsmFcmeq(two, six), 0x0000'0000'0000'0000ULL);
  ASSERT_EQ(AsmFcmeq(two, two), 0xffff'ffff'ffff'ffffULL);
  ASSERT_EQ(AsmFcmeq(kDefaultNaN64AsInteger, two), 0x0000'0000'0000'0000ULL);
  ASSERT_EQ(AsmFcmeq(two, kDefaultNaN64AsInteger), 0x0000'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, CompareEqualF64x2) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmeq %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 2.0);
  __uint128_t res = AsmFcmeq(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0xffff'ffff'ffff'ffffULL));
  arg1 = MakeF64x2(7.0, -0.0);
  arg2 = MakeF64x2(-8.0, 5.0);
  res = AsmFcmeq(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareEqualInt16x4) {
  __uint128_t op1 = MakeUInt128(0x4444'3333'2222'1111ULL, 0);
  __uint128_t op2 = MakeUInt128(0x8888'3333'0000'1111ULL, 0);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmeq %0.4h, %1.4h, %2.4h")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0x0000'ffff'0000'ffffULL, 0));
}

TEST(Arm64InsnTest, CompareEqualInt64x1) {
  constexpr auto AsmCmeq = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmeq %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0x8297'4555'7067'4983ULL, 0x8505'4945'8858'6926ULL);
  __uint128_t arg2 = MakeUInt128(0x0665'4991'1988'1834ULL, 0x7977'5356'6369'8074ULL);
  __uint128_t arg3 = MakeUInt128(0x8297'4555'7067'4983ULL, 0x1452'4919'2173'2172ULL);
  ASSERT_EQ(AsmCmeq(arg1, arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmeq(arg1, arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareEqualInt8x16) {
  __uint128_t op1 = MakeUInt128(0x9375'1957'7818'5778ULL, 0x0532'1712'2680'6613ULL);
  __uint128_t op2 = MakeUInt128(0x9371'5957'7881'5787ULL, 0x0352'1721'2606'8613ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmeq %0.16b, %1.16b, %2.16b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0xff00'00ff'ff00'ff00ULL, 0x0000'ff00'ff00'00ffULL));
}

TEST(Arm64InsnTest, CompareEqualInt8x8) {
  __uint128_t op1 = MakeUInt128(0x9375'1957'7818'5778ULL, 0x0532'1712'2680'6613ULL);
  __uint128_t op2 = MakeUInt128(0x9371'5957'7881'5787ULL, 0x0352'1721'2606'8613ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmeq %0.8b, %1.8b, %2.8b")(op1, op2);
  ASSERT_EQ(rd, MakeUInt128(0xff00'00ff'ff00'ff00ULL, 0));
}

TEST(Arm64InsnTest, CompareEqualZeroF32) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmeq %s0, %s1, #0");
  ASSERT_EQ(AsmFcmeq(std::bit_cast<uint32_t>(0.0f)), 0xffff'ffffULL);
  ASSERT_EQ(AsmFcmeq(std::bit_cast<uint32_t>(4.0f)), 0x0000'0000ULL);
}

TEST(Arm64InsnTest, CompareEqualZeroF32x4) {
  constexpr auto AsmFcmeq = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmeq %0.4s, %1.4s, #0");
  __uint128_t arg = MakeF32x4(-3.0f, 0.0f, 7.0f, 1.0f);
  __uint128_t res = AsmFcmeq(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareEqualZeroInt64x1) {
  constexpr auto AsmCmeq = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmeq %d0, %d1, #0");
  __uint128_t arg1 = MakeUInt128(0x6517'1667'7667'2793ULL, 0x0354'8515'4204'0238ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x1746'0892'3283'9170ULL);
  ASSERT_EQ(AsmCmeq(arg1), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmeq(arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareEqualZeroInt8x16) {
  __uint128_t op = MakeUInt128(0x0000'5555'0033'2200ULL, 0x0000'0000'7700'1100ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmeq %0.16b, %1.16b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xffff'0000'ff00'00ffULL, 0xffff'ffff'00ff'00ffULL));
}

TEST(Arm64InsnTest, CompareEqualZeroInt8x8) {
  __uint128_t op = MakeUInt128(0x0011'2233'0000'aaaaULL, 0xdead'beef'0000'cafeULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmeq %0.8b, %1.8b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xff00'0000'ffff'0000ULL, 0));
}

TEST(Arm64InsnTest, CompareGreaterEqualF32) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmge %s0, %s1, %s2");
  uint32_t two = std::bit_cast<uint32_t>(2.0f);
  uint32_t six = std::bit_cast<uint32_t>(6.0f);
  ASSERT_EQ(AsmFcmge(two, six), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmge(two, two), 0xffff'ffffULL);
  ASSERT_EQ(AsmFcmge(six, two), 0xffff'ffffULL);
  ASSERT_EQ(AsmFcmge(kDefaultNaN32AsInteger, two), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmge(two, kDefaultNaN32AsInteger), 0x0000'0000ULL);
}

TEST(Arm64InsnTest, CompareGreaterEqualF32x4) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmge %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 2.0f, -8.0f, 5.0f);
  __uint128_t res = AsmFcmge(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'ffff'ffffULL));
}

TEST(Arm64InsnTest, CompareGreaterEqualF64) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmge %d0, %d1, %d2");
  uint64_t two = std::bit_cast<uint64_t>(2.0);
  uint64_t six = std::bit_cast<uint64_t>(6.0);
  ASSERT_EQ(AsmFcmge(two, six), 0x0000'0000'0000'0000ULL);
  ASSERT_EQ(AsmFcmge(two, two), 0xffff'ffff'ffff'ffffULL);
  ASSERT_EQ(AsmFcmge(six, two), 0xffff'ffff'ffff'ffffULL);
  ASSERT_EQ(AsmFcmge(kDefaultNaN64AsInteger, two), 0x0000'0000'0000'0000ULL);
  ASSERT_EQ(AsmFcmge(two, kDefaultNaN64AsInteger), 0x0000'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, CompareGreaterEqualF64x2) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fcmge %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 2.0);
  __uint128_t res = AsmFcmge(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0xffff'ffff'ffff'ffffULL));
  arg1 = MakeF64x2(7.0, -0.0);
  arg2 = MakeF64x2(-8.0, 5.0);
  res = AsmFcmge(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterEqualInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x4391'9628'3887'0543ULL, 0x6777'4322'4276'8091ULL);
  __uint128_t arg2 = MakeUInt128(0x4391'8385'4831'8875ULL, 0x0142'4322'0899'5068ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmge %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'ffffULL, 0xffff'ffff'ffff'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterInt64x1) {
  constexpr auto AsmCmgt = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmgt %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0x1976'6685'5923'3565ULL, 0x4639'1383'6318'5745ULL);
  __uint128_t arg2 = MakeUInt128(0x3474'9407'8488'4423ULL, 0x7721'7515'4334'2603ULL);
  __uint128_t arg3 = MakeUInt128(0x1976'6685'5923'3565ULL, 0x8183'1963'7637'0761ULL);
  __uint128_t arg4 = MakeUInt128(0x9243'5301'3677'6310ULL, 0x8491'3516'1564'2269ULL);
  ASSERT_EQ(AsmCmgt(arg1, arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmgt(arg1, arg3), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmgt(arg1, arg4), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterThanEqualInt64x1) {
  constexpr auto AsmCmge = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmge %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0x1009'3913'6913'8107ULL, 0x2581'3781'3578'9400ULL);
  __uint128_t arg2 = MakeUInt128(0x5890'9395'6881'4856ULL, 0x0263'2243'9372'6562ULL);
  __uint128_t arg3 = MakeUInt128(0x1009'3913'6913'8107ULL, 0x5511'9958'1831'9637ULL);
  __uint128_t arg4 = MakeUInt128(0x9427'1410'0939'1369ULL, 0x1381'0725'8137'8135ULL);
  ASSERT_EQ(AsmCmge(arg1, arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmge(arg1, arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmge(arg1, arg4), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterThanEqualZeroInt64x1) {
  constexpr auto AsmCmge = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmge %d0, %d1, #0");
  __uint128_t arg1 = MakeUInt128(0x5562'1167'1546'8484ULL, 0x7780'3944'7569'7980ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x3548'4875'6252'9875ULL);
  __uint128_t arg3 = MakeUInt128(0x9212'3661'6890'2596ULL, 0x2730'4306'7931'6531ULL);
  ASSERT_EQ(AsmCmge(arg1), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmge(arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmge(arg3), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterThanEqualZeroInt8x16) {
  __uint128_t op = MakeUInt128(0x00ff'0102'7ffe'8002ULL, 0x80ff'fe7f'7e02'0100ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmge %0.16b, %1.16b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xff00'ffff'ff00'00ffULL, 0x0000'00ff'ffff'ffffULL));
}

TEST(Arm64InsnTest, CompareGreaterThanEqualZeroInt8x8) {
  __uint128_t op = MakeUInt128(0x0001'027f'80fe'ff00ULL, 0x0011'2233'4455'6677ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmge %0.8b, %1.8b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xffff'ffff'0000'00ffULL, 0));
}

TEST(Arm64InsnTest, CompareGreaterThanInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9789'3890'0185'2956ULL, 0x9196'7804'5544'8285ULL);
  __uint128_t arg2 = MakeUInt128(0x7269'3890'8179'5897ULL, 0x5469'3992'6421'8285);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmgt %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'0000ULL, 0x0000'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareGreaterThanInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'ffff'ffffULL, 0xffff'ffff'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'ffff'ffffULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmgt %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'ffff'ffffULL));
}

TEST(Arm64InsnTest, CompareGreaterThanOrEqualZeroF32) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmge %s0, %s1, #0");
  ASSERT_EQ(AsmFcmge(std::bit_cast<uint32_t>(-1.0f)), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmge(std::bit_cast<uint32_t>(0.0f)), 0xffff'ffffULL);
  ASSERT_EQ(AsmFcmge(std::bit_cast<uint32_t>(1.0f)), 0xffff'ffffULL);
}

TEST(Arm64InsnTest, CompareGreaterThanOrEqualZeroF32x4) {
  constexpr auto AsmFcmge = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmge %0.4s, %1.4s, #0");
  __uint128_t arg = MakeF32x4(-3.0f, 0.0f, 7.0f, 1.0f);
  __uint128_t res = AsmFcmge(arg);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'0000ULL, 0xffff'ffff'ffff'ffffULL));
}

TEST(Arm64InsnTest, CompareGreaterThanZeroF32) {
  constexpr auto AsmFcmgt = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmgt %s0, %s1, #0");
  ASSERT_EQ(AsmFcmgt(std::bit_cast<uint32_t>(-1.0f)), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmgt(std::bit_cast<uint32_t>(0.0f)), 0x0000'0000ULL);
  ASSERT_EQ(AsmFcmgt(std::bit_cast<uint32_t>(1.0f)), 0xffff'ffffULL);
}

TEST(Arm64InsnTest, CompareGreaterThanZeroF32x4) {
  constexpr auto AsmFcmgt = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fcmgt %0.4s, %1.4s, #0");
  __uint128_t arg = MakeF32x4(-3.0f, 0.0f, 7.0f, 1.0f);
  __uint128_t res = AsmFcmgt(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0000ULL, 0xffff'ffff'ffff'ffffULL));
}

TEST(Arm64InsnTest, CompareGreaterThanZeroInt8x16) {
  __uint128_t op = MakeUInt128(0x807f'ff00'017e'fe02ULL, 0xff7f'8000'0102'fe02ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmgt %0.16b, %1.16b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0x00ff'0000'ffff'00ffULL, 0x00ff'0000'ffff'00ffULL));
}

TEST(Arm64InsnTest, CompareGreaterThanZeroInt8x8) {
  __uint128_t op = MakeUInt128(0x00ff'7f80'017e'fe00ULL, 0x0000'cafe'dead'beefULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmgt %0.8b, %1.8b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0x0000'ff00'ffff'0000ULL, 0));
}

TEST(Arm64InsnTest, CompareGreaterZeroInt64x1) {
  constexpr auto AsmCmgt = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmgt %d0, %d1, #0");
  __uint128_t arg1 = MakeUInt128(0x6517'1667'7667'2793ULL, 0x0354'8515'4204'0238ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x6174'5997'0567'4507ULL);
  __uint128_t arg3 = MakeUInt128(0x9592'0576'6827'8967ULL, 0x7644'5318'4040'4185ULL);
  ASSERT_EQ(AsmCmgt(arg1), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmgt(arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmgt(arg3), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareHigherInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x6517'1667'7667'2793ULL, 0x0354'8515'4204'0238ULL);
  __uint128_t arg2 = MakeUInt128(0x2057'1667'7896'7764ULL, 0x4531'8404'4204'5540ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhi %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'0000'0000'0000ULL, 0x0000'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareHigherInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'ffff'ffffULL, 0xffff'ffff'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0xffff'ffff'0000'0000ULL, 0x0000'0000'ffff'ffffULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhi %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'ffff'ffffULL, 0xffff'ffff'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareHigherInt64x1) {
  constexpr auto AsmCmhi = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhi %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0x1009'3913'6913'8107ULL, 0x2581'3781'3578'9400ULL);
  __uint128_t arg2 = MakeUInt128(0x0759'1672'9700'7850ULL, 0x5807'1718'6381'0549ULL);
  __uint128_t arg3 = MakeUInt128(0x1009'3913'6913'8107ULL, 0x6026'3224'3937'2656ULL);
  __uint128_t arg4 = MakeUInt128(0x9087'8395'2324'5323ULL, 0x7896'0298'4166'9225ULL);
  ASSERT_EQ(AsmCmhi(arg1, arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmhi(arg1, arg3), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmhi(arg1, arg4), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareHigherSameInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x4599'7056'7450'7183ULL, 0x3206'5034'5566'4403ULL);
  __uint128_t arg2 = MakeUInt128(0x4264'7056'3388'1880ULL, 0x3206'6121'6896'0504ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhs %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'0000'0000'ffffULL));
}

TEST(Arm64InsnTest, CompareHigherSameInt64x1) {
  constexpr auto AsmCmhs = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmhs %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0x3529'5661'3978'8848ULL, 0x6050'9786'0859'5701ULL);
  __uint128_t arg2 = MakeUInt128(0x1769'8458'7581'0446ULL, 0x6283'9988'0600'6162ULL);
  __uint128_t arg3 = MakeUInt128(0x3529'5661'3978'8848ULL, 0x9001'8529'5691'9678ULL);
  __uint128_t arg4 = MakeUInt128(0x9628'3887'0543'6777ULL, 0x4322'4276'8091'3236ULL);
  ASSERT_EQ(AsmCmhs(arg1, arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmhs(arg1, arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmhs(arg1, arg4), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareLessThanEqualZeroInt64x1) {
  constexpr auto AsmCmle = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmle %d0, %d1, #0");
  __uint128_t arg1 = MakeUInt128(0x3643'2964'0633'5728ULL, 0x1070'7887'5816'4043ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x5865'7202'2763'7840ULL);
  __uint128_t arg3 = MakeUInt128(0x8694'3468'2859'0066ULL, 0x6408'0631'4077'7577ULL);
  ASSERT_EQ(AsmCmle(arg1), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmle(arg2), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmle(arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CompareLessThanEqualZeroInt8x16) {
  __uint128_t op = MakeUInt128(0x80ff'fe7f'7e02'0100ULL, 0x00ff'0102'7ffe'8002ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmle %0.16b, %1.16b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xffff'ff00'0000'00ffULL, 0xffff'0000'00ff'ff00ULL));
}

TEST(Arm64InsnTest, CompareLessThanEqualZeroInt8x8) {
  __uint128_t op = MakeUInt128(0x00ff'fe80'7f02'0100ULL, 0x00aa'bbcc'ddee'ff00ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmle %0.8b, %1.8b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xffff'ffff'0000'00ffULL, 0));
}

TEST(Arm64InsnTest, CompareLessThanZeroInt8x16) {
  __uint128_t op = MakeUInt128(0xff00'017f'fe02'0180ULL, 0x0001'027e'7ffe'ff80ULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmlt %0.16b, %1.16b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0xff00'0000'ff00'00ffULL, 0x0000'0000'00ff'ffffULL));
}

TEST(Arm64InsnTest, CompareLessThanZeroInt8x8) {
  __uint128_t op = MakeUInt128(0x0002'017e'7fff'8000ULL, 0x0011'0022'0000'ffffULL);
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmlt %0.8b, %1.8b, #0")(op);
  ASSERT_EQ(rd, MakeUInt128(0x0000'0000'00ff'ff00ULL, 0));
}

TEST(Arm64InsnTest, CompareLessZeroInt64x1) {
  constexpr auto AsmCmlt = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cmlt %d0, %d1, #0");
  __uint128_t arg1 = MakeUInt128(0x4784'2645'6763'3881ULL, 0x8807'5656'1216'8960ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x8955'9999'1120'9916ULL);
  __uint128_t arg3 = MakeUInt128(0x9364'6101'7568'5060ULL, 0x1671'4535'4315'8148ULL);
  ASSERT_EQ(AsmCmlt(arg1), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmlt(arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmlt(arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, TestInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x5999'9112'0991'6464ULL, 0x6441'1918'5682'7700ULL);
  __uint128_t arg2 = MakeUInt128(0x6101'7568'5060'1671ULL, 0x4535'4315'8148'0105ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmtst %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xffff'ffff'0000'ffffULL, 0xffff'ffff'0000'ffffULL));
}

TEST(Arm64InsnTest, TestInt64x1) {
  constexpr auto AsmCmtst = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("cmtst %d0, %d1, %d2");
  __uint128_t arg1 = MakeUInt128(0xaaaa'aaaa'5555'5555ULL, 0x7698'3854'8318'8750ULL);
  __uint128_t arg2 = MakeUInt128(0x5555'5555'aaaa'aaaaULL, 0x1429'3890'8995'0685ULL);
  __uint128_t arg3 = MakeUInt128(0xaa00'aa00'5500'5500ULL, 0x4530'7651'1680'3337ULL);
  ASSERT_EQ(AsmCmtst(arg1, arg2), MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  ASSERT_EQ(AsmCmtst(arg1, arg3), MakeUInt128(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'0000ULL));
}

}  // namespace
