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

// --- STCLR (Atomic Bit Clear) ---
constexpr auto Stclr8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrb %w0, [%x1]");
constexpr auto Stclrl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrlb %w0, [%x1]");
constexpr auto Stclr16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrh %w0, [%x1]");
constexpr auto Stclrl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrlh %w0, [%x1]");
constexpr auto Stclr32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclr %w0, [%x1]");
constexpr auto Stclrl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrl %w0, [%x1]");
constexpr auto Stclr64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclr %x0, [%x1]");
constexpr auto Stclrl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stclrl %x0, [%x1]");

// --- STEOR (Atomic Bitwise XOR) ---
constexpr auto Steor8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorb %w0, [%x1]");
constexpr auto Steorl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorlb %w0, [%x1]");
constexpr auto Steor16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorh %w0, [%x1]");
constexpr auto Steorl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorlh %w0, [%x1]");
constexpr auto Steor32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steor %w0, [%x1]");
constexpr auto Steorl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorl %w0, [%x1]");
constexpr auto Steor64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steor %x0, [%x1]");
constexpr auto Steorl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("steorl %x0, [%x1]");

// --- STSET (Atomic Bitwise OR) ---
constexpr auto Stset8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsetb %w0, [%x1]");
constexpr auto Stsetl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsetlb %w0, [%x1]");
constexpr auto Stset16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stseth %w0, [%x1]");
constexpr auto Stsetl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsetlh %w0, [%x1]");
constexpr auto Stset32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stset %w0, [%x1]");
constexpr auto Stsetl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsetl %w0, [%x1]");
constexpr auto Stset64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stset %x0, [%x1]");
constexpr auto Stsetl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsetl %x0, [%x1]");

#define TEST_STBIT_MACRO(TestName, FuncName, Type, InitialVal, Mask, ExpectedVal) \
  TEST(Arm64InsnTest, TestName) {                                                 \
    Type val = InitialVal;                                                        \
    FuncName(Mask, &val);                                                         \
    EXPECT_EQ(val, Type(ExpectedVal));                                            \
  }

// --- STCLR Tests ---
TEST_STBIT_MACRO(Stclr8, Stclr8, uint8_t, 0xffU, 0x0fU, 0xf0U)
TEST_STBIT_MACRO(Stclrl8, Stclrl8, uint8_t, 0xffU, 0x0fU, 0xf0U)
TEST_STBIT_MACRO(Stclr16, Stclr16, uint16_t, 0xffffU, 0x00ffU, 0xff00U)
TEST_STBIT_MACRO(Stclrl16, Stclrl16, uint16_t, 0xffffU, 0x00ffU, 0xff00U)
TEST_STBIT_MACRO(Stclr32, Stclr32, uint32_t, 0xffff'ffffU, 0x0000'ffffU, 0xffff'0000U)
TEST_STBIT_MACRO(Stclrl32, Stclrl32, uint32_t, 0xffff'ffffU, 0x0000'ffffU, 0xffff'0000U)
TEST_STBIT_MACRO(Stclr64,
                 Stclr64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'ffff'ffffULL)
TEST_STBIT_MACRO(Stclrl64,
                 Stclrl64,
                 uint64_t,
                 0xffff'ffff'ffff'ffffULL,
                 0xffff'ffff'0000'0000ULL,
                 0x0000'0000'ffff'ffffULL)

// --- STEOR Tests ---
TEST_STBIT_MACRO(Steor8, Steor8, uint8_t, 0xaaU, 0xffU, 0x55U)
TEST_STBIT_MACRO(Steorl8, Steorl8, uint8_t, 0xaaU, 0xffU, 0x55U)
TEST_STBIT_MACRO(Steor16, Steor16, uint16_t, 0xaaaaU, 0xffffU, 0x5555U)
TEST_STBIT_MACRO(Steorl16, Steorl16, uint16_t, 0xaaaaU, 0xffffU, 0x5555U)
TEST_STBIT_MACRO(Steor32, Steor32, uint32_t, 0xaaaa'aaaaU, 0xffff'ffffU, 0x5555'5555U)
TEST_STBIT_MACRO(Steorl32, Steorl32, uint32_t, 0xaaaa'aaaaU, 0xffff'ffffU, 0x5555'5555U)
TEST_STBIT_MACRO(Steor64,
                 Steor64,
                 uint64_t,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL)
TEST_STBIT_MACRO(Steorl64,
                 Steorl64,
                 uint64_t,
                 0xaaaa'aaaa'aaaa'aaaaULL,
                 0xffff'ffff'ffff'ffffULL,
                 0x5555'5555'5555'5555ULL)

// --- STSET Tests ---
TEST_STBIT_MACRO(Stset8, Stset8, uint8_t, 0xf0U, 0x0fU, 0xffU)
TEST_STBIT_MACRO(Stsetl8, Stsetl8, uint8_t, 0xf0U, 0x0fU, 0xffU)
TEST_STBIT_MACRO(Stset16, Stset16, uint16_t, 0xf0f0U, 0x0f0fU, 0xffffU)
TEST_STBIT_MACRO(Stsetl16, Stsetl16, uint16_t, 0xf0f0U, 0x0f0fU, 0xffffU)
TEST_STBIT_MACRO(Stset32, Stset32, uint32_t, 0xf0f0'f0f0U, 0x0f0f'0f0fU, 0xffff'ffffU)
TEST_STBIT_MACRO(Stsetl32, Stsetl32, uint32_t, 0xf0f0'f0f0U, 0x0f0f'0f0fU, 0xffff'ffffU)
TEST_STBIT_MACRO(Stset64,
                 Stset64,
                 uint64_t,
                 0xf0f0'f0f0'f0f0'f0f0ULL,
                 0x0f0f'0f0f'0f0f'0f0fULL,
                 0xffff'ffff'ffff'ffffULL)
TEST_STBIT_MACRO(Stsetl64,
                 Stsetl64,
                 uint64_t,
                 0xf0f0'f0f0'f0f0'f0f0ULL,
                 0x0f0f'0f0f'0f0f'0f0fULL,
                 0xffff'ffff'ffff'ffffULL)

}  // namespace
