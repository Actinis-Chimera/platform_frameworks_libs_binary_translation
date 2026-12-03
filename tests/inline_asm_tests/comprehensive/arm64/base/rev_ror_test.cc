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

// --- REV (Byte Reverse) Tests ---

TEST(Arm64InsnTest, Rev_64) {
  constexpr auto rev_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev %x0, %x1");

  // Reverses all 8 bytes.
  EXPECT_EQ(rev_64(0x1234'5678'9abc'def0ULL), 0xf0de'bc9a'7856'3412ULL);
}

TEST(Arm64InsnTest, Rev_32) {
  constexpr auto rev_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev %w0, %w1");

  // Reverses all 4 bytes.
  EXPECT_EQ(static_cast<uint32_t>(rev_32(0x1234'5678U)), 0x7856'3412U);
}

TEST(Arm64InsnTest, Rev16_64) {
  constexpr auto kRev1664 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev16 %x0, %x1");

  // Reverses bytes within each 16-bit halfword across 64 bits.
  EXPECT_EQ(kRev1664(0x1122'3344'5566'7788ULL), 0x2211'4433'6655'8877ULL);
}

TEST(Arm64InsnTest, Rev16_32) {
  constexpr auto kRev1632 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev16 %w0, %w1");

  // Reverses bytes within each 16-bit halfword across 32 bits.
  EXPECT_EQ(static_cast<uint32_t>(kRev1632(0x1234'5678U)), 0x3412'7856U);
}

TEST(Arm64InsnTest, Rev32_64) {
  constexpr auto kRev3264 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev32 %x0, %x1");

  // Reverses bytes within each 32-bit word across 64 bits.
  EXPECT_EQ(kRev3264(0x1122'3344'5566'7788ULL), 0x4433'2211'8877'6655ULL);
}

TEST(Arm64InsnTest, Rev64_64) {
  constexpr auto kRev6464 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rev64 %x0, %x1");

  // Reverses all 8 bytes across 64 bits (alias of rev %x0, %x1).
  EXPECT_EQ(kRev6464(0x1234'5678'9abc'def0ULL), 0xf0de'bc9a'7856'3412ULL);
}

// --- ROR (Rotate Right Immediate) Tests ---

TEST(Arm64InsnTest, Ror_Imm64) {
  constexpr auto ror_imm_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ror %x0, %x1, #16");

  // Rotate right 64-bit value by 16 bits.
  EXPECT_EQ(ror_imm_64(0x1234'5678'9abc'def0ULL), 0xdef0'1234'5678'9abcULL);
}

TEST(Arm64InsnTest, Ror_Imm32) {
  constexpr auto ror_imm_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("ror %w0, %w1, #8");

  // Rotate right 32-bit value by 8 bits.
  EXPECT_EQ(static_cast<uint32_t>(ror_imm_32(0x1234'5678U)), 0x7812'3456U);
}

// --- RORV (Rotate Right Variable) Tests ---

TEST(Arm64InsnTest, Rorv_64) {
  constexpr auto rorv_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("rorv %x0, %x1, %x2");

  // Rotate right 64-bit value by 16 bits.
  EXPECT_EQ(rorv_64(0x1234'5678'9abc'def0ULL, 16ULL), 0xdef0'1234'5678'9abcULL);

  // Rotation amount modulo 64 (80 % 64 = 16).
  EXPECT_EQ(rorv_64(0x1234'5678'9abc'def0ULL, 80ULL), 0xdef0'1234'5678'9abcULL);
}

TEST(Arm64InsnTest, Rorv_32) {
  constexpr auto rorv_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("rorv %w0, %w1, %w2");

  // Rotate right 32-bit value by 8 bits.
  EXPECT_EQ(static_cast<uint32_t>(rorv_32(0x1234'5678U, 8U)), 0x7812'3456U);

  // Rotation amount modulo 32 (40 % 32 = 8).
  EXPECT_EQ(static_cast<uint32_t>(rorv_32(0x1234'5678U, 40U)), 0x7812'3456U);
}

}  // namespace
