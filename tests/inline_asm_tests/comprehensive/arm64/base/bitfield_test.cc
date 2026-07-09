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

// --- BFI (Bitfield Insert) Tests ---

TEST(Arm64InsnTest, Bfi_64) {
  constexpr auto bfi_64 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfi %x0, %x1, #4, #8");
  uint64_t dst = 0x1111'1111'1111'1111ULL;
  uint64_t src = 0xaaaa'aaaa'aaaa'aaaaULL;

  // Insert 8 bits from src (lower 8 bits: 0xaa) into dst starting at bit 4.
  // dst should become 0x1111'1111'1111'1aa1ULL
  EXPECT_EQ(bfi_64(src, dst), 0x1111'1111'1111'1aa1ULL);
}

TEST(Arm64InsnTest, Bfi_32) {
  constexpr auto bfi_32 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfi %w0, %w1, #4, #8");
  uint32_t dst = 0x1111'1111U;
  uint32_t src = 0xaaaa'aaaaU;

  // Insert 8 bits from src (lower 8 bits: 0xaa) into dst starting at bit 4.
  // dst should become 0x1111'1aa1U
  EXPECT_EQ(static_cast<uint32_t>(bfi_32(src, dst)), 0x1111'1aa1U);
}

// --- BFC (Bitfield Clear) Tests ---

TEST(Arm64InsnTest, Bfc_64) {
  constexpr auto bfc_64 = ASM_INSN_WRAP_FUNC_R_RES_0_ARG("bfc %x0, #4, #8");
  uint64_t dst = 0xffff'ffff'ffff'ffffULL;

  // Clear 8 bits starting at bit 4.
  // dst should become 0xffff'ffff'ffff'f00fULL
  EXPECT_EQ(bfc_64(dst), 0xffff'ffff'ffff'f00fULL);
}

TEST(Arm64InsnTest, Bfc_32) {
  constexpr auto bfc_32 = ASM_INSN_WRAP_FUNC_R_RES_0_ARG("bfc %w0, #4, #8");
  uint32_t dst = 0xffff'ffffU;

  // Clear 8 bits starting at bit 4.
  // dst should become 0xffff'f00fU
  EXPECT_EQ(static_cast<uint32_t>(bfc_32(dst)), 0xffff'f00fU);
}

// --- BFXIL (Bitfield Extract and Insert Low) Tests ---

TEST(Arm64InsnTest, Bfxil_64) {
  constexpr auto bfxil_64 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfxil %x0, %x1, #4, #8");
  uint64_t dst = 0x1111'1111'1111'1111ULL;
  uint64_t src = 0xaaaa'aaaa'aaaa'aaaaULL;

  // Extract 8 bits from src starting at bit 4 (0xaa), insert into dst at bit 0.
  // dst should become 0x1111'1111'1111'11aaULL
  EXPECT_EQ(bfxil_64(src, dst), 0x1111'1111'1111'11aaULL);
}

TEST(Arm64InsnTest, Bfxil_32) {
  constexpr auto bfxil_32 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfxil %w0, %w1, #4, #8");
  uint32_t dst = 0x1111'1111U;
  uint32_t src = 0xaaaa'aaaaU;

  // Extract 8 bits from src starting at bit 4 (0xaa), insert into dst at bit 0.
  // dst should become 0x1111'11aaU
  EXPECT_EQ(static_cast<uint32_t>(bfxil_32(src, dst)), 0x1111'11aaU);
}

}  // namespace
