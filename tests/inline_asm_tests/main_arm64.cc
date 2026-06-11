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

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 1

TEST(Arm64InsnTest, AbsF32) {
  uint32_t arg = 0xc127'3333U;  // -10.45 in float
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fabs %s0, %s1")(arg);
  ASSERT_EQ(res, MakeUInt128(0x4127'3333ULL, 0U));  // 10.45 in float
}

TEST(Arm64InsnTest, AbsF32x4) {
  constexpr auto AsmFabs = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fabs %0.4s, %1.4s");
  __uint128_t arg = MakeF32x4(-0.0f, 0.0f, 3.0f, -7.0f);
  ASSERT_EQ(AsmFabs(arg), MakeF32x4(0.0f, 0.0f, 3.0f, 7.0f));
}

TEST(Arm64InsnTest, AbsF64) {
  uint64_t arg = 0xc03d'e8f5'c28f'5c29ULL;  // -29.91 in double
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fabs %d0, %d1")(arg);
  ASSERT_EQ(res, MakeUInt128(0x403d'e8f5'c28f'5c29ULL, 0U));  // 29.91 in double
}

TEST(Arm64InsnTest, AbsF64x2) {
  constexpr auto AsmFabs = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fabs %0.2d, %1.2d");
  __uint128_t arg = MakeF64x2(-0.0, 3.0);
  ASSERT_EQ(AsmFabs(arg), MakeF64x2(0.0, 3.0));
}

TEST(Arm64InsnTest, AbsInt64x1) {
  __uint128_t arg = MakeUInt128(0xffff'ffff'ffff'fffdULL, 0xdead'beef'0123'4567ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %d0, %d1")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0003ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AbsInt8x8) {
  __uint128_t arg = MakeUInt128(0x0001'027e'7f80'81ffULL, 0x0123'4567'89ab'cdefULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0001'027e'7f80'7f01ULL, 0x0ULL));
}

TEST(Arm64InsnTest, AesDecode) {
  // Check that it's opposite to AesEncode with extra XORs.
  __uint128_t arg = MakeUInt128(0x16ea'82ee'eaf5'eeeeULL, 0xf5ea'eeee'ea16'ee82ULL);
  __uint128_t key = MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0xeeee'ffff'0000'9999ULL);
  arg ^= key;
  constexpr auto AesD = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("aesd %0.16b, %1.16b");
  ASSERT_EQ(AesD(key, arg) ^ key, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
}

TEST(Arm64InsnTest, AesEncode) {
  __uint128_t arg = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  __uint128_t key = MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0xeeee'ffff'0000'9999ULL);
  constexpr auto AesE = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("aese %0.16b, %1.16b");
  ASSERT_EQ(AesE(key, arg), MakeUInt128(0x16ea'82ee'eaf5'eeeeULL, 0xf5ea'eeee'ea16'ee82ULL));
}

TEST(Arm64InsnTest, AesInverseMixColumns) {
  __uint128_t arg = MakeUInt128(0x7711'4422'dd33'aa44ULL, 0x3355'0066'9277'6d88ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("aesimc %0.16b, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
}

TEST(Arm64InsnTest, AesMixColumns) {
  __uint128_t arg = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("aesmc %0.16b, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x7711'4422'dd33'aa44ULL, 0x3355'0066'9277'6d88ULL));
}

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

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 1

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 2

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 2

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 3

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 3

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 4

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 4

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 5

TEST(Arm64InsnTest, AsmRoundCurrentModeF32) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %s0, %s1");
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.25f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.75f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(8.00f));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.25f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.75f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.75f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.25f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.25f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.75f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(8.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.25f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.75f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(7.00f));
#endif
}

TEST(Arm64InsnTest, AsmRoundCurrentModeF32x4) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %0.4s, %1.4s");
  __uint128_t arg1 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrinti(arg1, kFpcrRModeTieEven), MakeF32x4(-8.00f, -7.00f, -6.00f, -6.00f));
  __uint128_t arg2 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrinti(arg2, kFpcrRModeTieEven), MakeF32x4(6.00f, 6.00f, 7.00f, 8.00f));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  __uint128_t arg3 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrinti(arg3, kFpcrRModeNegInf), MakeF32x4(-8.00f, -7.00f, -7.00f, -7.00f));
  __uint128_t arg4 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrinti(arg4, kFpcrRModeNegInf), MakeF32x4(6.00f, 6.00f, 6.00f, 7.00f));
  __uint128_t arg5 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrinti(arg5, kFpcrRModePosInf), MakeF32x4(-7.00f, -6.00f, -6.00f, -6.00f));
  __uint128_t arg6 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrinti(arg6, kFpcrRModePosInf), MakeF32x4(7.00f, 7.00f, 7.00f, 8.00f));
  __uint128_t arg7 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrinti(arg7, kFpcrRModeZero), MakeF32x4(-7.00f, -6.00f, -6.00f, -6.00f));
  __uint128_t arg8 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrinti(arg8, kFpcrRModeZero), MakeF32x4(6.00f, 6.00f, 6.00f, 7.00f));
