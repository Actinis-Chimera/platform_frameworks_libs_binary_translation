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

// --- MOVZ (Move Wide with Zero) Tests ---

TEST(Arm64InsnTest, Movz_64) {
  constexpr auto movz_64_lsl0 = ASM_INSN_WRAP_FUNC_R_RES("movz %x0, #0x1234, lsl #0");
  constexpr auto movz_64_lsl16 = ASM_INSN_WRAP_FUNC_R_RES("movz %x0, #0x1234, lsl #16");
  constexpr auto movz_64_lsl32 = ASM_INSN_WRAP_FUNC_R_RES("movz %x0, #0x1234, lsl #32");
  constexpr auto movz_64_lsl48 = ASM_INSN_WRAP_FUNC_R_RES("movz %x0, #0x1234, lsl #48");

  EXPECT_EQ(movz_64_lsl0(), 0x1234ULL);
  EXPECT_EQ(movz_64_lsl16(), 0x1234'0000ULL);
  EXPECT_EQ(movz_64_lsl32(), 0x1234'0000'0000ULL);
  EXPECT_EQ(movz_64_lsl48(), 0x1234'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, Movz_32) {
  constexpr auto movz_32_lsl0 = ASM_INSN_WRAP_FUNC_R_RES("movz %w0, #0x5678, lsl #0");
  constexpr auto movz_32_lsl16 = ASM_INSN_WRAP_FUNC_R_RES("movz %w0, #0x5678, lsl #16");

  EXPECT_EQ(static_cast<uint32_t>(movz_32_lsl0()), 0x5678U);
  EXPECT_EQ(static_cast<uint32_t>(movz_32_lsl16()), 0x5678'0000U);
}

// --- MOVN (Move Wide with NOT / Inverted) Tests ---

TEST(Arm64InsnTest, Movn_64) {
  constexpr auto movn_64_lsl0 = ASM_INSN_WRAP_FUNC_R_RES("movn %x0, #0x1234, lsl #0");
  constexpr auto movn_64_lsl16 = ASM_INSN_WRAP_FUNC_R_RES("movn %x0, #0x1234, lsl #16");

  EXPECT_EQ(movn_64_lsl0(), ~0x1234ULL);
  EXPECT_EQ(movn_64_lsl16(), ~0x1234'0000ULL);
}

TEST(Arm64InsnTest, Movn_32) {
  constexpr auto movn_32_lsl0 = ASM_INSN_WRAP_FUNC_R_RES("movn %w0, #0x5678, lsl #0");
  constexpr auto movn_32_lsl16 = ASM_INSN_WRAP_FUNC_R_RES("movn %w0, #0x5678, lsl #16");

  EXPECT_EQ(static_cast<uint32_t>(movn_32_lsl0()), static_cast<uint32_t>(~0x5678U));
  EXPECT_EQ(static_cast<uint32_t>(movn_32_lsl16()), static_cast<uint32_t>(~0x5678'0000U));
}

// --- MOVK (Move Wide with Keep) Tests ---

TEST(Arm64InsnTest, Movk_64) {
  constexpr auto movk_64_lsl16 = ASM_INSN_WRAP_FUNC_R_INOUT("movk %x0, #0xabcd, lsl #16");

  // Keep existing bits, replace bits [31:16] with 0xabcd.
  EXPECT_EQ(movk_64_lsl16(0ULL), 0xabcd'0000ULL);
  EXPECT_EQ(movk_64_lsl16(0xffff'ffff'ffff'ffffULL), 0xffff'ffff'abcd'ffffULL);
}

TEST(Arm64InsnTest, Movk_32) {
  constexpr auto movk_32_lsl16 = ASM_INSN_WRAP_FUNC_R_INOUT("movk %w0, #0xabcd, lsl #16");

  // Keep existing bits, replace bits [31:16] with 0xabcd in 32-bit register.
  EXPECT_EQ(static_cast<uint32_t>(movk_32_lsl16(0U)), 0xabcd'0000U);
  EXPECT_EQ(static_cast<uint32_t>(movk_32_lsl16(0xffff'ffffU)), 0xabcd'ffffU);
}

}  // namespace
