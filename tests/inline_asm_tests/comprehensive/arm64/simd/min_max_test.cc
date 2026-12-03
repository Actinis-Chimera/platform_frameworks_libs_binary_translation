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

TEST(Arm64InsnTest, MaxAcrossF32x4) {
  constexpr auto AsmFmaxv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxv %s0, %1.4s");
  __uint128_t arg1 = MakeF32x4(0.0f, 2.0f, 3.0f, -4.0f);
  ASSERT_EQ(AsmFmaxv(arg1), std::bit_cast<uint32_t>(3.0f));

  __uint128_t arg2 = MakeF32x4(0.0f, 2.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), -4.0f);
  ASSERT_EQ(AsmFmaxv(arg2), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MaxF32x4) {
  constexpr auto AsmFmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmax %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-0.0f, 2.0f, 3.0f, -4.0f);
  __uint128_t arg2 = MakeF32x4(0.0f, 1.0f, -3.0f, -3.0f);
  ASSERT_EQ(AsmFmax(arg1, arg2), MakeF32x4(0.0f, 2.0f, 3.0f, -3.0f));

  __uint128_t arg3 = MakeF32x4(-0.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), 3.0f, -4.0f);
  __uint128_t arg4 = MakeF32x4(0.0f, 1.0f, -3.0f, std::bit_cast<float>(kDefaultNaN32AsInteger));
  ASSERT_EQ(AsmFmax(arg3, arg4),
            MakeF32x4(0.0f,
                      std::bit_cast<float>(kDefaultNaN32AsInteger),
                      3.0f,
                      std::bit_cast<float>(kDefaultNaN32AsInteger)));
}

TEST(Arm64InsnTest, MaxF64x2) {
  constexpr auto AsmFmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmax %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-0.0, 3.0);
  __uint128_t arg2 = MakeF64x2(0.0, -3.0);
  ASSERT_EQ(AsmFmax(arg1, arg2), MakeF64x2(0.0, 3.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 3.0);
  __uint128_t arg4 = MakeF64x2(1.0, std::bit_cast<double>(kDefaultNaN64AsInteger));
  ASSERT_EQ(AsmFmax(arg3, arg4),
            MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger),
                      std::bit_cast<double>(kDefaultNaN64AsInteger)));
}

TEST(Arm64InsnTest, MaxFp32) {
  constexpr auto AsmFmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmax %s0, %s1, %s2");
  uint32_t fp_arg_two = std::bit_cast<uint32_t>(2.0f);
  uint32_t fp_arg_three = std::bit_cast<uint32_t>(3.0f);

  ASSERT_EQ(AsmFmax(fp_arg_two, fp_arg_three), MakeU32x4(fp_arg_three, 0, 0, 0));
  ASSERT_EQ(AsmFmax(kDefaultNaN32AsInteger, fp_arg_three), kDefaultNaN32AsInteger);
  ASSERT_EQ(AsmFmax(fp_arg_three, kDefaultNaN32AsInteger), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MaxFp64) {
  constexpr auto AsmFmax = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmax %d0, %d1, %d2");
  uint64_t fp_arg_two = std::bit_cast<uint64_t>(2.0);
  uint64_t fp_arg_three = std::bit_cast<uint64_t>(3.0);

  ASSERT_EQ(AsmFmax(fp_arg_two, fp_arg_three), MakeUInt128(fp_arg_three, 0U));
  ASSERT_EQ(AsmFmax(kDefaultNaN64AsInteger, fp_arg_three), kDefaultNaN64AsInteger);
  ASSERT_EQ(AsmFmax(fp_arg_three, kDefaultNaN64AsInteger), kDefaultNaN64AsInteger);
}

TEST(Arm64InsnTest, MaxNumberAcrossF32x4) {
  constexpr auto AsmFmaxnmv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxnmv %s0, %1.4s");
  __uint128_t arg1 = MakeF32x4(0.0f, 2.0f, 3.0f, -4.0f);
  ASSERT_EQ(AsmFmaxnmv(arg1), std::bit_cast<uint32_t>(3.0f));

  __uint128_t arg2 = MakeF32x4(0.0f, std::bit_cast<float>(kQuietNaN32AsInteger), 3.0f, -4.0f);
  ASSERT_EQ(AsmFmaxnmv(arg2), std::bit_cast<uint32_t>(3.0f));
}

TEST(Arm64InsnTest, MaxNumberF32x4) {
  constexpr auto AsmFmaxnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-1.0f, 2.0f, 3.0f, -4.0f);
  __uint128_t arg2 = MakeF32x4(2.0f, 1.0f, -3.0f, -3.0f);
  ASSERT_EQ(AsmFmaxnm(arg1, arg2), MakeF32x4(2.0f, 2.0f, 3.0f, -3.0f));

  __uint128_t arg3 = MakeU32x4(std::bit_cast<uint32_t>(1.0f),
                               std::bit_cast<uint32_t>(-1.0f),
                               kNegativeQuietNaN32AsInteger,
                               kQuietNaN32AsInteger);
  __uint128_t arg4 = MakeU32x4(kNegativeQuietNaN32AsInteger,
                               kQuietNaN32AsInteger,
                               std::bit_cast<uint32_t>(1.0f),
                               std::bit_cast<uint32_t>(-1.0f));
  ASSERT_EQ(AsmFmaxnm(arg3, arg4), MakeF32x4(1.0f, -1.0f, 1.0f, -1.0f));

  __uint128_t arg5 = MakeF32x4(-0.0f, -0.0f, 0.0f, 0.0f);
  __uint128_t arg6 = MakeF32x4(-0.0f, 0.0f, -0.0f, 0.0f);
  ASSERT_EQ(AsmFmaxnm(arg5, arg6), MakeF32x4(-0.0f, 0.0f, 0.0f, 0.0f));
}