#endif
}

TEST(Arm64InsnTest, AsmRoundCurrentModeF64) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %d0, %d1");
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.75), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.25), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.25), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.75), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(8.00));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.75), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.25), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.25), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.75), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.75), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.25), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.25), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.75), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(8.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.75), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.25), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.25), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.75), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(7.00));
#endif
}

TEST(Arm64InsnTest, AsmRoundCurrentModeF64x2) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %0.2d, %1.2d");
  __uint128_t arg1 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrinti(arg1, kFpcrRModeTieEven), MakeF64x2(-8.00, -7.00));
  __uint128_t arg2 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrinti(arg2, kFpcrRModeTieEven), MakeF64x2(-6.00, -6.00));
  __uint128_t arg3 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrinti(arg3, kFpcrRModeTieEven), MakeF64x2(6.00, 6.00));
  __uint128_t arg4 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrinti(arg4, kFpcrRModeTieEven), MakeF64x2(7.00, 8.00));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  __uint128_t arg5 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrinti(arg5, kFpcrRModeNegInf), MakeF64x2(-8.00, -7.00));
  __uint128_t arg6 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrinti(arg6, kFpcrRModeNegInf), MakeF64x2(-7.00, -7.00));
  __uint128_t arg7 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrinti(arg7, kFpcrRModeNegInf), MakeF64x2(6.00, 6.00));
  __uint128_t arg8 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrinti(arg8, kFpcrRModeNegInf), MakeF64x2(6.00, 7.00));
  __uint128_t arg9 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrinti(arg9, kFpcrRModePosInf), MakeF64x2(-7.00, -6.00));
  __uint128_t arg10 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrinti(arg10, kFpcrRModePosInf), MakeF64x2(-6.00, -6.00));
  __uint128_t arg11 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrinti(arg11, kFpcrRModePosInf), MakeF64x2(7.00, 7.00));
  __uint128_t arg12 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrinti(arg12, kFpcrRModePosInf), MakeF64x2(7.00, 8.00));
  __uint128_t arg13 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrinti(arg13, kFpcrRModeZero), MakeF64x2(-7.00, -6.00));
  __uint128_t arg14 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrinti(arg14, kFpcrRModeZero), MakeF64x2(-6.00, -6.00));
  __uint128_t arg15 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrinti(arg15, kFpcrRModeZero), MakeF64x2(6.00, 6.00));
  __uint128_t arg16 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrinti(arg16, kFpcrRModeZero), MakeF64x2(6.00, 7.00));
#endif
}

TEST(Arm64InsnTest, AsmRoundExactF32) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %s0, %s1");
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.25f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.75f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(8.00f));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.25f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.75f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.75f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.25f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.25f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.75f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(8.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.75f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.25f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.25f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.75f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(7.00f));
#endif
}

