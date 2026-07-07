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

// --- 8-bit LDEOR ---
constexpr auto Ldeor8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorb %w1, %w0, [%x2]");
constexpr auto Ldeora8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorab %w1, %w0, [%x2]");
constexpr auto Ldeorl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorlb %w1, %w0, [%x2]");
constexpr auto Ldeoral8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeoralb %w1, %w0, [%x2]");

// --- 16-bit LDEOR ---
constexpr auto Ldeor16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorh %w1, %w0, [%x2]");
constexpr auto Ldeora16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorah %w1, %w0, [%x2]");
constexpr auto Ldeorl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorlh %w1, %w0, [%x2]");
constexpr auto Ldeoral16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeoralh %w1, %w0, [%x2]");

// --- 32-bit LDEOR ---
constexpr auto Ldeor32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeor %w1, %w0, [%x2]");
constexpr auto Ldeora32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeora %w1, %w0, [%x2]");
constexpr auto Ldeorl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorl %w1, %w0, [%x2]");
constexpr auto Ldeoral32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeoral %w1, %w0, [%x2]");

// --- 64-bit LDEOR ---
constexpr auto Ldeor64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeor %x1, %x0, [%x2]");
constexpr auto Ldeora64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeora %x1, %x0, [%x2]");
constexpr auto Ldeorl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeorl %x1, %x0, [%x2]");
constexpr auto Ldeoral64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldeoral %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDEOR_MACRO(                                                            \
    TestName, FuncName, Type, InitVal, XorVal1, ExpectedVal1, XorVal2, ExpectedVal2) \
  TEST(Arm64InsnTest, TestName) {                                                    \
    Type val = InitVal;                                                              \
    Type old = FuncName(XorVal1, &val);                                              \
    EXPECT_EQ(old, Type(InitVal));                                                   \
    EXPECT_EQ(val, Type(ExpectedVal1));                                              \
    old = FuncName(XorVal2, &val);                                                   \
    EXPECT_EQ(old, Type(ExpectedVal1));                                              \
    EXPECT_EQ(val, Type(ExpectedVal2));                                              \
  }

// 8-bit LDEOR Tests
TEST_LDEOR_MACRO(Ldeor8, Ldeor8, uint8_t, 0x55U, 0xaaU, 0xffU, 0x55U, 0xaaU)
TEST_LDEOR_MACRO(Ldeora8, Ldeora8, uint8_t, 0x55U, 0xaaU, 0xffU, 0x55U, 0xaaU)
TEST_LDEOR_MACRO(Ldeorl8, Ldeorl8, uint8_t, 0x55U, 0xaaU, 0xffU, 0x55U, 0xaaU)
TEST_LDEOR_MACRO(Ldeoral8, Ldeoral8, uint8_t, 0x55U, 0xaaU, 0xffU, 0x55U, 0xaaU)

// 16-bit LDEOR Tests
TEST_LDEOR_MACRO(Ldeor16, Ldeor16, uint16_t, 0x5555U, 0xaaaaU, 0xffffU, 0x5555U, 0xaaaaU)
TEST_LDEOR_MACRO(Ldeora16, Ldeora16, uint16_t, 0x5555U, 0xaaaaU, 0xffffU, 0x5555U, 0xaaaaU)
TEST_LDEOR_MACRO(Ldeorl16, Ldeorl16, uint16_t, 0x5555U, 0xaaaaU, 0xffffU, 0x5555U, 0xaaaaU)
TEST_LDEOR_MACRO(Ldeoral16, Ldeoral16, uint16_t, 0x5555U, 0xaaaaU, 0xffffU, 0x5555U, 0xaaaaU)

// 32-bit LDEOR Tests
TEST_LDEOR_MACRO(Ldeor32,
                 Ldeor32,
                 uint32_t,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU,
                 0x5555'5555U,
                 0xaaaa'aaaaU)
TEST_LDEOR_MACRO(Ldeora32,
                 Ldeora32,
                 uint32_t,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU,
                 0x5555'5555U,
                 0xaaaa'aaaaU)
TEST_LDEOR_MACRO(Ldeorl32,
                 Ldeorl32,
                 uint32_t,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU,
                 0x5555'5555U,
                 0xaaaa'aaaaU)
TEST_LDEOR_MACRO(Ldeoral32,
                 Ldeoral32,
                 uint32_t,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU,
                 0x5555'5555U,
                 0xaaaa'aaaaU)

// 64-bit LDEOR Tests
TEST_LDEOR_MACRO(Ldeor64,
                 Ldeor64,
                 uint64_t,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL)
TEST_LDEOR_MACRO(Ldeora64,
                 Ldeora64,
                 uint64_t,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL)
TEST_LDEOR_MACRO(Ldeorl64,
                 Ldeorl64,
                 uint64_t,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL)
TEST_LDEOR_MACRO(Ldeoral64,
                 Ldeoral64,
                 uint64_t,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL)

}  // namespace