TEST(Arm64InsnTest, MaxNumberF64x2) {
  constexpr auto AsmFmaxnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-1.0, -4.0);
  __uint128_t arg2 = MakeF64x2(2.0, -3.0);
  ASSERT_EQ(AsmFmaxnm(arg1, arg2), MakeF64x2(2.0, -3.0));

  __uint128_t arg3 = MakeUInt128(std::bit_cast<uint64_t>(1.0), kQuietNaN64AsInteger);
  __uint128_t arg4 = MakeUInt128(kQuietNaN64AsInteger, std::bit_cast<uint64_t>(-1.0));
  ASSERT_EQ(AsmFmaxnm(arg3, arg4), MakeF64x2(1.0, -1.0));
}

TEST(Arm64InsnTest, MaxNumberFp32) {
  constexpr auto AsmFmaxnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %s0, %s1, %s2");
  uint32_t fp_arg_two = std::bit_cast<uint32_t>(2.0f);
  uint32_t fp_arg_three = std::bit_cast<uint32_t>(3.0f);
  uint64_t fp_arg_minus_two = std::bit_cast<uint64_t>(-2.0);

  ASSERT_EQ(AsmFmaxnm(fp_arg_two, fp_arg_three), MakeU32x4(fp_arg_three, 0, 0, 0));

  ASSERT_EQ(AsmFmaxnm(fp_arg_two, kQuietNaN32AsInteger), MakeU32x4(fp_arg_two, 0, 0, 0));
  ASSERT_EQ(AsmFmaxnm(fp_arg_minus_two, kQuietNaN32AsInteger),
            MakeU32x4(fp_arg_minus_two, 0, 0, 0));
  ASSERT_EQ(AsmFmaxnm(kQuietNaN32AsInteger, fp_arg_two), MakeU32x4(fp_arg_two, 0, 0, 0));
  ASSERT_EQ(AsmFmaxnm(kQuietNaN32AsInteger, fp_arg_minus_two),
            MakeU32x4(fp_arg_minus_two, 0, 0, 0));
}

TEST(Arm64InsnTest, MaxNumberFp64) {
  constexpr auto AsmFmaxnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnm %d0, %d1, %d2");
  uint64_t fp_arg_two = std::bit_cast<uint64_t>(2.0);
  uint64_t fp_arg_three = std::bit_cast<uint64_t>(3.0);
  uint64_t fp_arg_minus_two = std::bit_cast<uint64_t>(-2.0);

  ASSERT_EQ(AsmFmaxnm(fp_arg_two, fp_arg_three), MakeUInt128(fp_arg_three, 0U));

  ASSERT_EQ(AsmFmaxnm(fp_arg_two, kQuietNaN64AsInteger), MakeUInt128(fp_arg_two, 0U));
  ASSERT_EQ(AsmFmaxnm(fp_arg_minus_two, kQuietNaN64AsInteger), MakeUInt128(fp_arg_minus_two, 0));
  ASSERT_EQ(AsmFmaxnm(kQuietNaN64AsInteger, fp_arg_two), MakeUInt128(fp_arg_two, 0));
  ASSERT_EQ(AsmFmaxnm(kQuietNaN64AsInteger, fp_arg_minus_two), MakeUInt128(fp_arg_minus_two, 0));
}

TEST(Arm64InsnTest, MaxPairwiseF32Scalar) {
  constexpr auto AsmFmaxp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxp %s0, %1.2s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFmaxp(arg1), std::bit_cast<uint32_t>(2.0f));

  __uint128_t arg2 = MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger), 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFmaxp(arg2), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MaxPairwiseF32x4) {
  constexpr auto AsmFmaxp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxp %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFmaxp(arg1, arg2), MakeF32x4(2.0f, 7.0f, 6.0f, 5.0f));

  __uint128_t arg3 = MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger),
                               2.0f,
                               7.0f,
                               std::bit_cast<float>(kDefaultNaN32AsInteger));
  __uint128_t arg4 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFmaxp(arg3, arg4),
            MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger),
                      std::bit_cast<float>(kDefaultNaN32AsInteger),
                      6.0f,
                      5.0f));
}