TEST(Arm64InsnTest, AsmRoundExactF32x4) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %0.4s, %1.4s");
  __uint128_t arg1 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrintx(arg1, kFpcrRModeTieEven), MakeF32x4(-8.00f, -7.00f, -6.00f, -6.00f));
  __uint128_t arg2 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrintx(arg2, kFpcrRModeTieEven), MakeF32x4(6.00f, 6.00f, 7.00f, 8.00f));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  __uint128_t arg3 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrintx(arg3, kFpcrRModeNegInf), MakeF32x4(-8.00f, -7.00f, -7.00f, -7.00f));
  __uint128_t arg4 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrintx(arg4, kFpcrRModeNegInf), MakeF32x4(6.00f, 6.00f, 6.00f, 7.00f));
  __uint128_t arg5 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrintx(arg5, kFpcrRModePosInf), MakeF32x4(-7.00f, -6.00f, -6.00f, -6.00f));
  __uint128_t arg6 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrintx(arg6, kFpcrRModePosInf), MakeF32x4(7.00f, 7.00f, 7.00f, 8.00f));
  __uint128_t arg7 = MakeF32x4(-7.50f, -6.75f, -6.50f, -6.25f);
  ASSERT_EQ(AsmFrintx(arg7, kFpcrRModeZero), MakeF32x4(-7.00f, -6.00f, -6.00f, -6.00f));
  __uint128_t arg8 = MakeF32x4(6.25f, 6.50f, 6.75f, 7.50f);
  ASSERT_EQ(AsmFrintx(arg8, kFpcrRModeZero), MakeF32x4(6.00f, 6.00f, 6.00f, 7.00f));
#endif
}

TEST(Arm64InsnTest, AsmRoundExactF64) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %d0, %d1");
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.75), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.25), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.25), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.75), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(8.00));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.75), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.25), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.25), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.75), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.75), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.25), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.25), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.75), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(8.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.75), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.25), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.25), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.75), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(7.00));
#endif
}

TEST(Arm64InsnTest, AsmRoundExactF64x2) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %0.2d, %1.2d");
  __uint128_t arg1 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrintx(arg1, kFpcrRModeTieEven), MakeF64x2(-8.00, -7.00));
  __uint128_t arg2 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrintx(arg2, kFpcrRModeTieEven), MakeF64x2(-6.00, -6.00));
  __uint128_t arg3 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrintx(arg3, kFpcrRModeTieEven), MakeF64x2(6.00, 6.00));
  __uint128_t arg4 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrintx(arg4, kFpcrRModeTieEven), MakeF64x2(7.00, 8.00));
#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
  __uint128_t arg5 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrintx(arg5, kFpcrRModeNegInf), MakeF64x2(-8.00, -7.00));
  __uint128_t arg6 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrintx(arg6, kFpcrRModeNegInf), MakeF64x2(-7.00, -7.00));
  __uint128_t arg7 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrintx(arg7, kFpcrRModeNegInf), MakeF64x2(6.00, 6.00));
  __uint128_t arg8 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrintx(arg8, kFpcrRModeNegInf), MakeF64x2(6.00, 7.00));
  __uint128_t arg9 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrintx(arg9, kFpcrRModePosInf), MakeF64x2(-7.00, -6.00));
  __uint128_t arg10 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrintx(arg10, kFpcrRModePosInf), MakeF64x2(-6.00, -6.00));
  __uint128_t arg11 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrintx(arg11, kFpcrRModePosInf), MakeF64x2(7.00, 7.00));
  __uint128_t arg12 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrintx(arg12, kFpcrRModePosInf), MakeF64x2(7.00, 8.00));
  __uint128_t arg13 = MakeF64x2(-7.50, -6.75);
  ASSERT_EQ(AsmFrintx(arg13, kFpcrRModeZero), MakeF64x2(-7.00, -6.00));
  __uint128_t arg14 = MakeF64x2(-6.50, -6.25);
  ASSERT_EQ(AsmFrintx(arg14, kFpcrRModeZero), MakeF64x2(-6.00, -6.00));
  __uint128_t arg15 = MakeF64x2(6.25, 6.50);
  ASSERT_EQ(AsmFrintx(arg15, kFpcrRModeZero), MakeF64x2(6.00, 6.00));
  __uint128_t arg16 = MakeF64x2(6.75, 7.50);
  ASSERT_EQ(AsmFrintx(arg16, kFpcrRModeZero), MakeF64x2(6.00, 7.00));
#endif
}

