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

// --- SBFIZ (Signed Bitfield Insert with Zero) Tests ---

TEST(Arm64InsnTest, Sbfiz_64) {
  constexpr auto sbfiz_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfiz %x0, %x1, #8, #8");

  // Insert 8 bits from src at lsb 8, sign-extend from bit 15 (0x80 -> 0x8000 -> sign-extended).
  EXPECT_EQ(sbfiz_64(0x80ULL), 0xffff'ffff'ffff'8000ULL);
}

TEST(Arm64InsnTest, Sbfiz_32) {
  constexpr auto sbfiz_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfiz %w0, %w1, #4, #4");

  // Insert 4 bits from src at lsb 4, sign-extend from bit 7 (0x8 -> 0x80 -> sign-extended).
  EXPECT_EQ(static_cast<uint32_t>(sbfiz_32(0x8U)), 0xffff'ff80U);
}

// --- SBFX (Signed Bitfield Extract) Tests ---

TEST(Arm64InsnTest, Sbfx_64) {
  constexpr auto sbfx_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfx %x0, %x1, #8, #8");

  // Extract 8 bits starting at bit 8 (0x80), sign-extend to 64 bits.
  EXPECT_EQ(sbfx_64(0x8000ULL), 0xffff'ffff'ffff'ff80ULL);
}

TEST(Arm64InsnTest, Sbfx_32) {
  constexpr auto sbfx_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfx %w0, %w1, #4, #4");

  // Extract 4 bits starting at bit 4 (0x8), sign-extend to 32 bits.
  EXPECT_EQ(static_cast<uint32_t>(sbfx_32(0x80U)), 0xffff'fff8U);
}

// --- SBFM (Signed Bitfield Move) Tests ---

TEST(Arm64InsnTest, Sbfm_64) {
  constexpr auto sbfm_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfm %x0, %x1, #0, #7");

  // Equivalent to sxtb 64-bit: sign-extend 8-bit value.
  EXPECT_EQ(sbfm_64(0x80ULL), 0xffff'ffff'ffff'ff80ULL);
}

TEST(Arm64InsnTest, Sbfm_32) {
  constexpr auto sbfm_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sbfm %w0, %w1, #0, #15");

  // Equivalent to sxth 32-bit: sign-extend 16-bit value.
  EXPECT_EQ(static_cast<uint32_t>(sbfm_32(0x8000U)), 0xffff'8000U);
}

// --- SXTW (Sign Extend Word) Tests ---

TEST(Arm64InsnTest, Sxtw) {
  constexpr auto kSxtw = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sxtw %x0, %w1");

  EXPECT_EQ(kSxtw(0x8000'0000ULL), 0xffff'ffff'8000'0000ULL);
  EXPECT_EQ(kSxtw(0x7fff'ffffULL), 0x0000'0000'7fff'ffffULL);
}

}  // namespace