TEST(Arm64InsnTest, MaxPairwiseNumberF32Scalar) {
  constexpr auto AsmFmaxnmp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxnmp %s0, %1.2s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFmaxnmp(arg1), std::bit_cast<uint32_t>(2.0f));

  __uint128_t arg2 = MakeF32x4(std::bit_cast<float>(kQuietNaN32AsInteger), 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFmaxnmp(arg2), std::bit_cast<uint32_t>(2.0f));
}

TEST(Arm64InsnTest, MaxPairwiseNumberF32x4) {
  constexpr auto AsmFmaxnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnmp %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFmaxnmp(arg1, arg2), MakeF32x4(2.0f, 7.0f, 6.0f, 5.0f));

  __uint128_t arg3 = MakeF32x4(std::bit_cast<float>(kQuietNaN32AsInteger),
                               2.0f,
                               7.0f,
                               std::bit_cast<float>(kQuietNaN32AsInteger));
  __uint128_t arg4 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFmaxnmp(arg3, arg4), MakeF32x4(2.0f, 7.0f, 6.0f, 5.0f));
}

TEST(Arm64InsnTest, MaxPairwiseF64Scalar) {
  constexpr auto AsmFmaxp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxp %d0, %1.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  ASSERT_EQ(AsmFmaxp(arg1), std::bit_cast<uint64_t>(2.0));

  __uint128_t arg2 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 2.0);
  ASSERT_EQ(AsmFmaxp(arg2), kDefaultNaN64AsInteger);
}

TEST(Arm64InsnTest, MaxPairwiseF64x2) {
  constexpr auto AsmFmaxp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxp %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFmaxp(arg1, arg2), MakeF64x2(2.0, 6.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 2.0);
  __uint128_t arg4 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFmaxp(arg3, arg4), MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 6.0));
}

TEST(Arm64InsnTest, MaxPairwiseNumberF64Scalar) {
  constexpr auto AsmFmaxnmp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxnmp %d0, %1.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  ASSERT_EQ(AsmFmaxnmp(arg1), std::bit_cast<uint64_t>(2.0));

  __uint128_t arg2 = MakeF64x2(std::bit_cast<double>(kQuietNaN64AsInteger), 2.0);
  ASSERT_EQ(AsmFmaxnmp(arg2), std::bit_cast<uint64_t>(2.0));
}

TEST(Arm64InsnTest, MaxPairwiseNumberF64x2) {
  constexpr auto AsmFmaxnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmaxnmp %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFmaxnmp(arg1, arg2), MakeF64x2(2.0, 6.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kQuietNaN64AsInteger), 2.0);
  __uint128_t arg4 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFmaxnmp(arg3, arg4), MakeF64x2(2.0, 6.0));
}

TEST(Arm64InsnTest, MinAcrossF32x4) {
  constexpr auto AsmFminv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminv %s0, %1.4s");
  __uint128_t arg1 = MakeF32x4(0.0f, 2.0f, 3.0f, -4.0f);
  ASSERT_EQ(AsmFminv(arg1), std::bit_cast<uint32_t>(-4.0f));

  __uint128_t arg2 = MakeF32x4(0.0f, 2.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), -4.0f);
  ASSERT_EQ(AsmFminv(arg2), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MinF32x4) {
  constexpr auto AsmFmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmin %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(0.0f, 2.0f, 3.0f, -4.0f);
  __uint128_t arg2 = MakeF32x4(-0.0f, 1.0f, -3.0f, -3.0f);
  ASSERT_EQ(AsmFmin(arg1, arg2), MakeF32x4(-0.0f, 1.0f, -3.0f, -4.0f));

  __uint128_t arg3 = MakeF32x4(-0.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), 3.0f, -4.0f);
  __uint128_t arg4 = MakeF32x4(0.0f, 1.0f, -3.0f, std::bit_cast<float>(kDefaultNaN32AsInteger));
  ASSERT_EQ(AsmFmin(arg3, arg4),
            MakeF32x4(-0.0f,
                      std::bit_cast<float>(kDefaultNaN32AsInteger),
                      -3.0f,
                      std::bit_cast<float>(kDefaultNaN32AsInteger)));
}

TEST(Arm64InsnTest, MinF64x2) {
  constexpr auto AsmFmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmin %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(0.0, 3.0);
  __uint128_t arg2 = MakeF64x2(-0.0, -3.0);
  ASSERT_EQ(AsmFmin(arg1, arg2), MakeF64x2(-0.0, -3.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 3.0);
  __uint128_t arg4 = MakeF64x2(1.0, std::bit_cast<double>(kDefaultNaN64AsInteger));
  ASSERT_EQ(AsmFmin(arg3, arg4),
            MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger),
                      std::bit_cast<double>(kDefaultNaN64AsInteger)));
}

