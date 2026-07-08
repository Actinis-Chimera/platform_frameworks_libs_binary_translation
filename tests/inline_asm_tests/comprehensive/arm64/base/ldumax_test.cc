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

// --- 8-bit LDUMAX ---
constexpr auto Ldumax8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxb %w1, %w0, [%x2]");
constexpr auto Ldumaxa8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxab %w1, %w0, [%x2]");
constexpr auto Ldumaxl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxlb %w1, %w0, [%x2]");
constexpr auto Ldumaxal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxalb %w1, %w0, [%x2]");

// --- 16-bit LDUMAX ---
constexpr auto Ldumax16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxh %w1, %w0, [%x2]");
constexpr auto Ldumaxa16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxah %w1, %w0, [%x2]");
constexpr auto Ldumaxl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxlh %w1, %w0, [%x2]");
constexpr auto Ldumaxal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxalh %w1, %w0, [%x2]");

// --- 32-bit LDUMAX ---
constexpr auto Ldumax32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumax %w1, %w0, [%x2]");
constexpr auto Ldumaxa32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxa %w1, %w0, [%x2]");
constexpr auto Ldumaxl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxl %w1, %w0, [%x2]");
constexpr auto Ldumaxal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxal %w1, %w0, [%x2]");

// --- 64-bit LDUMAX ---
constexpr auto Ldumax64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumax %x1, %x0, [%x2]");
constexpr auto Ldumaxa64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxa %x1, %x0, [%x2]");
constexpr auto Ldumaxl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxl %x1, %x0, [%x2]");
constexpr auto Ldumaxal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldumaxal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDUMAX_MACRO(                                                           \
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

// 8-bit LDUMAX Tests
TEST_LDUMAX_MACRO(Ldumax8, Ldumax8, uint8_t, 100U, 50U, 100U, 200U, 200U)
TEST_LDUMAX_MACRO(Ldumaxa8, Ldumaxa8, uint8_t, 100U, 50U, 100U, 200U, 200U)
TEST_LDUMAX_MACRO(Ldumaxl8, Ldumaxl8, uint8_t, 100U, 50U, 100U, 200U, 200U)
TEST_LDUMAX_MACRO(Ldumaxal8, Ldumaxal8, uint8_t, 100U, 50U, 100U, 200U, 200U)

// 16-bit LDUMAX Tests
TEST_LDUMAX_MACRO(Ldumax16, Ldumax16, uint16_t, 1000U, 500U, 1000U, 50000U, 50000U)
TEST_LDUMAX_MACRO(Ldumaxa16, Ldumaxa16, uint16_t, 1000U, 500U, 1000U, 50000U, 50000U)
TEST_LDUMAX_MACRO(Ldumaxl16, Ldumaxl16, uint16_t, 1000U, 500U, 1000U, 50000U, 50000U)
TEST_LDUMAX_MACRO(Ldumaxal16, Ldumaxal16, uint16_t, 1000U, 500U, 1000U, 50000U, 50000U)

// 32-bit LDUMAX Tests
TEST_LDUMAX_MACRO(Ldumax32,
                  Ldumax32,
                  uint32_t,
                  1'000'000U,
                  500'000U,
                  1'000'000U,
                  3'000'000'000U,
                  3'000'000'000U)
TEST_LDUMAX_MACRO(Ldumaxa32,
                  Ldumaxa32,
                  uint32_t,
                  1'000'000U,
                  500'000U,
                  1'000'000U,
                  3'000'000'000U,
                  3'000'000'000U)
TEST_LDUMAX_MACRO(Ldumaxl32,
                  Ldumaxl32,
                  uint32_t,
                  1'000'000U,
                  500'000U,
                  1'000'000U,
                  3'000'000'000U,
                  3'000'000'000U)
TEST_LDUMAX_MACRO(Ldumaxal32,
                  Ldumaxal32,
                  uint32_t,
                  1'000'000U,
                  500'000U,
                  1'000'000U,
                  3'000'000'000U,
                  3'000'000'000U)

// 64-bit LDUMAX Tests
TEST_LDUMAX_MACRO(Ldumax64,
                  Ldumax64,
                  uint64_t,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  50'000'000'000ULL)
TEST_LDUMAX_MACRO(Ldumaxa64,
                  Ldumaxa64,
                  uint64_t,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  50'000'000'000ULL)
TEST_LDUMAX_MACRO(Ldumaxl64,
                  Ldumaxl64,
                  uint64_t,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  50'000'000'000ULL)
TEST_LDUMAX_MACRO(Ldumaxal64,
                  Ldumaxal64,
                  uint64_t,
                  10'000'000'000ULL,
                  5'000'000'000ULL,
                  10'000'000'000ULL,
                  50'000'000'000ULL,
                  50'000'000'000ULL)

}  // namespace
