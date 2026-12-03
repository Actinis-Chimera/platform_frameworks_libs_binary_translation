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

// --- 8-bit LDUMIN ---
constexpr auto Ldumin8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminb %w1, %w0, [%x2]");
constexpr auto Ldumina8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminab %w1, %w0, [%x2]");
constexpr auto Lduminl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminlb %w1, %w0, [%x2]");
constexpr auto Lduminal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminalb %w1, %w0, [%x2]");

// --- 16-bit LDUMIN ---
constexpr auto Ldumin16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminh %w1, %w0, [%x2]");
constexpr auto Ldumina16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminah %w1, %w0, [%x2]");
constexpr auto Lduminl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminlh %w1, %w0, [%x2]");
constexpr auto Lduminal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminalh %w1, %w0, [%x2]");

// --- 32-bit LDUMIN ---
constexpr auto Ldumin32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumin %w1, %w0, [%x2]");
constexpr auto Ldumina32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumina %w1, %w0, [%x2]");
constexpr auto Lduminl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminl %w1, %w0, [%x2]");
constexpr auto Lduminal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminal %w1, %w0, [%x2]");

// --- 64-bit LDUMIN ---
constexpr auto Ldumin64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumin %x1, %x0, [%x2]");
constexpr auto Ldumina64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumina %x1, %x0, [%x2]");
constexpr auto Lduminl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminl %x1, %x0, [%x2]");
constexpr auto Lduminal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("lduminal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDUMIN_MACRO(                                                           \
    TestName, FuncName, Type, InitVal, ArgVal1, ExpectedVal1, ArgVal2, ExpectedVal2) \
  TEST(Arm64InsnTest, TestName) {                                                    \
    Type val = InitVal;                                                              \
    Type old = FuncName(ArgVal1, &val);                                              \
    EXPECT_EQ(old, Type(InitVal));                                                   \
    EXPECT_EQ(val, Type(ExpectedVal1));                                              \
    old = FuncName(ArgVal2, &val);                                                   \
    EXPECT_EQ(old, Type(ExpectedVal1));                                              \
    EXPECT_EQ(val, Type(ExpectedVal2));                                              \
  }

// 8-bit LDUMIN Tests
TEST_LDUMIN_MACRO(Ldumin8, Ldumin8, uint8_t, 100U, 200U, 100U, 50U, 50U)
TEST_LDUMIN_MACRO(Ldumina8, Ldumina8, uint8_t, 100U, 200U, 100U, 50U, 50U)
TEST_LDUMIN_MACRO(Lduminl8, Lduminl8, uint8_t, 100U, 200U, 100U, 50U, 50U)
TEST_LDUMIN_MACRO(Lduminal8, Lduminal8, uint8_t, 100U, 200U, 100U, 50U, 50U)

// 16-bit LDUMIN Tests
TEST_LDUMIN_MACRO(Ldumin16, Ldumin16, uint16_t, 1000U, 50000U, 1000U, 500U, 500U)
TEST_LDUMIN_MACRO(Ldumina16, Ldumina16, uint16_t, 1000U, 50000U, 1000U, 500U, 500U)
TEST_LDUMIN_MACRO(Lduminl16, Lduminl16, uint16_t, 1000U, 50000U, 1000U, 500U, 500U)
TEST_LDUMIN_MACRO(Lduminal16, Lduminal16, uint16_t, 1000U, 50000U, 1000U, 500U, 500U)

// 32-bit LDUMIN Tests
TEST_LDUMIN_MACRO(Ldumin32,
                  Ldumin32,
                  uint32_t,
                  1'000'000U,
                  3'000'000'000U,
                  1'000'000U,
                  500'000U,
                  500'000U)
TEST_LDUMIN_MACRO(Ldumina32,
                  Ldumina32,
                  uint32_t,
                  1'000'000U,
                  3'000'000'000U,
                  1'000'000U,
                  500'000U,
                  500'000U)
TEST_LDUMIN_MACRO(Lduminl32,
                  Lduminl32,
                  uint32_t,
                  1'000'000U,
                  3'000'000'000U,
                  1'000'000U,
                  500'000U,
                  500'000U)
TEST_LDUMIN_MACRO(Lduminal32,
                  Lduminal32,
                  uint32_t,
                  1'000'000U,
                  3'000'000'000U,
                  1'000'000U,
                  500'000U,
                  500'000U)

// 64-bit LDUMIN Tests
TEST_LDUMIN_MACRO(Ldumin64,
                  Ldumin64,
                  uint64_t,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  5'000'000'000ULL)
TEST_LDUMIN_MACRO(Ldumina64,
                  Ldumina64,
                  uint64_t,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  5'000'000'000ULL)
TEST_LDUMIN_MACRO(Lduminl64,
                  Lduminl64,
                  uint64_t,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  5'000'000'000ULL)
TEST_LDUMIN_MACRO(Lduminal64,
                  Lduminal64,
                  uint64_t,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  5'000'000'000ULL)

}  // namespace