TEST(Arm64InsnTest, MinFp32) {
  constexpr auto AsmFmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmin %s0, %s1, %s2");
  uint32_t fp_arg_two = std::bit_cast<uint32_t>(2.0f);
  uint32_t fp_arg_three = std::bit_cast<uint32_t>(3.0f);

  ASSERT_EQ(AsmFmin(fp_arg_two, fp_arg_three), MakeU32x4(fp_arg_two, 0, 0, 0));
  ASSERT_EQ(AsmFmin(kDefaultNaN32AsInteger, fp_arg_three), kDefaultNaN32AsInteger);
  ASSERT_EQ(AsmFmin(fp_arg_three, kDefaultNaN32AsInteger), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MinFp64) {
  constexpr auto AsmFmin = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fmin %d0, %d1, %d2");
  uint64_t fp_arg_two = std::bit_cast<uint64_t>(2.0);
  uint64_t fp_arg_three = std::bit_cast<uint64_t>(3.0);

  ASSERT_EQ(AsmFmin(fp_arg_two, fp_arg_three), MakeUInt128(fp_arg_two, 0U));
  ASSERT_EQ(AsmFmin(kDefaultNaN64AsInteger, fp_arg_three), kDefaultNaN64AsInteger);
  ASSERT_EQ(AsmFmin(fp_arg_three, kDefaultNaN64AsInteger), kDefaultNaN64AsInteger);
}

TEST(Arm64InsnTest, MinNumberAcrossF32x4) {
  constexpr auto AsmFminnmv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminnmv %s0, %1.4s");
  __uint128_t arg1 = MakeF32x4(0.0f, 2.0f, 3.0f, -4.0f);
  ASSERT_EQ(AsmFminnmv(arg1), std::bit_cast<uint32_t>(-4.0f));

  __uint128_t arg2 = MakeF32x4(0.0f, std::bit_cast<float>(kQuietNaN32AsInteger), 3.0f, -4.0f);
  ASSERT_EQ(AsmFminnmv(arg2), std::bit_cast<uint32_t>(-4.0f));
}

TEST(Arm64InsnTest, MinNumberF32x4) {
  constexpr auto AsmFminnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnm %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-1.0f, 2.0f, 3.0f, -4.0f);
  __uint128_t arg2 = MakeF32x4(2.0f, 1.0f, -3.0f, -3.0f);
  ASSERT_EQ(AsmFminnm(arg1, arg2), MakeF32x4(-1.0f, 1.0f, -3.0f, -4.0f));

  __uint128_t arg3 = MakeU32x4(std::bit_cast<uint32_t>(1.0f),
                               std::bit_cast<uint32_t>(-1.0f),
                               kNegativeQuietNaN32AsInteger,
                               kQuietNaN32AsInteger);
  __uint128_t arg4 = MakeU32x4(kNegativeQuietNaN32AsInteger,
                               kQuietNaN32AsInteger,
                               std::bit_cast<uint32_t>(1.0f),
                               std::bit_cast<uint32_t>(-1.0f));
  ASSERT_EQ(AsmFminnm(arg3, arg4), MakeF32x4(1.0f, -1.0f, 1.0f, -1.0f));

  __uint128_t arg5 = MakeF32x4(-0.0f, -0.0f, 0.0f, 0.0f);
  __uint128_t arg6 = MakeF32x4(-0.0f, 0.0f, -0.0f, 0.0f);
  ASSERT_EQ(AsmFminnm(arg5, arg6), MakeF32x4(-0.0f, -0.0f, -0.0f, 0.0f));
}

TEST(Arm64InsnTest, MinNumberF64x2) {
  constexpr auto AsmFminnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnm %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(0.0, 3.0);
  __uint128_t arg2 = MakeF64x2(-0.0, -3.0);
  ASSERT_EQ(AsmFminnm(arg1, arg2), MakeF64x2(-0.0, -3.0));

  __uint128_t arg3 = MakeUInt128(std::bit_cast<uint64_t>(1.0), kQuietNaN64AsInteger);
  __uint128_t arg4 = MakeUInt128(kQuietNaN64AsInteger, std::bit_cast<uint64_t>(-1.0));
  __uint128_t res = AsmFminnm(arg3, arg4);
  ASSERT_EQ(res, MakeF64x2(1.0, -1.0));
}

TEST(Arm64InsnTest, MinNumberFp32) {
  constexpr auto AsmFminnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnm %s0, %s1, %s2");
  uint32_t fp_arg_two = std::bit_cast<uint32_t>(2.0f);
  uint32_t fp_arg_three = std::bit_cast<uint32_t>(3.0f);
  uint32_t fp_arg_minus_two = std::bit_cast<uint32_t>(-2.0f);

  ASSERT_EQ(AsmFminnm(fp_arg_two, fp_arg_three), MakeU32x4(fp_arg_two, 0, 0, 0));

  ASSERT_EQ(AsmFminnm(fp_arg_two, kQuietNaN32AsInteger), MakeU32x4(fp_arg_two, 0, 0, 0));
  ASSERT_EQ(AsmFminnm(fp_arg_minus_two, kQuietNaN32AsInteger),
            MakeU32x4(fp_arg_minus_two, 0, 0, 0));
  ASSERT_EQ(AsmFminnm(kQuietNaN32AsInteger, fp_arg_two), MakeU32x4(fp_arg_two, 0, 0, 0));
  ASSERT_EQ(AsmFminnm(kQuietNaN32AsInteger, fp_arg_minus_two),
            MakeU32x4(fp_arg_minus_two, 0, 0, 0));
}

