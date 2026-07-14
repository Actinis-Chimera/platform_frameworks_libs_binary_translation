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

// --- LDR (Load Register) ---

TEST(Arm64InsnTest, Ldr32) {
  constexpr auto kLdr32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldr %w0, [%x2]");
  uint32_t mem = 0x1234'5678U;
  EXPECT_EQ(kLdr32(0U, &mem), 0x1234'5678U);
}

TEST(Arm64InsnTest, Ldr64) {
  constexpr auto kLdr64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldr %x0, [%x2]");
  uint64_t mem = 0x1234'5678'9abc'def0ULL;
  EXPECT_EQ(kLdr64(0ULL, &mem), 0x1234'5678'9abc'def0ULL);
}

// --- LDRB (Load Register Byte, Zero-Extended) ---

TEST(Arm64InsnTest, Ldrb) {
  constexpr auto kLdrb = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrb %w0, [%x2]");
  uint32_t mem = 0x1234'56abU;
  EXPECT_EQ(kLdrb(0U, &mem), 0x0000'00abU);
}

// --- LDRH (Load Register Halfword, Zero-Extended) ---

TEST(Arm64InsnTest, Ldrh) {
  constexpr auto kLdrh = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrh %w0, [%x2]");
  uint32_t mem = 0x1234'abcdU;
  EXPECT_EQ(kLdrh(0U, &mem), 0x0000'abcdU);
}

// --- LDRSB (Load Register Signed Byte) ---

TEST(Arm64InsnTest, Ldrsb32) {
  constexpr auto kLdrsb32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrsb %w0, [%x2]");
  int8_t mem = -10;
  EXPECT_EQ(kLdrsb32(0U, &mem), static_cast<int8_t>(-10));
}

TEST(Arm64InsnTest, Ldrsb64) {
  constexpr auto kLdrsb64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrsb %x0, [%x2]");
  int8_t mem = -10;
  EXPECT_EQ(kLdrsb64(0ULL, &mem), static_cast<int8_t>(-10));
}

// --- LDRSH (Load Register Signed Halfword) ---

TEST(Arm64InsnTest, Ldrsh32) {
  constexpr auto kLdrsh32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrsh %w0, [%x2]");
  int16_t mem = -500;
  EXPECT_EQ(kLdrsh32(0U, &mem), static_cast<int16_t>(-500));
}

TEST(Arm64InsnTest, Ldrsh64) {
  constexpr auto kLdrsh64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrsh %x0, [%x2]");
  int16_t mem = -500;
  EXPECT_EQ(kLdrsh64(0ULL, &mem), static_cast<int16_t>(-500));
}

// --- LDRSW (Load Register Signed Word) ---

TEST(Arm64InsnTest, Ldrsw) {
  constexpr auto kLdrsw = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldrsw %x0, [%x2]");
  int32_t mem = -123456;
  EXPECT_EQ(kLdrsw(0ULL, &mem), static_cast<int32_t>(-123456));
}

// --- STR (Store Register) ---

TEST(Arm64InsnTest, Str32) {
  constexpr auto kStr32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("str %w0, [%x1]");
  uint32_t mem = 0;
  kStr32(0x1234'5678U, &mem);
  EXPECT_EQ(mem, 0x1234'5678U);
}

TEST(Arm64InsnTest, Str64) {
  constexpr auto kStr64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("str %x0, [%x1]");
  uint64_t mem = 0;
  kStr64(0x1234'5678'9abc'def0ULL, &mem);
  EXPECT_EQ(mem, 0x1234'5678'9abc'def0ULL);
}

// --- STRB (Store Register Byte) ---

TEST(Arm64InsnTest, Strb) {
  constexpr auto kStrb = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("strb %w0, [%x1]");
  uint32_t mem = 0x1122'3344U;
  kStrb(0x99U, &mem);
  EXPECT_EQ(mem & 0xffU, 0x99U);
}

// --- STRH (Store Register Halfword) ---

TEST(Arm64InsnTest, Strh) {
  constexpr auto kStrh = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("strh %w0, [%x1]");
  uint32_t mem = 0x1122'3344U;
  kStrh(0x8899U, &mem);
  EXPECT_EQ(mem & 0xffffU, 0x8899U);
}

}  // namespace
