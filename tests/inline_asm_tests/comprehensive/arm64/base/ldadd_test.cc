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

// --- 8-bit LDADD ---
constexpr auto Ldadd8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddb %w1, %w0, [%x2]");
constexpr auto Ldadda8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddab %w1, %w0, [%x2]");
constexpr auto Ldaddl8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddlb %w1, %w0, [%x2]");
constexpr auto Ldaddal8 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddalb %w1, %w0, [%x2]");

// --- 16-bit LDADD ---
constexpr auto Ldadd16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddh %w1, %w0, [%x2]");
constexpr auto Ldadda16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddah %w1, %w0, [%x2]");
constexpr auto Ldaddl16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddlh %w1, %w0, [%x2]");
constexpr auto Ldaddal16 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddalh %w1, %w0, [%x2]");

// --- 32-bit LDADD ---
constexpr auto Ldadd32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldadd %w1, %w0, [%x2]");
constexpr auto Ldadda32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldadda %w1, %w0, [%x2]");
constexpr auto Ldaddl32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddl %w1, %w0, [%x2]");
constexpr auto Ldaddal32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddal %w1, %w0, [%x2]");

// --- 64-bit LDADD ---
constexpr auto Ldadd64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldadd %x1, %x0, [%x2]");
constexpr auto Ldadda64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldadda %x1, %x0, [%x2]");
constexpr auto Ldaddl64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddl %x1, %x0, [%x2]");
constexpr auto Ldaddal64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldaddal %x1, %x0, [%x2]");

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_LDADD_MACRO(TestName, FuncName, Type) \
  TEST(Arm64InsnTest, TestName) {                  \
    Type val = 10;                                 \
    Type old = FuncName(Type(5), &val);            \
    EXPECT_EQ(old, Type(10));                      \
    EXPECT_EQ(val, Type(15));                      \
    old = FuncName(Type(20), &val);                \
    EXPECT_EQ(old, Type(15));                      \
    EXPECT_EQ(val, Type(35));                      \
  }

// 8-bit LDADD Tests
TEST_LDADD_MACRO(Ldadd8, Ldadd8, uint8_t)
TEST_LDADD_MACRO(Ldadda8, Ldadda8, uint8_t)
TEST_LDADD_MACRO(Ldaddl8, Ldaddl8, uint8_t)
TEST_LDADD_MACRO(Ldaddal8, Ldaddal8, uint8_t)

// 16-bit LDADD Tests
TEST_LDADD_MACRO(Ldadd16, Ldadd16, uint16_t)
TEST_LDADD_MACRO(Ldadda16, Ldadda16, uint16_t)
TEST_LDADD_MACRO(Ldaddl16, Ldaddl16, uint16_t)
TEST_LDADD_MACRO(Ldaddal16, Ldaddal16, uint16_t)

// 32-bit LDADD Tests
TEST_LDADD_MACRO(Ldadd32, Ldadd32, uint32_t)
TEST_LDADD_MACRO(Ldadda32, Ldadda32, uint32_t)
TEST_LDADD_MACRO(Ldaddl32, Ldaddl32, uint32_t)
TEST_LDADD_MACRO(Ldaddal32, Ldaddal32, uint32_t)

// 64-bit LDADD Tests
TEST_LDADD_MACRO(Ldadd64, Ldadd64, uint64_t)
TEST_LDADD_MACRO(Ldadda64, Ldadda64, uint64_t)
TEST_LDADD_MACRO(Ldaddl64, Ldaddl64, uint64_t)
TEST_LDADD_MACRO(Ldaddal64, Ldaddal64, uint64_t)

}  // namespace