TEST(Arm64InsnTest, MinNumberFp64) {
  constexpr auto AsmFminnm = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnm %d0, %d1, %d2");
  uint64_t fp_arg_two = std::bit_cast<uint64_t>(2.0);
  uint64_t fp_arg_three = std::bit_cast<uint64_t>(3.0);
  uint64_t fp_arg_minus_two = std::bit_cast<uint64_t>(-2.0);

  ASSERT_EQ(AsmFminnm(fp_arg_two, fp_arg_three), MakeUInt128(fp_arg_two, 0U));

  ASSERT_EQ(AsmFminnm(fp_arg_two, kQuietNaN64AsInteger), MakeUInt128(fp_arg_two, 0U));
  ASSERT_EQ(AsmFminnm(fp_arg_minus_two, kQuietNaN64AsInteger), MakeUInt128(fp_arg_minus_two, 0));
  ASSERT_EQ(AsmFminnm(kQuietNaN64AsInteger, fp_arg_two), MakeUInt128(fp_arg_two, 0));
  ASSERT_EQ(AsmFminnm(kQuietNaN64AsInteger, fp_arg_minus_two), MakeUInt128(fp_arg_minus_two, 0));
}

TEST(Arm64InsnTest, MinPairwiseF32Scalar) {
  constexpr auto AsmFminp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminp %s0, %1.2s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFminp(arg1), std::bit_cast<uint32_t>(-3.0f));

  __uint128_t arg2 = MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger), 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFminp(arg2), kDefaultNaN32AsInteger);
}

TEST(Arm64InsnTest, MinPairwiseF32x4) {
  constexpr auto AsmFminp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminp %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFminp(arg1, arg2), MakeF32x4(-3.0f, -0.0f, 1.0f, -8.0f));

  __uint128_t arg3 = MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger),
                               2.0f,
                               7.0f,
                               std::bit_cast<float>(kDefaultNaN32AsInteger));
  __uint128_t arg4 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFminp(arg3, arg4),
            MakeF32x4(std::bit_cast<float>(kDefaultNaN32AsInteger),
                      std::bit_cast<float>(kDefaultNaN32AsInteger),
                      1.0f,
                      -8.0f));
}

TEST(Arm64InsnTest, MinPairwiseNumberF32Scalar) {
  constexpr auto AsmFminnmp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminnmp %s0, %1.2s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFminnmp(arg1), std::bit_cast<uint32_t>(-3.0f));

  __uint128_t arg2 = MakeF32x4(std::bit_cast<float>(kQuietNaN32AsInteger), 2.0f, 7.0f, -0.0f);
  ASSERT_EQ(AsmFminnmp(arg2), std::bit_cast<uint32_t>(2.0f));
}

TEST(Arm64InsnTest, MinPairwiseNumberF32x4) {
  constexpr auto AsmFminnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnmp %0.4s, %1.4s, %2.4s");
  __uint128_t arg1 = MakeF32x4(-3.0f, 2.0f, 7.0f, -0.0f);
  __uint128_t arg2 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFminnmp(arg1, arg2), MakeF32x4(-3.0f, -0.0f, 1.0f, -8.0f));

  __uint128_t arg3 = MakeF32x4(std::bit_cast<float>(kQuietNaN32AsInteger),
                               2.0f,
                               7.0f,
                               std::bit_cast<float>(kQuietNaN32AsInteger));
  __uint128_t arg4 = MakeF32x4(6.0f, 1.0f, -8.0f, 5.0f);
  ASSERT_EQ(AsmFminnmp(arg3, arg4), MakeF32x4(2.0f, 7.0f, 1.0f, -8.0f));
}

TEST(Arm64InsnTest, MinPairwiseF64Scalar) {
  constexpr auto AsmFminp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminp %d0, %1.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  ASSERT_EQ(AsmFminp(arg1), std::bit_cast<uint64_t>(-3.0));

  __uint128_t arg2 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 2.0);
  ASSERT_EQ(AsmFminp(arg2), kDefaultNaN64AsInteger);
}

TEST(Arm64InsnTest, MinPairwiseF64x2) {
  constexpr auto AsmFminp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminp %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFminp(arg1, arg2), MakeF64x2(-3.0, 1.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 2.0);
  __uint128_t arg4 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFminp(arg3, arg4), MakeF64x2(std::bit_cast<double>(kDefaultNaN64AsInteger), 1.0));
}

TEST(Arm64InsnTest, MinPairwiseNumberF64Scalar) {
  constexpr auto AsmFminnmp = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminnmp %d0, %1.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  ASSERT_EQ(AsmFminnmp(arg1), std::bit_cast<uint64_t>(-3.0));

  __uint128_t arg2 = MakeF64x2(std::bit_cast<double>(kQuietNaN64AsInteger), 2.0);
  ASSERT_EQ(AsmFminnmp(arg2), std::bit_cast<uint64_t>(2.0));
}

