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

#include "utility.h"

namespace {

// --- FMOV (scalar) Tests ---

constexpr auto Fmov_s_s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmov %s0, %s1");
constexpr auto Fmov_d_d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("fmov %d0, %d1");

constexpr auto Fmov_s_w = ASM_INSN_WRAP_FUNC_W_RES_R_ARG("fmov %s0, %w1");
constexpr auto Fmov_d_x = ASM_INSN_WRAP_FUNC_W_RES_R_ARG("fmov %d0, %x1");

constexpr auto Fmov_w_s = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fmov %w0, %s1");
constexpr auto Fmov_x_d = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fmov %x0, %d1");

// --- FMOV (scalar, immediate) Tests ---
auto Fmov_s_imm_1_0 = []() -> __uint128_t {
  __uint128_t res;
  asm("fmov %s0, #1.0" : "=w"(res));
  return res;
};
auto Fmov_s_imm_neg2_0 = []() -> __uint128_t {
  __uint128_t res;
  asm("fmov %s0, #-2.0" : "=w"(res));
  return res;
};
auto Fmov_d_imm_1_5 = []() -> __uint128_t {
  __uint128_t res;
  asm("fmov %d0, #1.5" : "=w"(res));
  return res;
};
auto Fmov_d_imm_neg0_5 = []() -> __uint128_t {
  __uint128_t res;
  asm("fmov %d0, #-0.5" : "=w"(res));
  return res;
};

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Fmov_Scalar_SimdToSimd) {
  EXPECT_EQ(Fmov_s_s(MakeUInt128(AsU32(1.0f), 0)), MakeUInt128(AsU32(1.0f), 0));
  EXPECT_EQ(Fmov_d_d(MakeUInt128(AsU64(2.0), 0)), MakeUInt128(AsU64(2.0), 0));
}

TEST(Arm64InsnTest, Fmov_Scalar_GprToSimd) {
  EXPECT_EQ(Fmov_s_w(0x3f800000U), MakeUInt128(0x3f800000U, 0));
  EXPECT_EQ(Fmov_d_x(0x4000000000000000ULL), MakeUInt128(0x4000000000000000ULL, 0));
}

TEST(Arm64InsnTest, Fmov_Scalar_SimdToGpr) {
  EXPECT_EQ(static_cast<uint32_t>(Fmov_w_s(MakeUInt128(0x3f800000U, 0))), 0x3f800000U);
  EXPECT_EQ(static_cast<uint64_t>(Fmov_x_d(MakeUInt128(0x4000000000000000ULL, 0))),
            0x4000000000000000ULL);
}

TEST(Arm64InsnTest, Fmov_Scalar_Immediate) {
  EXPECT_EQ(Fmov_s_imm_1_0(), MakeUInt128(AsU32(1.0f), 0));
  EXPECT_EQ(Fmov_s_imm_neg2_0(), MakeUInt128(AsU32(-2.0f), 0));
  EXPECT_EQ(Fmov_d_imm_1_5(), MakeUInt128(AsU64(1.5), 0));
  EXPECT_EQ(Fmov_d_imm_neg0_5(), MakeUInt128(AsU64(-0.5), 0));
}

}  // namespace
