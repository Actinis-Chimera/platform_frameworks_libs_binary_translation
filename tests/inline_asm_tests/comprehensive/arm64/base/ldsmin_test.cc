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

// --- 8-bit LDSMIN ---
constexpr auto Ldsmin8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminb %w1, %w0, [%x2]");
constexpr auto Ldsmina8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminab %w1, %w0, [%x2]");
constexpr auto Ldsminl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminlb %w1, %w0, [%x2]");
constexpr auto Ldsminal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminalb %w1, %w0, [%x2]");

// --- 16-bit LDSMIN ---
constexpr auto Ldsmin16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminh %w1, %w0, [%x2]");
constexpr auto Ldsmina16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminah %w1, %w0, [%x2]");
constexpr auto Ldsminl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminlh %w1, %w0, [%x2]");
constexpr auto Ldsminal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminalh %w1, %w0, [%x2]");

// --- 32-bit LDSMIN ---
constexpr auto Ldsmin32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmin %w1, %w0, [%x2]");
constexpr auto Ldsmina32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmina %w1, %w0, [%x2]");
constexpr auto Ldsminl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminl %w1, %w0, [%x2]");
constexpr auto Ldsminal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminal %w1, %w0, [%x2]");

// --- 64-bit LDSMIN ---
constexpr auto Ldsmin64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmin %x1, %x0, [%x2]");
constexpr auto Ldsmina64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmina %x1, %x0, [%x2]");
constexpr auto Ldsminl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminl %x1, %x0, [%x2]");
constexpr auto Ldsminal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsminal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDSMIN_MACRO(                                                           \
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

// 8-bit LDSMIN Tests
TEST_LDSMIN_MACRO(Ldsmin8, Ldsmin8, int8_t, 10, 20, 10, -5, -5)
TEST_LDSMIN_MACRO(Ldsmina8, Ldsmina8, int8_t, 10, 20, 10, -5, -5)
TEST_LDSMIN_MACRO(Ldsminl8, Ldsminl8, int8_t, 10, 20, 10, -5, -5)
TEST_LDSMIN_MACRO(Ldsminal8, Ldsminal8, int8_t, 10, 20, 10, -5, -5)

// 16-bit LDSMIN Tests
TEST_LDSMIN_MACRO(Ldsmin16, Ldsmin16, int16_t, 100, 500, 100, -200, -200)
TEST_LDSMIN_MACRO(Ldsmina16, Ldsmina16, int16_t, 100, 500, 100, -200, -200)
TEST_LDSMIN_MACRO(Ldsminl16, Ldsminl16, int16_t, 100, 500, 100, -200, -200)
TEST_LDSMIN_MACRO(Ldsminal16, Ldsminal16, int16_t, 100, 500, 100, -200, -200)

// 32-bit LDSMIN Tests
TEST_LDSMIN_MACRO(Ldsmin32, Ldsmin32, int32_t, 1000, 5000, 1000, -2000, -2000)
TEST_LDSMIN_MACRO(Ldsmina32, Ldsmina32, int32_t, 1000, 5000, 1000, -2000, -2000)
TEST_LDSMIN_MACRO(Ldsminl32, Ldsminl32, int32_t, 1000, 5000, 1000, -2000, -2000)
TEST_LDSMIN_MACRO(Ldsminal32, Ldsminal32, int32_t, 1000, 5000, 1000, -2000, -2000)

// 64-bit LDSMIN Tests
TEST_LDSMIN_MACRO(Ldsmin64,
                  Ldsmin64,
                  int64_t,
                  10'000'000'000LL,
                  50'000'000'000LL,
                  10'000'000'000LL,
                  -20'000'000'000LL,
                  -20'000'000'000LL)
TEST_LDSMIN_MACRO(Ldsmina64,
                  Ldsmina64,
                  int64_t,
                  10'000'000'000LL,
                  50'000'000'000LL,
                  10'000'000'000LL,
                  -20'000'000'000LL,
                  -20'000'000'000LL)
TEST_LDSMIN_MACRO(Ldsminl64,
                  Ldsminl64,
                  int64_t,
                  10'000'000'000LL,
                  50'000'000'000LL,
                  10'000'000'000LL,
                  -20'000'000'000LL,
                  -20'000'000'000LL)
TEST_LDSMIN_MACRO(Ldsminal64,
                  Ldsminal64,
                  int64_t,
                  10'000'000'000LL,
                  50'000'000'000LL,
                  10'000'000'000LL,
                  -20'000'000'000LL,
                  -20'000'000'000LL)

}  // namespace