TEST(Arm64InsnTest, MinPairwiseNumberF64x2) {
  constexpr auto AsmFminnmp = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("fminnmp %0.2d, %1.2d, %2.2d");
  __uint128_t arg1 = MakeF64x2(-3.0, 2.0);
  __uint128_t arg2 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFminnmp(arg1, arg2), MakeF64x2(-3.0, 1.0));

  __uint128_t arg3 = MakeF64x2(std::bit_cast<double>(kQuietNaN64AsInteger), 2.0);
  __uint128_t arg4 = MakeF64x2(6.0, 1.0);
  ASSERT_EQ(AsmFminnmp(arg3, arg4), MakeF64x2(2.0, 1.0));
}

TEST(Arm64InsnTest, SignedMaximumAcrossInt16x4) {
  __uint128_t arg = MakeUInt128(0x8482'0659'6737'9473ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %h0, %1.4h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x6737ULL, 0));
}

TEST(Arm64InsnTest, SignedMaximumAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x8482'0659'6737'9473ULL, 0x1680'8641'5645'6505ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %h0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'6737ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedMaximumAcrossInt32x4) {
  __uint128_t arg = MakeUInt128(0x8482'0659'6737'9473ULL, 0x1680'8641'5645'6505ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %s0, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x6737'9473ULL, 0));
}

TEST(Arm64InsnTest, SignedMaximumAcrossInt8x16) {
  __uint128_t arg = MakeUInt128(0x8482'0659'6737'9473ULL, 0x1680'8641'5645'6505ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %b0, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x73ULL, 0));
}

TEST(Arm64InsnTest, SignedMaximumAcrossInt8x8) {
  __uint128_t arg = MakeUInt128(0x8482'0659'6737'9473ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %b0, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x73ULL, 0));
}

TEST(Arm64InsnTest, SignedMaxInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'5734'6610'2371ULL, 0x2235'4789'7120'2718ULL));
}

TEST(Arm64InsnTest, SignedMaxPairwiseInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x6998'4698'8477'0232ULL, 0x3823'8400'5565'5517ULL);
  __uint128_t arg2 = MakeUInt128(0x3272'8676'0072'4817ULL, 0x2987'6375'6981'6335ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3823'5565'6998'0232ULL, 0x6375'6981'3272'4817ULL));
}

TEST(Arm64InsnTest, SignedMaxInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'5776'6645'2371ULL, 0));
}

TEST(Arm64InsnTest, SignedMaxInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'5776'6645'2371ULL, 0x2277'4735'7129'2747ULL));
}

TEST(Arm64InsnTest, SignedMaxInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'5734'6610'2371ULL, 0));
}

TEST(Arm64InsnTest, SignedMaxInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smax %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'1576'6610'2371ULL, 0x2235'4789'7120'2718ULL));
}

TEST(Arm64InsnTest, SignedMaxPairwiseInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4976'5012'0157'6671ULL, 0));
}

TEST(Arm64InsnTest, SignedMaxPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x3547'2947'0157'6671ULL, 0x7735'7127'4976'5012ULL));
}

TEST(Arm64InsnTest, SignedMaxPairwiseInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4922'5045'5734'6610ULL, 0));
}

TEST(Arm64InsnTest, SignedMaxPairwiseInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smaxp %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2235'4789'6610'2371ULL, 0x7120'2718'5045'0812ULL));
}

TEST(Arm64InsnTest, SignedMinimumAcrossInt16x4) {
  __uint128_t arg = MakeUInt128(0x6772'5304'3182'9699ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %h0, %1.4h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x9699ULL, 0));
}

TEST(Arm64InsnTest, SignedMinimumAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x6772'5304'3182'5197ULL, 0x5791'6792'9699'6504ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %h0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'9699ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, SignedMinimumAcrossInt32x4) {
  __uint128_t arg = MakeUInt128(0x6772'5304'3182'5197ULL, 0x5791'6792'9699'6504ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %s0, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x9699'6504ULL, 0));
}

TEST(Arm64InsnTest, SignedMinimumAcrossInt8x16) {
  __uint128_t arg = MakeUInt128(0x6772'5304'3182'5197ULL, 0x5791'6792'9699'6504ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %b0, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x82ULL, 0));
}

TEST(Arm64InsnTest, SignedMinimumAcrossInt8x8) {
  __uint128_t arg = MakeUInt128(0x6772'5304'3182'5197ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %b0, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x82ULL, 0));
}

TEST(Arm64InsnTest, SignedMinInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x7820'3856'5390'9910ULL, 0x4775'9414'1321'5432ULL);
  __uint128_t arg2 = MakeUInt128(0x0084'5312'1406'5935ULL, 0x8090'4127'1135'9200ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0084'3856'1406'9910ULL, 0x8090'9414'1135'9200ULL));
}

TEST(Arm64InsnTest, SignedMinPairwiseInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x8865'7015'6850'1691ULL, 0x8647'4885'4167'9154ULL);
  __uint128_t arg2 = MakeUInt128(0x1821'5535'5973'2353ULL, 0x0686'0430'1067'5760ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8647'9154'8865'1691ULL, 0x0430'1067'1821'2353ULL));
}

