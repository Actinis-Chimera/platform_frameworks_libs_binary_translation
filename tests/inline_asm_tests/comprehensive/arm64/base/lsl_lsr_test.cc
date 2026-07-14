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

#include "utility.h"

namespace {

// --- LSL (Immediate) Tests ---

TEST(Arm64InsnTest, Lsl_Imm64) {
  constexpr auto lsl_imm_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("lsl %x0, %x1, #4");
  EXPECT_EQ(lsl_imm_64(0x0123ULL), 0x1230ULL);
}

TEST(Arm64InsnTest, Lsl_Imm32) {
  constexpr auto lsl_imm_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("lsl %w0, %w1, #4");
  EXPECT_EQ(static_cast<uint32_t>(lsl_imm_32(0x0123U)), 0x1230U);
}

// --- LSLV (Variable) Tests ---

TEST(Arm64InsnTest, Lslv_64) {
  constexpr auto lslv_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("lslv %x0, %x1, %x2");
  EXPECT_EQ(lslv_64(0x0123ULL, 4ULL), 0x1230ULL);
  // Shift amount modulo 64.
  EXPECT_EQ(lslv_64(0x0123ULL, 68ULL), 0x1230ULL);  // 68 % 64 = 4.
}

TEST(Arm64InsnTest, Lslv_32) {
  constexpr auto lslv_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("lslv %w0, %w1, %w2");
  EXPECT_EQ(static_cast<uint32_t>(lslv_32(0x0123U, 4U)), 0x1230U);
  // Shift amount modulo 32.
  EXPECT_EQ(static_cast<uint32_t>(lslv_32(0x0123U, 36U)), 0x1230U);  // 36 % 32 = 4.
}

// --- LSR (Immediate) Tests ---

TEST(Arm64InsnTest, Lsr_Imm64) {
  constexpr auto lsr_imm_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("lsr %x0, %x1, #4");
  // Zero extension on logical right shift of negative/high-bit number.
  EXPECT_EQ(lsr_imm_64(0xf000'0000'0000'0000ULL), 0x0f00'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, Lsr_Imm32) {
  constexpr auto lsr_imm_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("lsr %w0, %w1, #4");
  EXPECT_EQ(static_cast<uint32_t>(lsr_imm_32(0xf000'0000U)), 0x0f00'0000U);
}

// --- LSRV (Variable) Tests ---

TEST(Arm64InsnTest, Lsrv_64) {
  constexpr auto lsrv_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("lsrv %x0, %x1, %x2");
  EXPECT_EQ(lsrv_64(0xf000'0000'0000'0000ULL, 4ULL), 0x0f00'0000'0000'0000ULL);
  // Shift amount modulo 64.
  EXPECT_EQ(lsrv_64(0xf000'0000'0000'0000ULL, 68ULL), 0x0f00'0000'0000'0000ULL);  // 68 % 64 = 4.
}

TEST(Arm64InsnTest, Lsrv_32) {
  constexpr auto lsrv_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("lsrv %w0, %w1, %w2");
  EXPECT_EQ(static_cast<uint32_t>(lsrv_32(0xf000'0000U, 4U)), 0x0f00'0000U);
  // Shift amount modulo 32.
  EXPECT_EQ(static_cast<uint32_t>(lsrv_32(0xf000'0000U, 36U)), 0x0f00'0000U);  // 36 % 32 = 4.
}

}  // namespace
