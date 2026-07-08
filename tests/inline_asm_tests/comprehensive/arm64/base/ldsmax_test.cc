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

// --- 8-bit LDSMAX ---
constexpr auto Ldsmax8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxb %w1, %w0, [%x2]");
constexpr auto Ldsmaxa8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxab %w1, %w0, [%x2]");
constexpr auto Ldsmaxl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxlb %w1, %w0, [%x2]");
constexpr auto Ldsmaxal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxalb %w1, %w0, [%x2]");

// --- 16-bit LDSMAX ---
constexpr auto Ldsmax16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxh %w1, %w0, [%x2]");
constexpr auto Ldsmaxa16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxah %w1, %w0, [%x2]");
constexpr auto Ldsmaxl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxlh %w1, %w0, [%x2]");
constexpr auto Ldsmaxal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxalh %w1, %w0, [%x2]");

// --- 32-bit LDSMAX ---
constexpr auto Ldsmax32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmax %w1, %w0, [%x2]");
constexpr auto Ldsmaxa32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxa %w1, %w0, [%x2]");
constexpr auto Ldsmaxl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxl %w1, %w0, [%x2]");
constexpr auto Ldsmaxal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxal %w1, %w0, [%x2]");

// --- 64-bit LDSMAX ---
constexpr auto Ldsmax64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmax %x1, %x0, [%x2]");
constexpr auto Ldsmaxa64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxa %x1, %x0, [%x2]");
constexpr auto Ldsmaxl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxl %x1, %x0, [%x2]");
constexpr auto Ldsmaxal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsmaxal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDSMAX_MACRO(                                                           \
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

// 8-bit LDSMAX Tests
TEST_LDSMAX_MACRO(Ldsmax8, Ldsmax8, int8_t, -10, -20, -10, 5, 5)
TEST_LDSMAX_MACRO(Ldsmaxa8, Ldsmaxa8, int8_t, -10, -20, -10, 5, 5)
TEST_LDSMAX_MACRO(Ldsmaxl8, Ldsmaxl8, int8_t, -10, -20, -10, 5, 5)
TEST_LDSMAX_MACRO(Ldsmaxal8, Ldsmaxal8, int8_t, -10, -20, -10, 5, 5)

// 16-bit LDSMAX Tests
TEST_LDSMAX_MACRO(Ldsmax16, Ldsmax16, int16_t, -100, -500, -100, 200, 200)
TEST_LDSMAX_MACRO(Ldsmaxa16, Ldsmaxa16, int16_t, -100, -500, -100, 200, 200)
TEST_LDSMAX_MACRO(Ldsmaxl16, Ldsmaxl16, int16_t, -100, -500, -100, 200, 200)
TEST_LDSMAX_MACRO(Ldsmaxal16, Ldsmaxal16, int16_t, -100, -500, -100, 200, 200)

// 32-bit LDSMAX Tests
TEST_LDSMAX_MACRO(Ldsmax32, Ldsmax32, int32_t, -1000, -5000, -1000, 2000, 2000)
TEST_LDSMAX_MACRO(Ldsmaxa32, Ldsmaxa32, int32_t, -1000, -5000, -1000, 2000, 2000)
TEST_LDSMAX_MACRO(Ldsmaxl32, Ldsmaxl32, int32_t, -1000, -5000, -1000, 2000, 2000)
TEST_LDSMAX_MACRO(Ldsmaxal32, Ldsmaxal32, int32_t, -1000, -5000, -1000, 2000, 2000)

// 64-bit LDSMAX Tests
TEST_LDSMAX_MACRO(Ldsmax64,
                  Ldsmax64,
                  int64_t,
                  -10'000'000'000LL,
                  -50'000'000'000LL,
                  -10'000'000'000LL,
                  20'000'000'000LL,
                  20'000'000'000LL)
TEST_LDSMAX_MACRO(Ldsmaxa64,
                  Ldsmaxa64,
                  int64_t,
                  -10'000'000'000LL,
                  -50'000'000'000LL,
                  -10'000'000'000LL,
                  20'000'000'000LL,
                  20'000'000'000LL)
TEST_LDSMAX_MACRO(Ldsmaxl64,
                  Ldsmaxl64,
                  int64_t,
                  -10'000'000'000LL,
                  -50'000'000'000LL,
                  -10'000'000'000LL,
                  20'000'000'000LL,
                  20'000'000'000LL)
TEST_LDSMAX_MACRO(Ldsmaxal64,
                  Ldsmaxal64,
                  int64_t,
                  -10'000'000'000LL,
                  -50'000'000'000LL,
                  -10'000'000'000LL,
                  20'000'000'000LL,
                  20'000'000'000LL)

}  // namespace