TEST(Arm64InsnTest, BitfieldLeftInsertion) {
  uint64_t arg = 0x3895'2286'8478'abcdULL;
  uint64_t res = 0x1101'0446'8232'5271ULL;
  constexpr auto Bfm = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %x0, %x1, #40, #15");
  ASSERT_EQ(Bfm(arg, res), 0x1101'04ab'cd32'5271ULL);
}

TEST(Arm64InsnTest, Cnt) {
  __uint128_t arg = MakeUInt128(0x9835'4848'7562'5298ULL, 0x7524'2387'3077'5595ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cnt %0.16b, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0304'0202'0503'0303ULL, 0x0502'0304'0206'0404ULL));
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 5

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 6

TEST(Arm64InsnTest, CountLeadingSignBitsI8x8) {
  __uint128_t arg = MakeUInt128(0x8925'8923'5420'1995ULL, 0x6112'1290'2196'0864ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0001'0001'0001'0200ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, CountLeadingZerosI8x8) {
  __uint128_t arg = MakeUInt128(0x1452'6356'0827'7857ULL, 0x7134'2757'7896'0917ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0301'0101'0402'0101ULL, 0x0000'0000'0000'0000ULL));
}

#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#endif

#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#endif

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
#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 6

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 7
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

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdsmaxbZeroExtend)) {
  alignas(16) int8_t val = -128;  // 0x80
  uint64_t addr = reinterpret_cast<uint64_t>(&val);
  uint64_t src = -1;
  constexpr auto Ldsmaxb = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_CLOBBER(
      ".arch armv8-a+lse\n\t"
      "ldsmaxb %w2, %w0, [%x1]",
      ("memory"));
  uint64_t res = Ldsmaxb(0xffff'ffff'ffff'ffffULL, addr, src);
  ASSERT_EQ(res, 0x0000'0000'0000'0080ULL);
  ASSERT_EQ(val, -1);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdsminbZeroExtend)) {
  alignas(16) int8_t val = -1;  // 0xff
  uint64_t addr = reinterpret_cast<uint64_t>(&val);
  uint64_t src = 0;
  constexpr auto Ldsminb = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_CLOBBER(
      ".arch armv8-a+lse\n\t"
      "ldsminb %w2, %w0, [%x1]",
      ("memory"));
  // Pre-populate register with a known non-zero-extended value (0xffff'ffff'ffff'ffffULL).
  // If ldsminb fails to zero-extend the upper 32-bits, the upper bits will remain 0xffff'ffff.
  uint64_t res = Ldsminb(0xffff'ffff'ffff'ffffULL, addr, src);
  ASSERT_EQ(res, 0x0000'0000'0000'00ffULL);
  ASSERT_EQ(val, -1);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdsminhZeroExtend)) {
  alignas(16) int16_t val = -1;  // 0xffff
  uint64_t addr = reinterpret_cast<uint64_t>(&val);
  uint64_t src = 0;
  constexpr auto Ldsminh = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_CLOBBER(
      ".arch armv8-a+lse\n\t"
      "ldsminh %w2, %w0, [%x1]",
      ("memory"));
  uint64_t res = Ldsminh(0xffff'ffff'ffff'ffffULL, addr, src);
  ASSERT_EQ(res, 0x0000'0000'0000'ffffULL);
  ASSERT_EQ(val, -1);
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 7

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 8

TEST(Arm64InsnTest, Lsr) {
  uint64_t arg = 0x3276'5618'0937'7344ULL;
  constexpr auto Lsr = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("lsr %x0, %x1, #4");
  ASSERT_EQ(Lsr(arg), 0x0327'6561'8093'7734ULL);
}

TEST(Arm64InsnTest, MoveSimd128ElemToRegSigned) {
  __uint128_t arg = MakeUInt128(0x9796'9594'9392'9190ULL, 0x9f'9e9d'9c9b'9a99ULL);

  // Single word.
  constexpr auto SmovS0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.s[0]");
  ASSERT_EQ(SmovS0(arg), 0xffff'ffff'9392'9190ULL);

  constexpr auto SmovS2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.s[2]");
  ASSERT_EQ(SmovS2(arg), 0xffff'ffff'9c9b'9a99ULL);

  // Half word.
  constexpr auto SmovH0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.h[0]");
  ASSERT_EQ(SmovH0(arg), 0x0000'0000'ffff'9190ULL);

  constexpr auto SmovH2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.h[2]");
  ASSERT_EQ(SmovH2(arg), 0x0000'0000'ffff'9594ULL);

  // Byte.
  constexpr auto SmovB0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[0]");
  ASSERT_EQ(SmovB0(arg), 0x0000'0000'ffff'ff90ULL);

  constexpr auto SmovB2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[2]");
  ASSERT_EQ(SmovB2(arg), 0x0000'0000'ffff'ff92ULL);
}

TEST(Arm64InsnTest, MoveSimd128ElemToRegUnsigned) {
  __uint128_t arg = MakeUInt128(0xaaaa'bbbb'cccc'eeeeULL, 0xffff'0000'1111'2222ULL);

  // Double word.
  constexpr auto UmovD0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %x0, %1.d[0]");
  ASSERT_EQ(UmovD0(arg), 0xaaaa'bbbb'cccc'eeeeULL);

  constexpr auto UmovD1 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %x0, %1.d[1]");
  ASSERT_EQ(UmovD1(arg), 0xffff'0000'1111'2222ULL);

  // Single word.
  constexpr auto UmovS0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.s[0]");
  ASSERT_EQ(UmovS0(arg), 0xcccc'eeeeULL);

  constexpr auto UmovS2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.s[2]");
  ASSERT_EQ(UmovS2(arg), 0x1111'2222ULL);

  // Half word.
  constexpr auto UmovH0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.h[0]");
  ASSERT_EQ(UmovH0(arg), 0xeeeeULL);

  constexpr auto UmovH2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.h[2]");
  ASSERT_EQ(UmovH2(arg), 0xbbbbULL);

  // Byte.
  constexpr auto UmovB0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.b[0]");
  ASSERT_EQ(UmovB0(arg), 0xeeULL);

  constexpr auto UmovB2 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("umov %w0, %1.b[2]");
  ASSERT_EQ(UmovB2(arg), 0xccULL);
}

TEST(Arm64InsnTest, MoveSimdRegToReg) {
  __uint128_t arg = MakeUInt128(0x1111'aaaa'2222'bbbbULL, 0x3333'cccc'4444'ddddULL);

  constexpr auto FmovW = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fmov %w0, %s1");
  ASSERT_EQ(FmovW(arg), 0x2222'bbbbUL);

  constexpr auto FmovX = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fmov %x0, %d1");
  ASSERT_EQ(FmovX(arg), 0x1111'aaaa'2222'bbbbULL);
}

TEST(Arm64InsnTest, MoviVector2D) {
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES("movi %0.2d, #0xff")();
  ASSERT_EQ(rd, MakeUInt128(0x0000'0000'0000'00ffULL, 0x0000'0000'0000'00ffULL));
}

TEST(Arm64InsnTest, MoviVector2S) {
  __uint128_t rd = ASM_INSN_WRAP_FUNC_W_RES("movi %0.2s, #0xe4")();
  ASSERT_EQ(rd, MakeUInt128(0x0000'00e4'0000'00e4ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MoviVector2SShiftBy16) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.2s, #0x37, msl #16")();
  ASSERT_EQ(res, MakeUInt128(0x0037'ffff'0037'ffffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MoviVector4HShiftBy8) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4h, #0xd1, lsl #8")();
  ASSERT_EQ(res, MakeUInt128(0xd100'd100'd100'd100ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MoviVector8B) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.8b, #0xda")();
  ASSERT_EQ(res, MakeUInt128(0xdada'dada'dada'dadaULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MovkZeroExtend)) {
  constexpr auto Movk = ASM_INSN_WRAP_FUNC_R_INOUT("movk %w0, #0xbeef, lsl #16");

  // Pre-populate the register with 0xffff'ffff'ffff'ffffULL.
  // If 32-bit movk fails to zero-extend, the upper 32-bits will remain 0xffff'ffff.
  uint64_t res = Movk(0xffff'ffff'ffff'ffffULL);
  ASSERT_EQ(res, 0x0000'0000'beef'ffffULL);
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 8

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 9

TEST(Arm64InsnTest, MulAddI64) {
  uint64_t arg1 = 12345;
  uint64_t arg2 = 67890;
  uint64_t arg3 = 100;
  constexpr auto Madd = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("madd %x0, %x1, %x2, %x3");
  ASSERT_EQ(Madd(arg1, arg2, arg3), 838102150U);

  // mul is an alias for madd with the zero register.
  constexpr auto Mul = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("mul %x0, %x1, %x2");
  ASSERT_EQ(Mul(arg1, arg2), 838102050U);
}

TEST(Arm64InsnTest, MulSubI64) {
  uint64_t arg1 = 12345;
  uint64_t arg2 = 67890;
  uint64_t arg3 = 100;
  constexpr auto Msub = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("msub %x0, %x1, %x2, %x3");
  ASSERT_EQ(Msub(arg1, arg2, arg3), static_cast<uint64_t>(-838101950));

  constexpr auto MsubXzr = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("msub %x0, %x1, %x2, xzr");
  ASSERT_EQ(MsubXzr(arg1, arg2), static_cast<uint64_t>(-838102050));
}

TEST(Arm64InsnTest, MultiplyI8x8) {
  __uint128_t arg1 = MakeUInt128(0x5261'3655'4978'1893ULL, 0x1297'8482'1682'9989ULL);
  __uint128_t arg2 = MakeUInt128(0x4542'8584'4479'5265ULL, 0x8678'2105'1141'3547ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("mul %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1a02'0ed4'64b8'b0ffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MvniVector2SShiftBy16) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("mvni %0.2s, #0x25, msl #16")();
  ASSERT_EQ(res, MakeUInt128(0xffda'0000'ffda'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MvniVector2SShiftBy8) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("mvni %0.2s, #0x24, lsl #8")();
  ASSERT_EQ(res, MakeUInt128(0xffff'dbff'ffff'dbffULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, MvniVector4H) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("mvni %0.4h, #0xbc")();
  ASSERT_EQ(res, MakeUInt128(0xff43'ff43'ff43'ff43ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, NegateInt16x8) {
  __uint128_t arg = MakeUInt128(0x4411'0104'4682'3252ULL, 0x7162'0105'2652'2721ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.8h, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0xbbef'fefc'b97e'cdaeULL, 0x8e9e'fefb'd9ae'd8dfULL));
}

TEST(Arm64InsnTest, NegateInt32x4) {
  __uint128_t arg = MakeUInt128(0xffff'fffe'0000'0001ULL, 0xffff'fffc'0000'0003ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.4s, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0002'ffff'ffffULL, 0x0000'0004'ffff'fffdULL));
}

TEST(Arm64InsnTest, NegateInt64x1) {
  constexpr auto AsmNeg = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %d0, %d1");
  __uint128_t arg1 = MakeUInt128(0x8389'5228'6847'8312ULL, 0x3552'6582'1314'4957ULL);
  ASSERT_EQ(AsmNeg(arg1), MakeUInt128(0x7c76'add7'97b8'7ceeULL, 0x0000'0000'0000'0000ULL));

  __uint128_t arg2 = MakeUInt128(1ULL << 63, 0U);
  ASSERT_EQ(AsmNeg(arg2), MakeUInt128(1ULL << 63, 0U));
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 8

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 10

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

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 10

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 11

TEST(Arm64InsnTest, SignedDivide64) {
  constexpr auto Sdiv64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sdiv %x0, %x1, %x2");
  ASSERT_EQ(static_cast<int64_t>(Sdiv64(67802402LL, -1LL)), -67802402LL)
      << "Division by -1 should flip sign if dividend is not numeric_limits::min.";
  ASSERT_EQ(static_cast<int64_t>(Sdiv64(-531675317891LL, -1LL)), 531675317891LL)
      << "Division by -1 should flip sign if dividend is not numeric_limits::min.";
  ASSERT_EQ(static_cast<int64_t>(Sdiv64(std::numeric_limits<int64_t>::min(), -1LL)),
            std::numeric_limits<int64_t>::min())
      << "Div of numeric_limits::min by -1 should result in numeric_limits::min.";
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 11

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 12

TEST(Arm64InsnTest, SignedRoundingHalvingAddInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x5871'4878'3989'0810ULL, 0x7429'5309'4106'0596ULL);
  __uint128_t arg2 = MakeUInt128(0x9443'1584'7753'9700ULL, 0x9439'8839'4914'4323ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srhadd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0xf65a'2efe'586e'cf88ULL, 0x0431'eda1'450d'245dULL));
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 12

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 12

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 12

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 13

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 13

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 14

TEST(Arm64InsnTest, SimdScalarMove) {
  __uint128_t arg = MakeUInt128(0x1433'3454'7762'4168ULL, 0x6251'8983'5694'8556ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("mov %b0, %1.b[5]")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0034ULL, 0x0000'0000'0000'0000ULL));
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

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 14

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 15

TEST(Arm64InsnTest, SxtbI32) {
  constexpr auto Sxtb = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxtb %w0, %w1");

  uint32_t arg = 0x0937'7344UL;
  ASSERT_EQ(Sxtb(arg), 0x0000'0000'0000'0044ULL);

  arg = 0x8937'7384UL;
  ASSERT_EQ(Sxtb(arg), 0x0000'0000'ffff'ff84UL);
}

TEST(Arm64InsnTest, SxtbI64) {
  constexpr auto Sxtb = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxtb %x0, %x1");

  uint64_t arg = 0x3276'5618'0937'7344ULL;
  ASSERT_EQ(Sxtb(arg), 0x0000'0000'0000'0044ULL);

  arg = 0x3276'5618'8937'7384ULL;
  ASSERT_EQ(Sxtb(arg), 0xffff'ffff'ffff'ff84ULL);
}

TEST(Arm64InsnTest, SxthI32) {
  constexpr auto Sxth = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxth %w0, %w1");

  uint32_t arg = 0x0937'7344UL;
  ASSERT_EQ(Sxth(arg), 0x0000'0000'0000'7344UL);

  arg = 0x8937'9384UL;
  ASSERT_EQ(Sxth(arg), 0x0000'0000'ffff'9384UL);
}

TEST(Arm64InsnTest, SxthI64) {
  constexpr auto Sxth = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxth %x0, %x1");

  uint64_t arg = 0x3276'5618'0937'7344ULL;
  ASSERT_EQ(Sxth(arg), 0x0000'0000'0000'7344ULL);

  arg = 0x3276'5618'8937'9384ULL;
  ASSERT_EQ(Sxth(arg), 0xffff'ffff'ffff'9384ULL);
}

TEST(Arm64InsnTest, Sxtw) {
  constexpr auto Sxtw = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxtw %x0, %x1");

  uint64_t arg = 0x3276'5618'0937'7344ULL;
  ASSERT_EQ(Sxtw(arg), 0x0000'0000'0937'7344ULL);

  arg = 0x3276'5618'8937'7344ULL;
  ASSERT_EQ(Sxtw(arg), 0xffff'ffff'8937'7344ULL);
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

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 15

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 16

TEST(Arm64InsnTest, UnsignedBitfieldMoveNoShift) {
  uint64_t arg = 0x3952'2473'7190'7021ULL;
  constexpr auto Ubfm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfm %x0, %x1, #0, #63");
  ASSERT_EQ(Ubfm(arg), 0x3952'2473'7190'7021ULL);
}

TEST(Arm64InsnTest, UnsignedCountBits8x8) {
  __uint128_t arg = MakeUInt128(0x1203'5780'ff00'55aaULL, 0ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cnt %0.8b, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0202'0501'0800'0404ULL, 0ULL));
}

TEST(Arm64InsnTest, UnsignedDivide64) {
  constexpr auto Udiv64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("udiv %x0, %x1, %x2");
  ASSERT_EQ(Udiv64(0x8'0000'0000ULL, 2ULL), 0x4'0000'0000ULL) << "Division should be 64-bit.";
  ASSERT_EQ(Udiv64(123ULL, 0ULL), 0ULL) << "Div by 0 should result in 0.";
}

TEST(Arm64InsnTest, UnsignedRoundingHalvingAddInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x5066'5339'8573'8887ULL, 0x8661'4762'9443'4140ULL);
  __uint128_t arg2 = MakeUInt128(0x1049'8889'9316'0051ULL, 0x2076'7810'3588'6116ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urhadd %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3058'6de1'8c45'446cULL, 0x536c'5fb9'64e6'512bULL));
}

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 16

#if !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 17

TEST(Arm64InsnTest, UseV31) {
  constexpr auto UseV31 = ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(
      "movi v31.2d, #0xffffffffffffffff\n\t"
      "mov %0.16b, v31.16b",
      ("v31"));
  ASSERT_EQ(UseV31(), MakeUInt128(~0ULL, ~0ULL));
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

#endif  // !defined(BERBERIS_MAIN_ARM64_SHARD) || BERBERIS_MAIN_ARM64_SHARD == 17

}  // namespace
