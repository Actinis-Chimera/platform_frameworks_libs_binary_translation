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

// --- 8-bit STADD ---
constexpr auto Stadd8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddb %w0, [%x1]");
constexpr auto Staddl8 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddlb %w0, [%x1]");

// --- 16-bit STADD ---
constexpr auto Stadd16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddh %w0, [%x1]");
constexpr auto Staddl16 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddlh %w0, [%x1]");

// --- 32-bit STADD ---
constexpr auto Stadd32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stadd %w0, [%x1]");
constexpr auto Staddl32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddl %w0, [%x1]");

// --- 64-bit STADD ---
constexpr auto Stadd64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stadd %x0, [%x1]");
constexpr auto Staddl64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("staddl %x0, [%x1]");

#define TEST_STADD_MACRO(TestName, FuncName, Type) \
  TEST(Arm64InsnTest, TestName) {                  \
    Type val = 10;                                 \
    FuncName(Type(5), &val);                       \
    EXPECT_EQ(val, Type(15));                      \
    FuncName(Type(20), &val);                      \
    EXPECT_EQ(val, Type(35));                      \
  }

// 8-bit STADD Tests.
TEST_STADD_MACRO(Stadd8, Stadd8, uint8_t)
TEST_STADD_MACRO(Staddl8, Staddl8, uint8_t)

// 16-bit STADD Tests.
TEST_STADD_MACRO(Stadd16, Stadd16, uint16_t)
TEST_STADD_MACRO(Staddl16, Staddl16, uint16_t)

// 32-bit STADD Tests.
TEST_STADD_MACRO(Stadd32, Stadd32, uint32_t)
TEST_STADD_MACRO(Staddl32, Staddl32, uint32_t)

// 64-bit STADD Tests.
TEST_STADD_MACRO(Stadd64, Stadd64, uint64_t)
TEST_STADD_MACRO(Staddl64, Staddl64, uint64_t)

}  // namespace
