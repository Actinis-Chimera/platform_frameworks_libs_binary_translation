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

// --- BFM (Bitfield Move) Tests ---

TEST(Arm64InsnTest, Bfm_64) {
  constexpr auto kBfm64Extract = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %x0, %x1, #4, #11");
  constexpr auto kBfm64Insert = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %x0, %x1, #60, #7");
  uint64_t dst = 0x1111'1111'1111'1111ULL;
  uint64_t src = 0xaaaa'aaaa'aaaa'aaaaULL;

  // When imms >= immr (#4, #11, width = 8), extracts bits [11:4] (0xaa) from src into dst at bits
  // [7:0].
  EXPECT_EQ(kBfm64Extract(src, dst), 0x1111'1111'1111'11aaULL);

  // When imms < immr (#60, #7, width = 8), inserts bits [7:0] (0xaa) from src into dst at bits
  // [11:4].
  EXPECT_EQ(kBfm64Insert(src, dst), 0x1111'1111'1111'1aa1ULL);
}

TEST(Arm64InsnTest, Bfm_32) {
  constexpr auto kBfm32Extract = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %w0, %w1, #4, #11");
  constexpr auto kBfm32Insert = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfm %w0, %w1, #28, #7");
  uint32_t dst = 0x1111'1111U;
  uint32_t src = 0xaaaa'aaaaU;

  // When imms >= immr (#4, #11, width = 8), extracts bits [11:4] (0xaa) from src into dst at bits
  // [7:0].
  EXPECT_EQ(static_cast<uint32_t>(kBfm32Extract(src, dst)), 0x1111'11aaU);

  // When imms < immr (#28, #7, width = 8), inserts bits [7:0] (0xaa) from src into dst at bits
  // [11:4].
  EXPECT_EQ(static_cast<uint32_t>(kBfm32Insert(src, dst)), 0x1111'1aa1U);
}

// --- BFI (Bitfield Insert) Tests ---

TEST(Arm64InsnTest, Bfi_64) {
  constexpr auto kBfi64 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfi %x0, %x1, #4, #8");
  uint64_t dst = 0x1111'1111'1111'1111ULL;
  uint64_t src = 0xaaaa'aaaa'aaaa'aaaaULL;

  // Insert 8 bits from src (lower 8 bits: 0xaa) into dst starting at bit 4.
  // dst should become 0x1111'1111'1111'1aa1ULL.
  EXPECT_EQ(kBfi64(src, dst), 0x1111'1111'1111'1aa1ULL);
}

TEST(Arm64InsnTest, Bfi_32) {
  constexpr auto kBfi32 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfi %w0, %w1, #4, #8");
  uint32_t dst = 0x1111'1111U;
  uint32_t src = 0xaaaa'aaaaU;

  // Insert 8 bits from src (lower 8 bits: 0xaa) into dst starting at bit 4.
  // dst should become 0x1111'1aa1U.
  EXPECT_EQ(static_cast<uint32_t>(kBfi32(src, dst)), 0x1111'1aa1U);
}

// --- BFC (Bitfield Clear) Tests ---

TEST(Arm64InsnTest, Bfc_64) {
  constexpr auto kBfc64 = ASM_INSN_WRAP_FUNC_R_RES_0_ARG("bfc %x0, #4, #8");
  uint64_t dst = 0xffff'ffff'ffff'ffffULL;

  // Clear 8 bits starting at bit 4.
  // dst should become 0xffff'ffff'ffff'f00fULL.
  EXPECT_EQ(kBfc64(dst), 0xffff'ffff'ffff'f00fULL);
}

TEST(Arm64InsnTest, Bfc_32) {
  constexpr auto kBfc32 = ASM_INSN_WRAP_FUNC_R_RES_0_ARG("bfc %w0, #4, #8");
  uint32_t dst = 0xffff'ffffU;

  // Clear 8 bits starting at bit 4.
  // dst should become 0xffff'f00fU.
  EXPECT_EQ(static_cast<uint32_t>(kBfc32(dst)), 0xffff'f00fU);
}

// --- BFXIL (Bitfield Extract and Insert Low) Tests ---

TEST(Arm64InsnTest, Bfxil_64) {
  constexpr auto kBfxil64 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfxil %x0, %x1, #4, #8");
  uint64_t dst = 0x1111'1111'1111'1111ULL;
  uint64_t src = 0xaaaa'aaaa'aaaa'aaaaULL;

  // Extract 8 bits from src starting at bit 4 (0xaa), insert into dst at bit 0.
  // dst should become 0x1111'1111'1111'11aaULL.
  EXPECT_EQ(kBfxil64(src, dst), 0x1111'1111'1111'11aaULL);
}

TEST(Arm64InsnTest, Bfxil_32) {
  constexpr auto kBfxil32 = ASM_INSN_WRAP_FUNC_R_RES_R0_ARG("bfxil %w0, %w1, #4, #8");
  uint32_t dst = 0x1111'1111U;
  uint32_t src = 0xaaaa'aaaaU;

  // Extract 8 bits from src starting at bit 4 (0xaa), insert into dst at bit 0.
  // dst should become 0x1111'11aaU.
  EXPECT_EQ(static_cast<uint32_t>(kBfxil32(src, dst)), 0x1111'11aaU);
}

}  // namespace
