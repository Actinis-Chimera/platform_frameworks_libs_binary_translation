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

// --- STSMAX (Atomic Signed Maximum) ---
constexpr auto Stsmax8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxb %w0, [%x1]");
constexpr auto Stsmaxl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxlb %w0, [%x1]");
constexpr auto Stsmax16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxh %w0, [%x1]");
constexpr auto Stsmaxl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxlh %w0, [%x1]");
constexpr auto Stsmax32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmax %w0, [%x1]");
constexpr auto Stsmaxl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxl %w0, [%x1]");
constexpr auto Stsmax64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmax %x0, [%x1]");
constexpr auto Stsmaxl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmaxl %x0, [%x1]");

// --- STSMIN (Atomic Signed Minimum) ---
constexpr auto Stsmin8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminb %w0, [%x1]");
constexpr auto Stsminl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminlb %w0, [%x1]");
constexpr auto Stsmin16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminh %w0, [%x1]");
constexpr auto Stsminl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminlh %w0, [%x1]");
constexpr auto Stsmin32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmin %w0, [%x1]");
constexpr auto Stsminl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminl %w0, [%x1]");
constexpr auto Stsmin64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsmin %x0, [%x1]");
constexpr auto Stsminl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stsminl %x0, [%x1]");

// --- STUMAX (Atomic Unsigned Maximum) ---
constexpr auto Stumax8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxb %w0, [%x1]");
constexpr auto Stumaxl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxlb %w0, [%x1]");
constexpr auto Stumax16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxh %w0, [%x1]");
constexpr auto Stumaxl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxlh %w0, [%x1]");
constexpr auto Stumax32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumax %w0, [%x1]");
constexpr auto Stumaxl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxl %w0, [%x1]");
constexpr auto Stumax64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumax %x0, [%x1]");
constexpr auto Stumaxl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumaxl %x0, [%x1]");

// --- STUMIN (Atomic Unsigned Minimum) ---
constexpr auto Stumin8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminb %w0, [%x1]");
constexpr auto Stuminl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminlb %w0, [%x1]");
constexpr auto Stumin16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminh %w0, [%x1]");
constexpr auto Stuminl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminlh %w0, [%x1]");
constexpr auto Stumin32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumin %w0, [%x1]");
constexpr auto Stuminl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminl %w0, [%x1]");
constexpr auto Stumin64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stumin %x0, [%x1]");
constexpr auto Stuminl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stuminl %x0, [%x1]");

#define TEST_STMINMAX_MACRO(                                                \
    TestName, FuncName, Type, InitialVal, Arg1, Expected1, Arg2, Expected2) \
  TEST(Arm64InsnTest, TestName) {                                           \
    Type val = InitialVal;                                                  \
    FuncName(Type(Arg1), &val);                                             \
    EXPECT_EQ(val, Type(Expected1));                                        \
    FuncName(Type(Arg2), &val);                                             \
    EXPECT_EQ(val, Type(Expected2));                                        \
  }

// --- STSMAX Tests ---
TEST_STMINMAX_MACRO(Stsmax8, Stsmax8, int8_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmaxl8, Stsmaxl8, int8_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmax16, Stsmax16, int16_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmaxl16, Stsmaxl16, int16_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmax32, Stsmax32, int32_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmaxl32, Stsmaxl32, int32_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmax64, Stsmax64, int64_t, -10, 5, 5, -20, 5)
TEST_STMINMAX_MACRO(Stsmaxl64, Stsmaxl64, int64_t, -10, 5, 5, -20, 5)

// --- STSMIN Tests ---
TEST_STMINMAX_MACRO(Stsmin8, Stsmin8, int8_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsminl8, Stsminl8, int8_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsmin16, Stsmin16, int16_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsminl16, Stsminl16, int16_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsmin32, Stsmin32, int32_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsminl32, Stsminl32, int32_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsmin64, Stsmin64, int64_t, 10, 5, 5, 20, 5)
TEST_STMINMAX_MACRO(Stsminl64, Stsminl64, int64_t, 10, 5, 5, 20, 5)

// --- STUMAX Tests ---
TEST_STMINMAX_MACRO(Stumax8, Stumax8, uint8_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumaxl8, Stumaxl8, uint8_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumax16, Stumax16, uint16_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumaxl16, Stumaxl16, uint16_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumax32, Stumax32, uint32_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumaxl32, Stumaxl32, uint32_t, 10U, 20U, 20U, 5U, 20U)
TEST_STMINMAX_MACRO(Stumax64, Stumax64, uint64_t, 10ULL, 20ULL, 20ULL, 5ULL, 20ULL)
TEST_STMINMAX_MACRO(Stumaxl64, Stumaxl64, uint64_t, 10ULL, 20ULL, 20ULL, 5ULL, 20ULL)

// --- STUMIN Tests ---
TEST_STMINMAX_MACRO(Stumin8, Stumin8, uint8_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stuminl8, Stuminl8, uint8_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stumin16, Stumin16, uint16_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stuminl16, Stuminl16, uint16_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stumin32, Stumin32, uint32_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stuminl32, Stuminl32, uint32_t, 20U, 10U, 10U, 30U, 10U)
TEST_STMINMAX_MACRO(Stumin64, Stumin64, uint64_t, 20ULL, 10ULL, 10ULL, 30ULL, 10ULL)
TEST_STMINMAX_MACRO(Stuminl64, Stuminl64, uint64_t, 20ULL, 10ULL, 10ULL, 30ULL, 10ULL)

}  // namespace
