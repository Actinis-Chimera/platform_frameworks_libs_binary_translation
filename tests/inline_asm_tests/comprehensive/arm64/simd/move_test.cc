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

TEST(Arm64InsnTest, SimdScalarMove) {
  __uint128_t arg = MakeUInt128(0x1433'3454'7762'4168ULL, 0x6251'8983'5694'8556ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("mov %b0, %1.b[5]")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'0034ULL, 0x0000'0000'0000'0000ULL));
}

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

TEST(Arm64InsnTest, SxtwSimd) {
  constexpr auto Sxtw = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxtw %x0, %x1");

  uint64_t arg = 0x3276'5618'0937'7344ULL;
  ASSERT_EQ(Sxtw(arg), 0x0000'0000'0937'7344ULL);

  arg = 0x3276'5618'8937'7344ULL;
  ASSERT_EQ(Sxtw(arg), 0xffff'ffff'8937'7344ULL);
}

TEST(Arm64InsnTest, MoviVector4SNoShift) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4s, #0x12")();
  EXPECT_EQ(res, MakeUInt128(0x0000'0012'0000'0012ULL, 0x0000'0012'0000'0012ULL));
}

TEST(Arm64InsnTest, MoviVector4SShift8) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4s, #0x12, lsl #8")();
  EXPECT_EQ(res, MakeUInt128(0x0000'1200'0000'1200ULL, 0x0000'1200'0000'1200ULL));
}

TEST(Arm64InsnTest, MoviVector4SShift16) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4s, #0x12, lsl #16")();
  EXPECT_EQ(res, MakeUInt128(0x0012'0000'0012'0000ULL, 0x0012'0000'0012'0000ULL));
}

TEST(Arm64InsnTest, MoviVector8HNoShift) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.8h, #0x12")();
  EXPECT_EQ(res, MakeUInt128(0x0012'0012'0012'0012ULL, 0x0012'0012'0012'0012ULL));
}

TEST(Arm64InsnTest, MoviVector8HShift8) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.8h, #0x12, lsl #8")();
  EXPECT_EQ(res, MakeUInt128(0x1200'1200'1200'1200ULL, 0x1200'1200'1200'1200ULL));
}

TEST(Arm64InsnTest, MoviVector4SMsl8) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4s, #0x12, msl #8")();
  EXPECT_EQ(res, MakeUInt128(0x0000'12ff'0000'12ffULL, 0x0000'12ff'0000'12ffULL));
}

TEST(Arm64InsnTest, MoviVector4SMsl16) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.4s, #0x12, msl #16")();
  EXPECT_EQ(res, MakeUInt128(0x0012'ffff'0012'ffffULL, 0x0012'ffff'0012'ffffULL));
}

TEST(Arm64InsnTest, MoviVector16BNoShift) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("movi %0.16b, #0x12")();
  EXPECT_EQ(res, MakeUInt128(0x1212'1212'1212'1212ULL, 0x1212'1212'1212'1212ULL));
}

TEST(Arm64InsnTest, FmovVector2DFp64Imm) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("fmov %0.2d, #1.0")();
  EXPECT_EQ(res, MakeUInt128(0x3ff0'0000'0000'0000ULL, 0x3ff0'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, FmovVector2DFp64ImmNegative) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("fmov %0.2d, #-1.0")();
  EXPECT_EQ(res, MakeUInt128(0xbff0'0000'0000'0000ULL, 0xbff0'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, FmovVector2DFp64ImmTwo) {
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES("fmov %0.2d, #2.0")();
  EXPECT_EQ(res, MakeUInt128(0x4000'0000'0000'0000ULL, 0x4000'0000'0000'0000ULL));
}

}  // namespace