TEST(Arm64InsnTest, SignedMinInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9901'1534'5010'0812ULL, 0));
}

TEST(Arm64InsnTest, SignedMinInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9901'1534'5010'0812ULL, 0x0635'1789'1120'2518ULL));
}

TEST(Arm64InsnTest, SignedMinInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9901'1576'5045'0812ULL, 0));
}

TEST(Arm64InsnTest, SignedMinInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("smin %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9901'5734'5045'0812ULL, 0x0677'1735'1129'2547ULL));
}

TEST(Arm64InsnTest, SignedMinPairwiseInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2215'4508'9934'1023ULL, 0));
}

TEST(Arm64InsnTest, SignedMinPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2289'1125'9934'1023ULL, 0x0617'2018'2215'4508ULL));
}

TEST(Arm64InsnTest, SignedMinPairwiseInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1576'0812'9901'2371ULL, 0));
}

TEST(Arm64InsnTest, SignedMinPairwiseInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x9901'5734'6610'2371ULL, 0x2235'4789'1129'2547ULL);
  __uint128_t arg2 = MakeUInt128(0x4922'1576'5045'0812ULL, 0x0677'1735'7120'2718ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("sminp %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x1129'2547'9901'5734ULL, 0x0677'1735'4922'1576ULL));
}

TEST(Arm64InsnTest, UnsignedMaximumAcrossInt16x4) {
  __uint128_t arg = MakeUInt128(0x6500'3780'7046'6126ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %h0, %1.4h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x7046ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaximumAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x6500'3780'7046'6126ULL, 0x4706'0214'5750'5793ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %h0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'7046ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedMaximumAcrossInt32x4) {
  __uint128_t arg = MakeUInt128(0x6500'3780'7046'6126ULL, 0x4706'0214'5750'5793ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %s0, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x7046'6126ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaximumAcrossInt8x16) {
  __uint128_t arg = MakeUInt128(0x6500'3780'7046'6126ULL, 0x4706'0214'5750'5793ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %b0, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x93ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaximumAcrossInt8x8) {
  __uint128_t arg = MakeUInt128(0x6500'3780'7046'6126ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %b0, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x80ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaxInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7639'9759'9594'9383ULL, 0x5845'7491'9815'0976ULL));
}

TEST(Arm64InsnTest, UnsignedMaxPairwiseInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x1318'5835'8406'6747ULL, 0x2370'2971'4978'5084ULL);
  __uint128_t arg2 = MakeUInt128(0x4570'2494'1398'3163ULL, 0x4332'3789'7595'5680ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2971'5084'5835'8406ULL, 0x4332'7595'4570'3163ULL));
}

TEST(Arm64InsnTest, UnsignedMaxPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x2211'2211'1122'1122ULL, 0x6655'6655'5566'5566ULL);
  __uint128_t arg2 = MakeUInt128(0x4433'4433'3344'3344ULL, 0x8877'8877'7788'7788ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x6666'6666'2222'2222ULL, 0x8888'8888'4444'4444ULL));
}

TEST(Arm64InsnTest, UnsignedMaxInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7639'9759'9594'9383ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaxInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7639'9759'9594'9383ULL, 0x5845'7491'9888'0976ULL));
}

TEST(Arm64InsnTest, UnsignedMaxInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7639'9759'9594'9383ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaxInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umax %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7639'9759'9594'1434ULL, 0x5845'7491'9815'0539ULL));
}

TEST(Arm64InsnTest, UnsignedMaxPairwiseInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5949'9534'7697'7493ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaxPairwiseInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5928'9594'9759'9383ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMaxPairwiseInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umaxp %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5988'0976'7639'9759ULL, 0x9815'0539'9594'1434ULL));
}

