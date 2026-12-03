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

uint64_t Fp32Compare(uint64_t arg1, uint64_t arg2) {
  constexpr auto Fcmp = ASM_INSN_WRAP_FUNC_R_RES_WW_ARG(
      "fcmp %s1, %s2\n\t"
      "mrs %x0, nzcv");
  return Fcmp(arg1, arg2);
}

uint64_t Fp64Compare(uint64_t arg1, uint64_t arg2) {
  constexpr auto Fcmp = ASM_INSN_WRAP_FUNC_R_RES_WW_ARG(
      "fcmp %d1, %d2\n\t"
      "mrs %x0, nzcv");
  return Fcmp(arg1, arg2);
}

TEST(Arm64InsnTest, Fp32Compare) {
  // NaN and 1.83
  ASSERT_EQ(Fp32Compare(0x7fc0'0000ULL, 0x3fea'3d71ULL), MakeNZCV(0b0011));

  // 6.31 == 6.31
  ASSERT_EQ(Fp32Compare(0x40c9'eb85ULL, 0x40c9'eb85ULL), MakeNZCV(0b0110));

  // 1.23 < 2.34
  ASSERT_EQ(Fp32Compare(0x3f9d'70a4ULL, 0x4015'c28fULL), MakeNZCV(0b1000));

  // 5.25 > 2.94
  ASSERT_EQ(Fp32Compare(0x40a8'0000ULL, 0x403c'28f6ULL), MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Fp32CompareZero) {
  constexpr auto Fp32CompareZero = ASM_INSN_WRAP_FUNC_R_RES_W_ARG(
      "fcmp %s1, #0.0\n\t"
      "mrs %x0, nzcv");

  // NaN and 0.00
  ASSERT_EQ(Fp32CompareZero(0x7fa0'0000ULL), MakeNZCV(0b0011));

  // 0.00 == 0.00
  ASSERT_EQ(Fp32CompareZero(0x0000'0000ULL), MakeNZCV(0b0110));

  // -2.67 < 0.00
  ASSERT_EQ(Fp32CompareZero(0xc02a'e148ULL), MakeNZCV(0b1000));

  // 1.56 > 0.00
  ASSERT_EQ(Fp32CompareZero(0x3fc7'ae14ULL), MakeNZCV(0b0010));
}

uint64_t Fp32CompareIfEqualOrSetAllFlags(float arg1, float arg2, uint64_t nzcv) {
  constexpr auto Fccmp = ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG("fccmp %s1, %s2, #15, eq");
  return Fccmp(std::bit_cast<uint32_t>(arg1), std::bit_cast<uint32_t>(arg2), nzcv);
}

TEST(Arm64InsnTest, Fp32ConditionalCompare) {
  // Comparison is performed.
  constexpr uint64_t kEqual = MakeNZCV(0b0100);
  constexpr float kNan = std::numeric_limits<float>::quiet_NaN();
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(1.0f, 1.0f, kEqual), MakeNZCV(0b0110));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(1.0f, 2.0f, kEqual), MakeNZCV(0b1000));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(2.0f, 1.0f, kEqual), MakeNZCV(0b0010));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(kNan, 1.0f, kEqual), MakeNZCV(0b0011));
  // Comparison is not performed; alt-nzcv is returned.
  constexpr uint64_t kNotEqual = MakeNZCV(0b0000);
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(1.0f, 1.0f, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(1.0f, 2.0f, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(2.0f, 1.0f, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp32CompareIfEqualOrSetAllFlags(kNan, 1.0f, kNotEqual), MakeNZCV(0b1111));
}

uint64_t Fp64CompareIfEqualOrSetAllFlags(double arg1, double arg2, uint64_t nzcv) {
  constexpr auto Fccmp = ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG("fccmp %d1, %d2, #15, eq");
  return Fccmp(std::bit_cast<uint64_t>(arg1), std::bit_cast<uint64_t>(arg2), nzcv);
}

TEST(Arm64InsnTest, Fp32ConditionalSelect) {
  uint64_t int_arg1 = 3;
  uint64_t int_arg2 = 7;
  uint64_t fp_arg1 = 0xfedc'ba98'7654'3210ULL;
  uint64_t fp_arg2 = 0x0123'4567'89ab'cdefULL;

  constexpr auto FcselEq = ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(
      "cmp %x1,%x2\n\t"
      "fcsel %s0, %s3, %s4, eq");
  ASSERT_EQ(FcselEq(int_arg1, int_arg2, fp_arg1, fp_arg2), MakeUInt128(0x89ab'cdefULL, 0U));

  constexpr auto FcselNe = ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(
      "cmp %x1,%x2\n\t"
      "fcsel %s0, %s3, %s4, ne");
  ASSERT_EQ(FcselNe(int_arg1, int_arg2, fp_arg1, fp_arg2), MakeUInt128(0x7654'3210ULL, 0U));
}

TEST(Arm64InsnTest, Fp64Compare) {
  // NaN and 1.19
  ASSERT_EQ(Fp64Compare(0x7ff8'0000'0000'0000ULL, 0x3ff3'0a3d'70a3'd70aULL), MakeNZCV(0b0011));

  // 8.42 == 8.42
  ASSERT_EQ(Fp64Compare(0x4020'd70a'3d70'a3d7ULL, 0x4020'd70a'3d70'a3d7ULL), MakeNZCV(0b0110));

  // 0.50 < 1.00
  ASSERT_EQ(Fp64Compare(0x3fe0'0000'0000'0000ULL, 0x3ff0'0000'0000'0000ULL), MakeNZCV(0b1000));

  // 7.38 > 1.54
  ASSERT_EQ(Fp64Compare(0x401d'851e'b851'eb85ULL, 0x3ff8'a3d7'0a3d'70a4ULL), MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Fp64CompareZero) {
  constexpr auto Fp64CompareZero = ASM_INSN_WRAP_FUNC_R_RES_W_ARG(
      "fcmp %d1, #0.0\n\t"
      "mrs %x0, nzcv");

  // NaN and 0.00
  ASSERT_EQ(Fp64CompareZero(0x7ff4'0000'0000'0000ULL), MakeNZCV(0b0011));

  // 0.00 == 0.00
  ASSERT_EQ(Fp64CompareZero(0x0000'0000'0000'0000ULL), MakeNZCV(0b0110));

  // -7.23 < 0.00
  ASSERT_EQ(Fp64CompareZero(0xc01c'eb85'1eb8'51ecULL), MakeNZCV(0b1000));

  // 5.39 > 0.00
  ASSERT_EQ(Fp64CompareZero(0x4015'8f5c'28f5'c28fULL), MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Fp64ConditionalCompare) {
  // Comparison is performed.
  constexpr uint64_t kEqual = MakeNZCV(0b0100);
  constexpr double kNan = std::numeric_limits<double>::quiet_NaN();
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(1.0, 1.0, kEqual), MakeNZCV(0b0110));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(1.0, 2.0, kEqual), MakeNZCV(0b1000));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(2.0, 1.0, kEqual), MakeNZCV(0b0010));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(kNan, 1.0, kEqual), MakeNZCV(0b0011));
  // Comparison is not performed; alt-nzcv is returned.
  constexpr uint64_t kNotEqual = MakeNZCV(0b0000);
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(1.0, 1.0, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(1.0, 2.0, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(2.0, 1.0, kNotEqual), MakeNZCV(0b1111));
  ASSERT_EQ(Fp64CompareIfEqualOrSetAllFlags(kNan, 1.0f, kNotEqual), MakeNZCV(0b1111));
}

TEST(Arm64InsnTest, Fp64ConditionalSelect) {
  uint64_t int_arg1 = 8;
  uint64_t int_arg2 = 3;
  uint64_t fp_arg1 = 0xfedc'ba98'7654'3210ULL;
  uint64_t fp_arg2 = 0x0123'4567'89ab'cdefULL;

  constexpr auto FcselEq = ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(
      "cmp %x1,%x2\n\t"
      "fcsel %d0, %d3, %d4, eq");
  ASSERT_EQ(FcselEq(int_arg1, int_arg2, fp_arg1, fp_arg2),
            MakeUInt128(0x0123'4567'89ab'cdefULL, 0U));

  constexpr auto FcselNe = ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(
      "cmp %x1,%x2\n\t"
      "fcsel %d0, %d3, %d4, ne");
  ASSERT_EQ(FcselNe(int_arg1, int_arg2, fp_arg1, fp_arg2),
            MakeUInt128(0xfedc'ba98'7654'3210ULL, 0U));
}

#if !defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
constexpr auto Fcmp_s = ASM_INSN_WRAP_FUNC_FCMP_WW_ARG("fcmp %s2, %s3");
constexpr auto Fcmpe_s = ASM_INSN_WRAP_FUNC_FCMP_WW_ARG("fcmpe %s2, %s3");
constexpr auto Fcmp_d = ASM_INSN_WRAP_FUNC_FCMP_WW_ARG("fcmp %d2, %d3");
constexpr auto Fcmpe_d = ASM_INSN_WRAP_FUNC_FCMP_WW_ARG("fcmpe %d2, %d3");

constexpr auto Fccmp_s = ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG("fccmp %s3, %s4, #15, eq");
constexpr auto Fccmpe_s = ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG("fccmpe %s3, %s4, #15, eq");
constexpr auto Fccmp_d = ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG("fccmp %d3, %d4, #15, eq");
constexpr auto Fccmpe_d = ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG("fccmpe %d3, %d4, #15, eq");

TEST(Arm64InsnTest, FpCompareException) {
  const float qnan_f = std::numeric_limits<float>::quiet_NaN();
  const float snan_f = std::numeric_limits<float>::signaling_NaN();
  const double qnan_d = std::numeric_limits<double>::quiet_NaN();
  const double snan_d = std::numeric_limits<double>::signaling_NaN();

  uint64_t nzcv;
  uint32_t fpsr;

  // --- FCMPE vs FCMP (F32) ---
  // FCMP with Quiet NaN -> no exception
  std::tie(nzcv, fpsr) = Fcmp_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(qnan_f));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);

  // FCMP with Signaling NaN -> exception
  std::tie(nzcv, fpsr) = Fcmp_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(snan_f));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCMPE with Signaling NaN -> exception
  std::tie(nzcv, fpsr) = Fcmpe_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(snan_f));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // --- FCMPE vs FCMP (F64) ---
  // FCMP with Quiet NaN -> no exception
  std::tie(nzcv, fpsr) = Fcmp_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(qnan_d));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);

  // FCMP with Signaling NaN -> exception
  std::tie(nzcv, fpsr) = Fcmp_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(snan_d));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCMPE with Signaling NaN -> exception
  std::tie(nzcv, fpsr) = Fcmpe_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(snan_d));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // --- FCCMPE vs FCCMP (F32) ---
  // Condition passes (Z=1, so eq is true)
  constexpr uint64_t kCondPass = MakeNZCV(0b0100);

  // FCCMP with Quiet NaN -> no exception
  std::tie(nzcv, fpsr) =
      Fccmp_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(qnan_f), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);

  // FCCMP with Signaling NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmp_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(snan_f), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCCMPE with Signaling NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmpe_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(snan_f), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // Condition fails (Z=0, so eq is false)
  // Should return alternative flags (15 -> NZCV=1111) and NOT perform comparison (no exception)
  constexpr uint64_t kCondFail = MakeNZCV(0b0000);

  std::tie(nzcv, fpsr) =
      Fccmpe_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(qnan_f), kCondFail);
  EXPECT_EQ(nzcv, MakeNZCV(0b1111));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);

  // --- FCCMPE vs FCCMP (F64) ---
  // FCCMP with Quiet NaN -> no exception
  std::tie(nzcv, fpsr) =
      Fccmp_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(qnan_d), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);

  // FCCMP with Signaling NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmp_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(snan_d), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCCMPE with Signaling NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmpe_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(snan_d), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // Condition fails -> alternative flags, no exception
  std::tie(nzcv, fpsr) =
      Fccmpe_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(qnan_d), kCondFail);
  EXPECT_EQ(nzcv, MakeNZCV(0b1111));
  EXPECT_EQ(fpsr & kFpsrIocBit, 0U);
}

TEST(Arm64InsnTest, DISABLED_FpCompareQuietNanException) {
  const float qnan_f = std::numeric_limits<float>::quiet_NaN();
  const float snan_f = std::numeric_limits<float>::signaling_NaN();
  const double qnan_d = std::numeric_limits<double>::quiet_NaN();
  const double snan_d = std::numeric_limits<double>::signaling_NaN();

  uint64_t nzcv;
  uint32_t fpsr;

  // FCMPE with Quiet NaN -> exception
  std::tie(nzcv, fpsr) = Fcmpe_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(qnan_f));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCMPE with Quiet NaN -> exception
  std::tie(nzcv, fpsr) = Fcmpe_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(qnan_d));
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // Condition passes (Z=1, so eq is true)
  constexpr uint64_t kCondPass = MakeNZCV(0b0100);

  // FCCMPE with Quiet NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmpe_s(std::bit_cast<uint32_t>(1.0f), std::bit_cast<uint32_t>(qnan_f), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);

  // FCCMPE with Quiet NaN -> exception
  std::tie(nzcv, fpsr) =
      Fccmpe_d(std::bit_cast<uint64_t>(1.0), std::bit_cast<uint64_t>(qnan_d), kCondPass);
  EXPECT_EQ(nzcv, MakeNZCV(0b0011));
  EXPECT_EQ(fpsr & kFpsrIocBit, kFpsrIocBit);
}
#endif

}  // namespace
