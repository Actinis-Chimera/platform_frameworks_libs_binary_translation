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

// --- EOR (Bitwise Exclusive-OR) Tests ---

TEST(Arm64InsnTest, Eor64) {
  constexpr auto kEor64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eor %x0, %x1, %x2");

  // X ^ ~X = -1.
  EXPECT_EQ(kEor64(0xaaaa'aaaa'aaaa'aaaaULL, 0x5555'5555'5555'5555ULL), 0xffff'ffff'ffff'ffffULL);
  EXPECT_EQ(kEor64(0x1234'5678'9abc'def0ULL, 0xffff'ffff'ffff'ffffULL), 0xedcb'a987'6543'210fULL);
}

TEST(Arm64InsnTest, Eor32) {
  constexpr auto kEor32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eor %w0, %w1, %w2");

  // X ^ ~X = -1.
  EXPECT_EQ(static_cast<uint32_t>(kEor32(0x1234'5678U, 0xffff'ffffU)), 0xedcb'a987U);
}

TEST(Arm64InsnTest, Eor64_Imm) {
  constexpr auto kEor64Imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("eor %x0, %x1, #0xff");

  // Inverts the lower 8 bits.
  EXPECT_EQ(kEor64Imm(0x1234'5678'9abc'de00ULL), 0x1234'5678'9abc'deffULL);
}

TEST(Arm64InsnTest, Eor32_Imm) {
  constexpr auto kEor32Imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("eor %w0, %w1, #0xff");

  // Inverts the lower 8 bits.
  EXPECT_EQ(static_cast<uint32_t>(kEor32Imm(0x1234'de00U)), 0x1234'deffU);
}

TEST(Arm64InsnTest, Eor64_Shifted) {
  constexpr auto kEor64Shifted = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eor %x0, %x1, %x2, lsl #4");

  // 0xf0 ^ (0x0f << 4) = 0xf0 ^ 0xf0 = 0.
  EXPECT_EQ(kEor64Shifted(0xf0ULL, 0x0fULL), 0ULL);
}

// --- ORR (Bitwise OR) Tests ---

TEST(Arm64InsnTest, Orr64) {
  constexpr auto kOrr64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orr %x0, %x1, %x2");

  // Bitwise OR combines set bits.
  EXPECT_EQ(kOrr64(0xaaaa'0000'0000'5555ULL, 0x0000'aaaa'5555'0000ULL), 0xaaaa'aaaa'5555'5555ULL);
}

TEST(Arm64InsnTest, Orr32) {
  constexpr auto kOrr32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orr %w0, %w1, %w2");

  // Bitwise OR combines set bits.
  EXPECT_EQ(static_cast<uint32_t>(kOrr32(0x1234'0000U, 0x0000'5678U)), 0x1234'5678U);
}

TEST(Arm64InsnTest, Orr64_Imm) {
  constexpr auto kOrr64Imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("orr %x0, %x1, #0xff");

  // Sets the lower 8 bits.
  EXPECT_EQ(kOrr64Imm(0x1234'5678'9abc'de00ULL), 0x1234'5678'9abc'deffULL);
}

TEST(Arm64InsnTest, Orr32_Imm) {
  constexpr auto kOrr32Imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("orr %w0, %w1, #0xff");

  // Sets the lower 8 bits.
  EXPECT_EQ(static_cast<uint32_t>(kOrr32Imm(0x1234'de00U)), 0x1234'deffU);
}

TEST(Arm64InsnTest, Orr64_Shifted) {
  constexpr auto kOrr64Shifted = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orr %x0, %x1, %x2, lsl #4");

  // 0x0f | (0x0f << 4) = 0x0f | 0xf0 = 0xff.
  EXPECT_EQ(kOrr64Shifted(0x0fULL, 0x0fULL), 0xffULL);
}

// --- ORN (Bitwise OR-NOT) Tests ---

TEST(Arm64InsnTest, Orn64) {
  constexpr auto kOrn64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orn %x0, %x1, %x2");

  // 0 | ~0 = -1.
  EXPECT_EQ(kOrn64(0ULL, 0ULL), 0xffff'ffff'ffff'ffffULL);

  // X | ~X = -1.
  EXPECT_EQ(kOrn64(0x1234'5678'9abc'def0ULL, 0x1234'5678'9abc'def0ULL), 0xffff'ffff'ffff'ffffULL);

  // 0xff | ~(-1) = 0xff | 0 = 0xff.
  EXPECT_EQ(kOrn64(0x0000'0000'0000'00ffULL, 0xffff'ffff'ffff'ffffULL), 0x0000'0000'0000'00ffULL);
}

TEST(Arm64InsnTest, Orn32) {
  constexpr auto kOrn32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orn %w0, %w1, %w2");

  // 0 | ~0 = -1.
  EXPECT_EQ(static_cast<uint32_t>(kOrn32(0U, 0U)), 0xffff'ffffU);
}

TEST(Arm64InsnTest, Orn64_Shifted) {
  constexpr auto kOrn64Shifted = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("orn %x0, %x1, %x2, lsl #4");

  // 0 | ~(1 << 4) = ~16.
  EXPECT_EQ(kOrn64Shifted(0ULL, 1ULL), 0xffff'ffff'ffff'ffefULL);
}

}  // namespace
