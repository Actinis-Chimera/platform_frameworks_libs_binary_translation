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

// --- LDR / LDRSW / PRFM (Literal) Instructions ---

TEST(Arm64InsnTest, LdrLiteral_32) {
  constexpr auto kLdrLiteral32 = ASM_INSN_WRAP_FUNC_R_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x12345678\n\t"
      "2:\n\t"
      "ldr %w0, 1b\n\t");
  EXPECT_EQ(kLdrLiteral32(), 0x1234'5678U);
}

TEST(Arm64InsnTest, LdrLiteral_64) {
  constexpr auto kLdrLiteral64 = ASM_INSN_WRAP_FUNC_R_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x12345678\n\t"
      ".word 0x9abcdef0\n\t"
      "2:\n\t"
      "ldr %x0, 1b\n\t");
  EXPECT_EQ(kLdrLiteral64(), 0x9abc'def0'1234'5678ULL);
}

TEST(Arm64InsnTest, LdrswLiteral) {
  constexpr auto kLdrswLiteral = ASM_INSN_WRAP_FUNC_R_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x80001234\n\t"
      "2:\n\t"
      "ldrsw %x0, 1b\n\t");
  EXPECT_EQ(kLdrswLiteral(), 0xffff'ffff'8000'1234ULL);
}

TEST(Arm64InsnTest, PrfmLiteral) {
  constexpr auto kPrfmLiteral = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x12345678\n\t"
      "2:\n\t"
      "prfm pldl1keep, 1b\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kPrfmLiteral(42ULL), 42ULL);
}

TEST(Arm64InsnTest, LdrLiteral_Fp32) {
  constexpr auto kLdrLiteralFp32 = ASM_INSN_WRAP_FUNC_W_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x3f800000\n\t"  // 1.0f.
      "2:\n\t"
      "ldr %s0, 1b\n\t");
  EXPECT_EQ(kLdrLiteralFp32(), MakeUInt128(0x3f80'0000U, 0));
}

TEST(Arm64InsnTest, LdrLiteral_Fp64) {
  constexpr auto kLdrLiteralFp64 = ASM_INSN_WRAP_FUNC_W_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x00000000\n\t"
      ".word 0x3ff00000\n\t"  // 1.0.
      "2:\n\t"
      "ldr %d0, 1b\n\t");
  EXPECT_EQ(kLdrLiteralFp64(), MakeUInt128(0x3ff0'0000'0000'0000ULL, 0));
}

TEST(Arm64InsnTest, LdrLiteral_Fp128) {
  constexpr auto kLdrLiteralFp128 = ASM_INSN_WRAP_FUNC_W_RES(
      "b 2f\n\t"
      "1:\n\t"
      ".word 0x11111111\n\t"
      ".word 0x22222222\n\t"
      ".word 0x33333333\n\t"
      ".word 0x44444444\n\t"
      "2:\n\t"
      "ldr %q0, 1b\n\t");
  EXPECT_EQ(kLdrLiteralFp128(), MakeUInt128(0x2222'2222'1111'1111ULL, 0x4444'4444'3333'3333ULL));
}

}  // namespace