TEST(Arm64InsnTest, UnsignedMinimumAcrossInt16x4) {
  __uint128_t arg = MakeUInt128(0x5223'5723'9739'5128ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %h0, %1.4h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x5128ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinimumAcrossInt16x8) {
  __uint128_t arg = MakeUInt128(0x5223'5723'9739'5128ULL, 0x8181'6405'9785'9142ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %h0, %1.8h")(arg);
  ASSERT_EQ(res, MakeUInt128(0x0000'0000'0000'5128ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, UnsignedMinimumAcrossInt32x4) {
  __uint128_t arg = MakeUInt128(0x5223'5723'9739'5128ULL, 0x8181'6405'9785'9142ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %s0, %1.4s")(arg);
  ASSERT_EQ(res, MakeUInt128(0x5223'5723ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinimumAcrossInt8x16) {
  __uint128_t arg = MakeUInt128(0x5223'5723'9739'5128ULL, 0x8181'6405'9785'9142ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %b0, %1.16b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x05ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinimumAcrossInt8x8) {
  __uint128_t arg = MakeUInt128(0x5223'5723'9739'5128ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %b0, %1.8b")(arg);
  ASSERT_EQ(res, MakeUInt128(0x23ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x2888'7737'1766'3748ULL, 0x6027'6606'3496'0353ULL);
  __uint128_t arg2 = MakeUInt128(0x6983'3495'1510'1986ULL, 0x4269'8878'4717'1939ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2888'3495'1510'1986ULL, 0x4269'6606'3496'0353ULL));
}

TEST(Arm64InsnTest, UnsignedMinPairwiseInt16x8) {
  __uint128_t arg1 = MakeUInt128(0x9538'1217'9131'9145ULL, 0x1350'0993'8463'1177ULL);
  __uint128_t arg2 = MakeUInt128(0x7769'0554'8102'8850ULL, 0x2080'8580'0878'1157ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0993'1177'1217'9131ULL, 0x2080'0878'0554'8102ULL));
}

TEST(Arm64InsnTest, UnsignedMinPairwiseInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x2211'2211'1122'1122ULL, 0x6655'6655'5566'5566ULL);
  __uint128_t arg2 = MakeUInt128(0x4433'4433'3344'3344ULL, 0x8877'8877'7788'7788ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5555'5555'1111'1111ULL, 0x7777'7777'3333'3333ULL));
}

TEST(Arm64InsnTest, UnsignedMinInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5928'4936'7461'1434ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinInt8x16) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.16b, %1.16b, %2.16b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5928'4936'7461'1434ULL, 0x0814'6852'5915'0539ULL));
}

TEST(Arm64InsnTest, UnsignedMinInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5928'4936'7461'1434ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("umin %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5928'4936'7461'9383ULL, 0x0814'6852'5988'0976ULL));
}

TEST(Arm64InsnTest, UnsignedMinPairwiseInt8x8) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2836'9414'3959'6183ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinPairwiseInt16x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.4h, %1.4h, %2.4h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x4936'1434'7639'7461ULL, 0));
}

TEST(Arm64InsnTest, UnsignedMinPairwiseInt32x4) {
  __uint128_t arg1 = MakeUInt128(0x7639'9759'7461'9383ULL, 0x5845'7491'5988'0976ULL);
  __uint128_t arg2 = MakeUInt128(0x5928'4936'9594'1434ULL, 0x0814'6852'9815'0539ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uminp %0.4s, %1.4s, %2.4s")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x5845'7491'7461'9383ULL, 0x0814'6852'5928'4936ULL));
}

TEST(Arm64InsnTest, SmaxvInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0001'ffff'fffeULL, 0x0000'000a'0000'0003ULL);
  constexpr auto kSmaxv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("smaxv %s0, %1.4s");
  __uint128_t res = kSmaxv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, UmaxvInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0001'ffff'fffeULL, 0x0000'000a'0000'0003ULL);
  constexpr auto kUmaxv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("umaxv %s0, %1.4s");
  __uint128_t res = kUmaxv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), 0xffff'fffeU);
}

TEST(Arm64InsnTest, SminvInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0005'ffff'fffeULL, 0x0000'000a'0000'0003ULL);
  constexpr auto kSminv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sminv %s0, %1.4s");
  __uint128_t res = kSminv(arg);
  EXPECT_EQ(static_cast<int32_t>(res), -2);
}

TEST(Arm64InsnTest, UminvInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0005'ffff'fffeULL, 0x0000'000a'0000'0003ULL);
  constexpr auto kUminv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uminv %s0, %1.4s");
  __uint128_t res = kUminv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), 3U);
}

TEST(Arm64InsnTest, AddvInt32x4) {
  __uint128_t arg = MakeUInt128(0x0000'0001'0000'0002ULL, 0x0000'0003'0000'0004ULL);
  constexpr auto kAddv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addv %s0, %1.4s");
  __uint128_t res = kAddv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, FmaxnmvF32x4) {
  __uint128_t arg = MakeF32x4(1.0f, 5.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), 3.0f);
  constexpr auto kFmaxnmv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxnmv %s0, %1.4s");
  __uint128_t res = kFmaxnmv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), std::bit_cast<uint32_t>(5.0f));
}

TEST(Arm64InsnTest, FminnmvF32x4) {
  __uint128_t arg = MakeF32x4(5.0f, 1.0f, std::bit_cast<float>(kDefaultNaN32AsInteger), 3.0f);
  constexpr auto kFminnmv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminnmv %s0, %1.4s");
  __uint128_t res = kFminnmv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), std::bit_cast<uint32_t>(1.0f));
}

TEST(Arm64InsnTest, FmaxvF32x4) {
  __uint128_t arg = MakeF32x4(1.0f, 4.0f, 2.0f, 3.0f);
  constexpr auto kFmaxv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmaxv %s0, %1.4s");
  __uint128_t res = kFmaxv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), std::bit_cast<uint32_t>(4.0f));
}

TEST(Arm64InsnTest, FminvF32x4) {
  __uint128_t arg = MakeF32x4(4.0f, 1.0f, 2.0f, 3.0f);
  constexpr auto kFminv = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fminv %s0, %1.4s");
  __uint128_t res = kFminv(arg);
  EXPECT_EQ(static_cast<uint32_t>(res), std::bit_cast<uint32_t>(1.0f));
}

}  // namespace
