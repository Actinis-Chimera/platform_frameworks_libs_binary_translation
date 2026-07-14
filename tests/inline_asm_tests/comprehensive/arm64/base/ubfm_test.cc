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

// --- UBFIZ (Unsigned Bitfield Insert with Zero) Tests ---

TEST(Arm64InsnTest, Ubfiz_64) {
  constexpr auto ubfiz_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfiz %x0, %x1, #8, #8");

  // Insert 8 bits from src at lsb 8, zero-extend other bits.
  EXPECT_EQ(ubfiz_64(0xabULL), 0x0000'0000'0000'ab00ULL);
}

TEST(Arm64InsnTest, Ubfiz_32) {
  constexpr auto ubfiz_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfiz %w0, %w1, #4, #4");

  // Insert 4 bits from src at lsb 4, zero-extend other bits.
  EXPECT_EQ(static_cast<uint32_t>(ubfiz_32(0xaU)), 0x0000'00a0U);
}

// --- UBFX (Unsigned Bitfield Extract) Tests ---

TEST(Arm64InsnTest, Ubfx_64) {
  constexpr auto ubfx_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfx %x0, %x1, #8, #8");

  // Extract 8 bits starting at bit 8 (0xab), zero-extend to 64 bits.
  EXPECT_EQ(ubfx_64(0x1234'ab00ULL), 0x0000'0000'0000'00abULL);
}

TEST(Arm64InsnTest, Ubfx_32) {
  constexpr auto ubfx_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfx %w0, %w1, #4, #4");

  // Extract 4 bits starting at bit 4 (0xa), zero-extend to 32 bits.
  EXPECT_EQ(static_cast<uint32_t>(ubfx_32(0x1234'56a0U)), 0x0000'000aU);
}

// --- UBFM (Unsigned Bitfield Move) Tests ---

TEST(Arm64InsnTest, Ubfm_64) {
  constexpr auto ubfm_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfm %x0, %x1, #0, #7");

  // Equivalent to uxtb 64-bit: zero-extend 8-bit value.
  EXPECT_EQ(ubfm_64(0xffff'ffff'ffff'ffabULL), 0x0000'0000'0000'00abULL);
}

TEST(Arm64InsnTest, Ubfm_32) {
  constexpr auto ubfm_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ubfm %w0, %w1, #0, #15");

  // Equivalent to uxth 32-bit: zero-extend 16-bit value.
  EXPECT_EQ(static_cast<uint32_t>(ubfm_32(0xffff'1234U)), 0x0000'1234U);
}

// --- UXTB (Unsigned Extend Byte) Tests ---

TEST(Arm64InsnTest, Uxtb) {
  constexpr auto uxtb = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("uxtb %w0, %w1");

  // Zero-extend byte to 32 bits.
  EXPECT_EQ(static_cast<uint32_t>(uxtb(0xffff'ffabU)), 0x0000'00abU);
}

// --- UXTH (Unsigned Extend Halfword) Tests ---

TEST(Arm64InsnTest, Uxth) {
  constexpr auto uxth = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("uxth %w0, %w1");

  // Zero-extend halfword to 32 bits.
  EXPECT_EQ(static_cast<uint32_t>(uxth(0xffff'abcdU)), 0x0000'abcdU);
}

}  // namespace
