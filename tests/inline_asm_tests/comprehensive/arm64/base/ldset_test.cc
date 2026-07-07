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

// --- 8-bit LDSET ---
constexpr auto Ldset8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetb %w1, %w0, [%x2]");
constexpr auto Ldseta8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetab %w1, %w0, [%x2]");
constexpr auto Ldsetl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetlb %w1, %w0, [%x2]");
constexpr auto Ldsetal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetalb %w1, %w0, [%x2]");

// --- 16-bit LDSET ---
constexpr auto Ldset16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldseth %w1, %w0, [%x2]");
constexpr auto Ldseta16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetah %w1, %w0, [%x2]");
constexpr auto Ldsetl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetlh %w1, %w0, [%x2]");
constexpr auto Ldsetal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetalh %w1, %w0, [%x2]");

// --- 32-bit LDSET ---
constexpr auto Ldset32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldset %w1, %w0, [%x2]");
constexpr auto Ldseta32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldseta %w1, %w0, [%x2]");
constexpr auto Ldsetl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetl %w1, %w0, [%x2]");
constexpr auto Ldsetal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetal %w1, %w0, [%x2]");

// --- 64-bit LDSET ---
constexpr auto Ldset64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldset %x1, %x0, [%x2]");
constexpr auto Ldseta64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldseta %x1, %x0, [%x2]");
constexpr auto Ldsetl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetl %x1, %x0, [%x2]");
constexpr auto Ldsetal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldsetal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDSET_MACRO(                                                            \
    TestName, FuncName, Type, InitVal, SetVal1, ExpectedVal1, SetVal2, ExpectedVal2) \
  TEST(Arm64InsnTest, TestName) {                                                    \
    Type val = InitVal;                                                              \
    Type old = FuncName(SetVal1, &val);                                              \
    EXPECT_EQ(old, Type(InitVal));                                                   \
    EXPECT_EQ(val, Type(ExpectedVal1));                                              \
    old = FuncName(SetVal2, &val);                                                   \
    EXPECT_EQ(old, Type(ExpectedVal1));                                              \
    EXPECT_EQ(val, Type(ExpectedVal2));                                              \
  }

// 8-bit LDSET Tests
TEST_LDSET_MACRO(Ldset8, Ldset8, uint8_t, 0x50U, 0x05U, 0x55U, 0xaaU, 0xffU)
TEST_LDSET_MACRO(Ldseta8, Ldseta8, uint8_t, 0x50U, 0x05U, 0x55U, 0xaaU, 0xffU)
TEST_LDSET_MACRO(Ldsetl8, Ldsetl8, uint8_t, 0x50U, 0x05U, 0x55U, 0xaaU, 0xffU)
TEST_LDSET_MACRO(Ldsetal8, Ldsetal8, uint8_t, 0x50U, 0x05U, 0x55U, 0xaaU, 0xffU)

// 16-bit LDSET Tests
TEST_LDSET_MACRO(Ldset16, Ldset16, uint16_t, 0x5050U, 0x0505U, 0x5555U, 0xaaaaU, 0xffffU)
TEST_LDSET_MACRO(Ldseta16, Ldseta16, uint16_t, 0x5050U, 0x0505U, 0x5555U, 0xaaaaU, 0xffffU)
TEST_LDSET_MACRO(Ldsetl16, Ldsetl16, uint16_t, 0x5050U, 0x0505U, 0x5555U, 0xaaaaU, 0xffffU)
TEST_LDSET_MACRO(Ldsetal16, Ldsetal16, uint16_t, 0x5050U, 0x0505U, 0x5555U, 0xaaaaU, 0xffffU)

// 32-bit LDSET Tests
TEST_LDSET_MACRO(Ldset32,
                 Ldset32,
                 uint32_t,
                 0x5050'5050U,
                 0x0505'0505U,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU)
TEST_LDSET_MACRO(Ldseta32,
                 Ldseta32,
                 uint32_t,
                 0x5050'5050U,
                 0x0505'0505U,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU)
TEST_LDSET_MACRO(Ldsetl32,
                 Ldsetl32,
                 uint32_t,
                 0x5050'5050U,
                 0x0505'0505U,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU)
TEST_LDSET_MACRO(Ldsetal32,
                 Ldsetal32,
                 uint32_t,
                 0x5050'5050U,
                 0x0505'0505U,
                 0x5555'5555U,
                 0xaaaa'aaaaU,
                 0xffff'ffffU)

// 64-bit LDSET Tests
TEST_LDSET_MACRO(Ldset64,
                 Ldset64,
                 uint64_t,
                 0x5050'5050'5050'5050ULL,
                 0x0505'0505'0505'0505ULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL)
TEST_LDSET_MACRO(Ldseta64,
                 Ldseta64,
                 uint64_t,
                 0x5050'5050'5050'5050ULL,
                 0x0505'0505'0505'0505ULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL)
TEST_LDSET_MACRO(Ldsetl64,
                 Ldsetl64,
                 uint64_t,
                 0x5050'5050'5050'5050ULL,
                 0x0505'0505'0505'0505ULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL)
TEST_LDSET_MACRO(Ldsetal64,
                 Ldsetal64,
                 uint64_t,
                 0x5050'5050'5050'5050ULL,
                 0x0505'0505'0505'0505ULL,
                 0x5555'5555'5555'5555ULL,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL)

}  // namespace
