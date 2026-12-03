/*
 * Copyright (C) 2026 The Android Open Source Project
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
#include <limits>

#include "utility.h"

namespace {

// --- FCMP (Floating-point Compare) Tests ---

constexpr auto Fcmp_s = ASM_INSN_WRAP_FUNC_R_RES_WW_ARG_CLOBBER(
    "fcmp %s1, %s2\n\t"
    "mrs %x0, nzcv",
    ("cc"));

constexpr auto Fcmp_d = ASM_INSN_WRAP_FUNC_R_RES_WW_ARG_CLOBBER(
    "fcmp %d1, %d2\n\t"
    "mrs %x0, nzcv",
    ("cc"));

constexpr auto Fcmp_s_zero = ASM_INSN_WRAP_FUNC_R_RES_W_ARG_CLOBBER(
    "fcmp %s1, #0.0\n\t"
    "mrs %x0, nzcv",
    ("cc"));

constexpr auto Fcmp_d_zero = ASM_INSN_WRAP_FUNC_R_RES_W_ARG_CLOBBER(
    "fcmp %d1, #0.0\n\t"
    "mrs %x0, nzcv",
    ("cc"));

// --- FCCMP (Floating-point Conditional Compare) Tests ---
constexpr auto Fccmp_s_eq_5 = ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG("fccmp %s1, %s2, #5, eq");
constexpr auto Fccmp_d_eq_5 = ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG("fccmp %d1, %d2, #5, eq");
constexpr auto Fccmp_s_ne_10 = ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG("fccmp %s1, %s2, #10, ne");

// NZCV flags mask
constexpr uint64_t kNzcvMask = 0x0000'0000'f000'0000ULL;
constexpr uint64_t kFlagN = 0x0000'0000'8000'0000ULL;
constexpr uint64_t kFlagZ = 0x0000'0000'4000'0000ULL;
constexpr uint64_t kFlagC = 0x0000'0000'2000'0000ULL;
constexpr uint64_t kFlagV = 0x0000'0000'1000'0000ULL;

constexpr uint64_t kCondEqual = kFlagZ | kFlagC;
constexpr uint64_t kCondLess = kFlagN;
constexpr uint64_t kCondGreater = kFlagC;
constexpr uint64_t kCondUnordered = kFlagC | kFlagV;

TEST(Arm64InsnTest, Fcmp_Scalar32_Register) {
  // A < B (2.0 vs 3.0) -> Less than
  EXPECT_EQ(Fcmp_s(MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(3.0f), 0)) & kNzcvMask,
            kCondLess);

  // A > B (3.0 vs 2.0) -> Greater than
  EXPECT_EQ(Fcmp_s(MakeUInt128(AsU32(3.0f), 0), MakeUInt128(AsU32(2.0f), 0)) & kNzcvMask,
            kCondGreater);

  // A == B (2.0 vs 2.0) -> Equal
  EXPECT_EQ(Fcmp_s(MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(2.0f), 0)) & kNzcvMask,
            kCondEqual);

  // A vs NaN -> Unordered
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_EQ(Fcmp_s(MakeUInt128(AsU32(2.0f), 0), MakeUInt128(AsU32(nan), 0)) & kNzcvMask,
            kCondUnordered);
}

TEST(Arm64InsnTest, Fcmp_Scalar64_Register) {
  EXPECT_EQ(Fcmp_d(MakeUInt128(AsU64(2.0), 0), MakeUInt128(AsU64(3.0), 0)) & kNzcvMask, kCondLess);
  EXPECT_EQ(Fcmp_d(MakeUInt128(AsU64(3.0), 0), MakeUInt128(AsU64(2.0), 0)) & kNzcvMask,
            kCondGreater);
  EXPECT_EQ(Fcmp_d(MakeUInt128(AsU64(2.0), 0), MakeUInt128(AsU64(2.0), 0)) & kNzcvMask, kCondEqual);
}

TEST(Arm64InsnTest, Fcmp_Scalar32_Zero) {
  // A > 0 (2.0 vs 0.0) -> Greater than
  EXPECT_EQ(Fcmp_s_zero(MakeUInt128(AsU32(2.0f), 0)) & kNzcvMask, kCondGreater);

  // A < 0 (-2.0 vs 0.0) -> Less than
  EXPECT_EQ(Fcmp_s_zero(MakeUInt128(AsU32(-2.0f), 0)) & kNzcvMask, kCondLess);

  // A == 0 (0.0 vs 0.0) -> Equal
  EXPECT_EQ(Fcmp_s_zero(MakeUInt128(AsU32(0.0f), 0)) & kNzcvMask, kCondEqual);

  // A == 0 (-0.0 vs 0.0) -> Equal
  EXPECT_EQ(Fcmp_s_zero(MakeUInt128(AsU32(-0.0f), 0)) & kNzcvMask, kCondEqual);

  // NaN vs 0 -> Unordered
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_EQ(Fcmp_s_zero(MakeUInt128(AsU32(nan), 0)) & kNzcvMask, kCondUnordered);
}

TEST(Arm64InsnTest, Fcmp_Scalar64_Zero) {
  EXPECT_EQ(Fcmp_d_zero(MakeUInt128(AsU64(2.0), 0)) & kNzcvMask, kCondGreater);
  EXPECT_EQ(Fcmp_d_zero(MakeUInt128(AsU64(-2.0), 0)) & kNzcvMask, kCondLess);
  EXPECT_EQ(Fcmp_d_zero(MakeUInt128(AsU64(0.0), 0)) & kNzcvMask, kCondEqual);
}

TEST(Arm64InsnTest, Fccmp_Scalar32) {
  __uint128_t arg1 = MakeUInt128(AsU32(2.0f), 0);
  __uint128_t arg2 = MakeUInt128(AsU32(3.0f), 0);
  __uint128_t arg3 = MakeUInt128(AsU32(3.0f), 0);
  __uint128_t arg4 = MakeUInt128(AsU32(2.0f), 0);

  // 1. Condition passes (initial Z=1 -> eq passes)
  // 2.0 vs 3.0 (Less) -> expected kCondLess (0x80000000)
  EXPECT_EQ(Fccmp_s_eq_5(arg1, arg2, kFlagZ) & kNzcvMask, kCondLess);
  // 3.0 vs 2.0 (Greater) -> expected kCondGreater (0x20000000)
  EXPECT_EQ(Fccmp_s_eq_5(arg3, arg4, kFlagZ) & kNzcvMask, kCondGreater);

  // 2. Condition fails (initial Z=0 -> eq fails)
  // expected immediate #5 (0x50000000)
  EXPECT_EQ(Fccmp_s_eq_5(arg1, arg2, kFlagN) & kNzcvMask, 0x0000'0000'5000'0000ULL);

  // 3. Condition passes (initial Z=0 -> ne passes)
  // 3.0 vs 2.0 (Greater) -> expected kCondGreater (0x20000000)
  EXPECT_EQ(Fccmp_s_ne_10(arg3, arg4, kFlagN) & kNzcvMask, kCondGreater);

  // 4. Condition fails (initial Z=1 -> ne fails)
  // expected immediate #10 (0xa0000000)
  EXPECT_EQ(Fccmp_s_ne_10(arg3, arg4, kFlagZ) & kNzcvMask, 0x0000'0000'a000'0000ULL);
}

TEST(Arm64InsnTest, Fccmp_Scalar64) {
  __uint128_t arg1 = MakeUInt128(AsU64(2.0), 0);
  __uint128_t arg2 = MakeUInt128(AsU64(3.0), 0);

  // Pass (eq passes with Z=1)
  EXPECT_EQ(Fccmp_d_eq_5(arg1, arg2, kFlagZ) & kNzcvMask, kCondLess);
  // Fail (eq fails with Z=0)
  EXPECT_EQ(Fccmp_d_eq_5(arg1, arg2, kFlagN) & kNzcvMask, 0x0000'0000'5000'0000ULL);
}

}  // namespace
