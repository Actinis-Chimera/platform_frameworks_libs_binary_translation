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

TEST(Arm64InsnTest, RoundingAddHighNarrowInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x8039'6265'7978'7718ULL, 0x5560'8455'2965'4126ULL);
  __uint128_t arg2 = MakeUInt128(0x3440'1712'7494'7042ULL, 0x0562'2305'3899'4561ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("raddhn %0.8b, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5ba7'6287'b479'eee7ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, RoundingSubHighNarrowInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x3063'4328'5878'5698ULL, 0x3052'3580'8933'0657ULL);
  __uint128_t arg2 = MakeUInt128(0x0216'4715'5097'9259ULL, 0x2309'9079'6547'3761ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("rsubhn %0.8b, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0da5'24cf'2efc'08c4ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, RoundToIntDownwardFp32) {
  constexpr auto AsmFrintm = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintm %s0, %s1");

  // 7.7 -> 7.00
  ASSERT_EQ(AsmFrintm(0x40f6'6666U), 0x40e0'0000U);

  // 7.1 -> 7.00
  ASSERT_EQ(AsmFrintm(0x40e3'3333U), 0x40e0'0000U);

  // -7.10 -> -8.00
  ASSERT_EQ(AsmFrintm(0xc0e3'3333U), 0xc100'0000U);

  // -7.90 -> -8.00
  ASSERT_EQ(AsmFrintm(0xc0fc'cccdU), 0xc100'0000U);

  // 0 -> 0
  ASSERT_EQ(AsmFrintm(0x0000'0000U), 0x0000'0000U);

  // -0 -> -0
  ASSERT_EQ(AsmFrintm(0x8000'0000U), 0x8000'0000U);
}

TEST(Arm64InsnTest, RoundToIntDownwardFp64) {
  constexpr auto AsmFrintm = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintm %d0, %d1");

  // 7.7 -> 7.00
  ASSERT_EQ(AsmFrintm(0x401e'cccc'cccc'cccdULL), MakeUInt128(0x401c'0000'0000'0000, 0U));

  // 7.1 -> 7.00
  ASSERT_EQ(AsmFrintm(0x401c'6666'6666'6666ULL), MakeUInt128(0x401c'0000'0000'0000, 0U));

  // -7.10 -> -8.00
  ASSERT_EQ(AsmFrintm(0xc01c'6666'6666'6666ULL), MakeUInt128(0xc020'0000'0000'0000, 0U));

  // -7.90 -> -8.00
  ASSERT_EQ(AsmFrintm(0xc01f'9999'9999'999aULL), MakeUInt128(0xc020'0000'0000'0000, 0U));

  // 0 -> 0
  ASSERT_EQ(AsmFrintm(0x0000'0000'0000'0000ULL), MakeUInt128(0x0000'0000'0000'0000, 0U));

  // -0 -> -0
  ASSERT_EQ(AsmFrintm(0x8000'0000'0000'0000ULL), MakeUInt128(0x8000'0000'0000'0000, 0U));
}

TEST(Arm64InsnTest, RoundToIntNearestFp64) {
  constexpr auto AsmFrintn = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %d0, %d1");

  // 7.5 -> 8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0x401e'0000'0000'0000ULL), MakeUInt128(0x4020'0000'0000'0000, 0U));

  // 8.5 -> 8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0x4021'0000'0000'0000), MakeUInt128(0x4020'0000'0000'0000, 0U));

  // 7.10 -> 7.00
  ASSERT_EQ(AsmFrintn(0x401c'6666'6666'6666), MakeUInt128(0x401c'0000'0000'0000, 0U));

  // 7.90 -> 8.00
  ASSERT_EQ(AsmFrintn(0x401f'9999'9999'999a), MakeUInt128(0x4020'0000'0000'0000, 0U));

  // -7.5 -> -8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0xc01e'0000'0000'0000), MakeUInt128(0xc020'0000'0000'0000, 0U));

  // // -8.5 -> -8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0xc021'0000'0000'0000), MakeUInt128(0xc020'0000'0000'0000, 0U));

  // -7.10 -> -7.00
  ASSERT_EQ(AsmFrintn(0xc01c'6666'6666'6666), MakeUInt128(0xc01c'0000'0000'0000, 0U));

  // -7.90 -> -8.00
  ASSERT_EQ(AsmFrintn(0xc01f'9999'9999'999a), MakeUInt128(0xc020'0000'0000'0000, 0U));

  // 0 -> 0
  ASSERT_EQ(AsmFrintn(0x0000'0000'0000'0000ULL), MakeUInt128(0x0000'0000'0000'0000, 0U));

  // -0 -> -0
  ASSERT_EQ(AsmFrintn(0x8000'0000'0000'0000ULL), MakeUInt128(0x8000'0000'0000'0000, 0U));
}

TEST(Arm64InsnTest, RoundToIntNearestTiesAwayFp32) {
  constexpr auto AsmFrinta = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frinta %s0, %s1");

  // -7.50 -> -8.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0xc0f0'0000U), MakeUInt128(0xc100'0000U, 0U));

  // -6.75 -> -7.00
  ASSERT_EQ(AsmFrinta(0xc0d8'0000U), MakeUInt128(0xc0e0'0000U, 0U));

  // -6.50 -> -7.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0xc0d0'0000U), MakeUInt128(0xc0e0'0000U, 0U));

  // -6.25 -> -6.00
  ASSERT_EQ(AsmFrinta(0xc0c8'0000U), MakeUInt128(0xc0c0'0000U, 0U));

  // 6.25 -> 6.00
  ASSERT_EQ(AsmFrinta(0x40c8'0000U), MakeUInt128(0x40c0'0000U, 0U));

  // 6.50 -> 7.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0x40d0'0000U), MakeUInt128(0x40e0'0000U, 0U));

  // 6.75 -> 7.00
  ASSERT_EQ(AsmFrinta(0x40d8'0000U), MakeUInt128(0x40e0'0000U, 0U));

  // 7.50 -> 8.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0x40f0'0000U), MakeUInt128(0x4100'0000U, 0U));

  // -0.49999997019767761 -> -0.0 (should not "tie away" since -0.4999... != -0.5)
  ASSERT_EQ(AsmFrinta(0xbeff'ffff), MakeUInt128(0x8000'0000U, 0U));

  // A number too large to have fractional precision, should not change upon rounding with tie-away
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint32_t>(float{0.5 / std::numeric_limits<float>::epsilon()})),
      MakeUInt128(std::bit_cast<uint32_t>(float{0.5 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(float{-0.5 / std::numeric_limits<float>::epsilon()})),
            MakeUInt128(
                std::bit_cast<uint32_t>(float{-0.5 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(float{0.75 / std::numeric_limits<float>::epsilon()})),
            MakeUInt128(
                std::bit_cast<uint32_t>(float{0.75 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint32_t>(float{-0.75 / std::numeric_limits<float>::epsilon()})),
      MakeUInt128(std::bit_cast<uint32_t>(float{-0.75 / std::numeric_limits<float>::epsilon()}),
                  0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint32_t>(float{1.0 / std::numeric_limits<float>::epsilon()})),
      MakeUInt128(std::bit_cast<uint32_t>(float{1.0 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(float{-1.0 / std::numeric_limits<float>::epsilon()})),
            MakeUInt128(
                std::bit_cast<uint32_t>(float{-1.0 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint32_t>(float{2.0 / std::numeric_limits<float>::epsilon()})),
      MakeUInt128(std::bit_cast<uint32_t>(float{2.0 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(float{-2.0 / std::numeric_limits<float>::epsilon()})),
            MakeUInt128(
                std::bit_cast<uint32_t>(float{-2.0 / std::numeric_limits<float>::epsilon()}), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(1.0e38f)),
            MakeUInt128(std::bit_cast<uint32_t>(1.0e38f), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint32_t>(-1.0e38f)),
            MakeUInt128(std::bit_cast<uint32_t>(-1.0e38f), 0U));
}

TEST(Arm64InsnTest, RoundToIntNearestTiesAwayFp64) {
  constexpr auto AsmFrinta = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frinta %d0, %d1");

  // -7.50 -> -8.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0xc01e'0000'0000'0000ULL), MakeUInt128(0xc020'0000'0000'0000ULL, 0U));

  // -6.75 -> -7.00
  ASSERT_EQ(AsmFrinta(0xc01b'0000'0000'0000ULL), MakeUInt128(0xc01c'0000'0000'0000ULL, 0U));

  // -6.50 -> -7.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0xc01a'0000'0000'0000ULL), MakeUInt128(0xc01c'0000'0000'0000ULL, 0U));

  // -6.25 -> -6.00
  ASSERT_EQ(AsmFrinta(0xc019'0000'0000'0000ULL), MakeUInt128(0xc018'0000'0000'0000ULL, 0U));

  // 6.25 -> 6.00
  ASSERT_EQ(AsmFrinta(0x4019'0000'0000'0000ULL), MakeUInt128(0x4018'0000'0000'0000ULL, 0U));

  // 6.50 -> 7.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0x401a'0000'0000'0000ULL), MakeUInt128(0x401c'0000'0000'0000ULL, 0U));

  // 6.75 -> 7.00
  ASSERT_EQ(AsmFrinta(0x401b'0000'0000'0000ULL), MakeUInt128(0x401c'0000'0000'0000ULL, 0U));

  // 7.50 -> 8.00 (ties away from zero as opposted to even)
  ASSERT_EQ(AsmFrinta(0x401e'0000'0000'0000ULL), MakeUInt128(0x4020'0000'0000'0000ULL, 0U));

  // -0.49999999999999994 -> -0.0 (should not "tie away" since -0.4999... != -0.5)
  ASSERT_EQ(AsmFrinta(0xbfdf'ffff'ffff'ffff), MakeUInt128(0x8000'0000'0000'0000U, 0U));

  // A number too large to have fractional precision, should not change upon rounding with tie-away
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint64_t>(0.5 / std::numeric_limits<double>::epsilon())),
            MakeUInt128(std::bit_cast<uint64_t>(0.5 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint64_t>(-0.5 / std::numeric_limits<double>::epsilon())),
      MakeUInt128(std::bit_cast<uint64_t>(-0.5 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint64_t>(0.75 / std::numeric_limits<double>::epsilon())),
      MakeUInt128(std::bit_cast<uint64_t>(0.75 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint64_t>(-0.75 / std::numeric_limits<double>::epsilon())),
      MakeUInt128(std::bit_cast<uint64_t>(-0.75 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint64_t>(1.0 / std::numeric_limits<double>::epsilon())),
            MakeUInt128(std::bit_cast<uint64_t>(1.0 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint64_t>(-1.0 / std::numeric_limits<double>::epsilon())),
      MakeUInt128(std::bit_cast<uint64_t>(-1.0 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint64_t>(2.0 / std::numeric_limits<double>::epsilon())),
            MakeUInt128(std::bit_cast<uint64_t>(2.0 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(
      AsmFrinta(std::bit_cast<uint64_t>(-2.0 / std::numeric_limits<double>::epsilon())),
      MakeUInt128(std::bit_cast<uint64_t>(-2.0 / std::numeric_limits<double>::epsilon()), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint64_t>(1.0e100)),
            MakeUInt128(std::bit_cast<uint64_t>(1.0e100), 0U));
  ASSERT_EQ(AsmFrinta(std::bit_cast<uint64_t>(-1.0e100)),
            MakeUInt128(std::bit_cast<uint64_t>(-1.0e100), 0U));
}

TEST(Arm64InsnTest, RoundToIntToNearestFp32) {
  constexpr auto AsmFrintn = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintn %s0, %s1");

  // 7.5 -> 8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0x40f0'0000U), 0x4100'0000U);

  // 8.5 -> 8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0x4108'0000U), 0x4100'0000U);

  // 7.10 -> 7.00
  ASSERT_EQ(AsmFrintn(0x40e3'3333U), 0x40e0'0000U);

  // 7.90 -> 8.00
  ASSERT_EQ(AsmFrintn(0x40fc'cccdU), 0x4100'0000U);

  // -7.5 -> -8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0xc0f0'0000U), 0xc100'0000U);

  // -8.5 -> -8.00 (ties to even)
  ASSERT_EQ(AsmFrintn(0xc108'0000U), 0xc100'0000U);

  // -7.10 -> -7.00
  ASSERT_EQ(AsmFrintn(0xc0e3'3333U), 0xc0e0'0000U);

  // -7.90 -> -8.00
  ASSERT_EQ(AsmFrintn(0xc0fc'cccdU), 0xc100'0000U);

  // 0 -> 0
  ASSERT_EQ(AsmFrintn(0x0000'0000U), 0x0000'0000U);

  // -0 -> -0
  ASSERT_EQ(AsmFrintn(0x8000'0000U), 0x8000'0000U);
}

TEST(Arm64InsnTest, RoundToIntTowardZeroFp32) {
  constexpr auto AsmFrintz = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintz %s0, %s1");

  // 7.7 -> 7.00
  ASSERT_EQ(AsmFrintz(0x40f6'6666U), 0x40e0'0000U);

  // 7.1 -> 7.00
  ASSERT_EQ(AsmFrintz(0x40e3'3333U), 0x40e0'0000U);

  // -7.10 -> -7.00
  ASSERT_EQ(AsmFrintz(0xc0e3'3333U), 0xc0e0'0000U);

  // -7.90 -> -7.00
  ASSERT_EQ(AsmFrintz(0xc0fc'cccdU), 0xc0e0'0000U);

  // 0 -> 0
  ASSERT_EQ(AsmFrintz(0x0000'0000U), 0x0000'0000U);

  // -0 -> -0
  ASSERT_EQ(AsmFrintz(0x8000'0000U), 0x8000'0000U);
}

TEST(Arm64InsnTest, RoundToIntTowardZeroFp64) {
  constexpr auto AsmFrintz = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintz %d0, %d1");

  // 7.7 -> 7.00
  ASSERT_EQ(AsmFrintz(0x401e'cccc'cccc'cccdULL), MakeUInt128(0x401c'0000'0000'0000, 0U));

  // 7.1 -> 7.00
  ASSERT_EQ(AsmFrintz(0x401c'6666'6666'6666ULL), MakeUInt128(0x401c'0000'0000'0000, 0U));

  // -7.10 -> -7.00
  ASSERT_EQ(AsmFrintz(0xc01c'6666'6666'6666ULL), MakeUInt128(0xc01c'0000'0000'0000, 0U));

  // -7.90 -> -7.00
  ASSERT_EQ(AsmFrintz(0xc01f'9999'9999'999aULL), MakeUInt128(0xc01c'0000'0000'0000, 0U));

  // 0 -> 0
  ASSERT_EQ(AsmFrintz(0x0000'0000'0000'0000ULL), MakeUInt128(0x0000'0000'0000'0000, 0U));

  // -0 -> -0
  ASSERT_EQ(AsmFrintz(0x8000'0000'0000'0000ULL), MakeUInt128(0x8000'0000'0000'0000, 0U));
}

TEST(Arm64InsnTest, RoundUpFp32) {
  // The lower 32-bit represents 2.7182817 in float.
  uint64_t fp_arg = 0xdead'beef'402d'f854ULL;
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintp %s0, %s1")(fp_arg);
  ASSERT_EQ(res, MakeUInt128(0x4040'0000ULL, 0U));  // 3.0 in float
}

TEST(Arm64InsnTest, RoundUpFp64) {
  // 2.7182817 in double.
  uint64_t fp_arg = 0x4005'bf0a'8b14'5769ULL;
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("frintp %d0, %d1")(fp_arg);
  ASSERT_EQ(res, MakeUInt128(0x4008'0000'0000'0000ULL, 0U));  // 3.0 in double
}

#ifndef VIXL_INCLUDE_SIMULATOR_AARCH64
TEST(Arm64InsnTest, RoundToIntUsingFPCRFp32) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %s0, %s1");

  // TieEven
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(8.00f));

  // NegInf
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));

  // PosInf
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));

  // Zero
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint32_t>(6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
}

TEST(Arm64InsnTest, RoundToIntUsingFPCRFp64) {
  constexpr auto AsmFrinti = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frinti %d0, %d1");

  // TieEven
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(8.00));

  // NegInf
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));

  // PosInf
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));

  // Zero
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(-7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrinti(std::bit_cast<uint64_t>(6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
}

TEST(Arm64InsnTest, RoundToIntExactUsingFPCRFp32) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %s0, %s1");

  // TieEven
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(-6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(6.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(7.50f), kFpcrRModeTieEven),
            std::bit_cast<uint32_t>(8.00f));

  // NegInf
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(-8.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeNegInf),
            std::bit_cast<uint32_t>(6.00f));

  // PosInf
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModePosInf),
            std::bit_cast<uint32_t>(7.00f));

  // Zero
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(-7.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(-7.00f));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint32_t>(6.50f), kFpcrRModeZero),
            std::bit_cast<uint32_t>(6.00f));
}

TEST(Arm64InsnTest, RoundToIntExactUsingFPCRFp64) {
  constexpr auto AsmFrintx = ASM_INSN_WRAP_FUNC_W_RES_WC_ARG("frintx %d0, %d1");

  // TieEven
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(-6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(6.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(7.50), kFpcrRModeTieEven),
            std::bit_cast<uint64_t>(8.00));

  // NegInf
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(-8.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeNegInf),
            std::bit_cast<uint64_t>(6.00));

  // PosInf
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModePosInf),
            std::bit_cast<uint64_t>(7.00));

  // Zero
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(-7.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(-7.00));
  ASSERT_EQ(AsmFrintx(std::bit_cast<uint64_t>(6.50), kFpcrRModeZero),
            std::bit_cast<uint64_t>(6.00));
}
#endif

}  // namespace
