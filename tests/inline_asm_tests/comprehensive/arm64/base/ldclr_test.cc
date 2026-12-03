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

// --- 8-bit LDCLR ---
constexpr auto Ldclr8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrb %w1, %w0, [%x2]");
constexpr auto Ldclra8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrab %w1, %w0, [%x2]");
constexpr auto Ldclrl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrlb %w1, %w0, [%x2]");
constexpr auto Ldclral8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclralb %w1, %w0, [%x2]");

// --- 16-bit LDCLR ---
constexpr auto Ldclr16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrh %w1, %w0, [%x2]");
constexpr auto Ldclra16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrah %w1, %w0, [%x2]");
constexpr auto Ldclrl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrlh %w1, %w0, [%x2]");
constexpr auto Ldclral16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclralh %w1, %w0, [%x2]");

// --- 32-bit LDCLR ---
constexpr auto Ldclr32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclr %w1, %w0, [%x2]");
constexpr auto Ldclra32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclra %w1, %w0, [%x2]");
constexpr auto Ldclrl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrl %w1, %w0, [%x2]");
constexpr auto Ldclral32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclral %w1, %w0, [%x2]");

// --- 64-bit LDCLR ---
constexpr auto Ldclr64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclr %x1, %x0, [%x2]");
constexpr auto Ldclra64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclra %x1, %x0, [%x2]");
constexpr auto Ldclrl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclrl %x1, %x0, [%x2]");
constexpr auto Ldclral64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldclral %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDCLR_MACRO(                                                                \
    TestName, FuncName, Type, InitVal, ClearVal1, ExpectedVal1, ClearVal2, ExpectedVal2) \
  TEST(Arm64InsnTest, TestName) {                                                        \
    Type val = InitVal;                                                                  \
    Type old = FuncName(ClearVal1, &val);                                                \
    EXPECT_EQ(old, Type(InitVal));                                                       \
    EXPECT_EQ(val, Type(ExpectedVal1));                                                  \
    old = FuncName(ClearVal2, &val);                                                     \
    EXPECT_EQ(old, Type(ExpectedVal1));                                                  \
    EXPECT_EQ(val, Type(ExpectedVal2));                                                  \
  }

// 8-bit LDCLR Tests
TEST_LDCLR_MACRO(Ldclr8, Ldclr8, uint8_t, 0xffU, 0x0fU, 0xf0U, 0xf0U, 0x00U)
TEST_LDCLR_MACRO(Ldclra8, Ldclra8, uint8_t, 0xffU, 0x0fU, 0xf0U, 0xf0U, 0x00U)
TEST_LDCLR_MACRO(Ldclrl8, Ldclrl8, uint8_t, 0xffU, 0x0fU, 0xf0U, 0xf0U, 0x00U)
TEST_LDCLR_MACRO(Ldclral8, Ldclral8, uint8_t, 0xffU, 0x0fU, 0xf0U, 0xf0U, 0x00U)

// 16-bit LDCLR Tests
TEST_LDCLR_MACRO(Ldclr16, Ldclr16, uint16_t, 0xffffU, 0x00ffU, 0xff00U, 0xff00U, 0x0000U)
TEST_LDCLR_MACRO(Ldclra16, Ldclra16, uint16_t, 0xffffU, 0x00ffU, 0xff00U, 0xff00U, 0x0000U)
TEST_LDCLR_MACRO(Ldclrl16, Ldclrl16, uint16_t, 0xffffU, 0x00ffU, 0xff00U, 0xff00U, 0x0000U)
TEST_LDCLR_MACRO(Ldclral16, Ldclral16, uint16_t, 0xffffU, 0x00ffU, 0xff00U, 0xff00U, 0x0000U)

// 32-bit LDCLR Tests
TEST_LDCLR_MACRO(Ldclr32,
                 Ldclr32,
                 uint32_t,
                 0xffff'ffffU,
                 0x0000'ffffU,
                 0xffff'0000U,
                 0xffff'0000U,
                 0x0000'0000U)
TEST_LDCLR_MACRO(Ldclra32,
                 Ldclra32,
                 uint32_t,
                 0xffff'ffffU,
                 0x0000'ffffU,
                 0xffff'0000U,
                 0xffff'0000U,
                 0x0000'0000U)
TEST_LDCLR_MACRO(Ldclrl32,
                 Ldclrl32,
                 uint32_t,
                 0xffff'ffffU,
                 0x0000'ffffU,
                 0xffff'0000U,
                 0xffff'0000U,
                 0x0000'0000U)
TEST_LDCLR_MACRO(Ldclral32,
                 Ldclral32,
                 uint32_t,
                 0xffff'ffffU,
                 0x0000'ffffU,
                 0xffff'0000U,
                 0xffff'0000U,
                 0x0000'0000U)

// 64-bit LDCLR Tests
TEST_LDCLR_MACRO(Ldclr64,
                 Ldclr64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0x0000'0000'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'0000'0000ULL)
TEST_LDCLR_MACRO(Ldclra64,
                 Ldclra64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0x0000'0000'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'0000'0000ULL)
TEST_LDCLR_MACRO(Ldclrl64,
                 Ldclrl64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0x0000'0000'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'0000'0000ULL)
TEST_LDCLR_MACRO(Ldclral64,
                 Ldclral64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0x0000'0000'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'0000'0000ULL)

}  // namespace
