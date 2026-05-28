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

#include <cstdint>
#include <cstring>
#include <limits>

#include "utility.h"

namespace {

// --- SMOV (Signed Move vector element to GPR) Tests ---

constexpr auto Smov_w_b_idx0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[0]");
constexpr auto Smov_w_b_idx1 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[1]");
constexpr auto Smov_w_b_idx11 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[11]");
constexpr auto Smov_w_b_idx15 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.b[15]");

constexpr auto Smov_x_b_idx0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.b[0]");
constexpr auto Smov_x_b_idx1 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.b[1]");
constexpr auto Smov_x_b_idx11 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.b[11]");

constexpr auto Smov_w_h_idx0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.h[0]");
constexpr auto Smov_w_h_idx3 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.h[3]");
constexpr auto Smov_w_h_idx7 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %w0, %1.h[7]");

constexpr auto Smov_x_h_idx0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.h[0]");
constexpr auto Smov_x_h_idx3 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.h[3]");

constexpr auto Smov_x_s_idx0 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.s[0]");
constexpr auto Smov_x_s_idx1 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.s[1]");
constexpr auto Smov_x_s_idx3 = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("smov %x0, %1.s[3]");

TEST(Arm64InsnTest, Smov_Bytes) {
  int8_t bytes[16] = {10, -10, 127, -128, 0, 1, -1, 100, 20, -20, 50, -50, 0, 0, 0, 0};
  __uint128_t arg;
  std::memcpy(&arg, bytes, 16);

  // 32-bit GPR (returns zero-extended uint64_t, cast to int32_t to verify sign extension)
  EXPECT_EQ(static_cast<int32_t>(Smov_w_b_idx0(arg)), 10);
  EXPECT_EQ(static_cast<int32_t>(Smov_w_b_idx1(arg)), -10);
  EXPECT_EQ(static_cast<int32_t>(Smov_w_b_idx11(arg)), -50);
  EXPECT_EQ(static_cast<int32_t>(Smov_w_b_idx15(arg)), 0);

  // 64-bit GPR (returns sign-extended uint64_t, cast to int64_t)
  EXPECT_EQ(static_cast<int64_t>(Smov_x_b_idx0(arg)), 10LL);
  EXPECT_EQ(static_cast<int64_t>(Smov_x_b_idx1(arg)), -10LL);
  EXPECT_EQ(static_cast<int64_t>(Smov_x_b_idx11(arg)), -50LL);
}

TEST(Arm64InsnTest, Smov_Halfwords) {
  int16_t lanes[8] = {1000, -1000, 32767, -32768, 0, 1, -1, 10000};
  __uint128_t arg;
  std::memcpy(&arg, lanes, 16);

  // 32-bit GPR
  EXPECT_EQ(static_cast<int32_t>(Smov_w_h_idx0(arg)), 1000);
  EXPECT_EQ(static_cast<int32_t>(Smov_w_h_idx3(arg)), -32768);
  EXPECT_EQ(static_cast<int32_t>(Smov_w_h_idx7(arg)), 10000);

  // 64-bit GPR
  EXPECT_EQ(static_cast<int64_t>(Smov_x_h_idx0(arg)), 1000LL);
  EXPECT_EQ(static_cast<int64_t>(Smov_x_h_idx3(arg)), -32768LL);
}

TEST(Arm64InsnTest, Smov_Words) {
  int32_t lanes[4] = {100000, -100000, 2147483647, -2147483648};
  __uint128_t arg;
  std::memcpy(&arg, lanes, 16);

  // 64-bit GPR
  EXPECT_EQ(static_cast<int64_t>(Smov_x_s_idx0(arg)), 100000LL);
  EXPECT_EQ(static_cast<int64_t>(Smov_x_s_idx1(arg)), -100000LL);
  EXPECT_EQ(static_cast<int64_t>(Smov_x_s_idx3(arg)), -2147483648LL);
}

}  // namespace
