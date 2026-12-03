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
#include <tuple>

#include "utility.h"

namespace {

// --- 8-bit CAS ---
constexpr auto Cas8 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casb %w0, %w1, [%x2]");
constexpr auto Casa8 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casab %w0, %w1, [%x2]");
constexpr auto Casl8 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("caslb %w0, %w1, [%x2]");
constexpr auto Casal8 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casalb %w0, %w1, [%x2]");

// --- 16-bit CAS ---
constexpr auto Cas16 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("cash %w0, %w1, [%x2]");
constexpr auto Casa16 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casah %w0, %w1, [%x2]");
constexpr auto Casl16 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("caslh %w0, %w1, [%x2]");
constexpr auto Casal16 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casalh %w0, %w1, [%x2]");

// --- 32-bit CAS ---
constexpr auto Cas32 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("cas %w0, %w1, [%x2]");
constexpr auto Casa32 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casa %w0, %w1, [%x2]");
constexpr auto Casl32 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casl %w0, %w1, [%x2]");
constexpr auto Casal32 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casal %w0, %w1, [%x2]");

// --- 64-bit CAS ---
constexpr auto Cas64 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("cas %x0, %x1, [%x2]");
constexpr auto Casa64 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casa %x0, %x1, [%x2]");
constexpr auto Casl64 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casl %x0, %x1, [%x2]");
constexpr auto Casal64 = ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY("casal %x0, %x1, [%x2]");

// --- 32-bit Pair CAS ---
constexpr auto Casp32 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov w0, %w2\n\t"
    "mov w1, %w3\n\t"
    "mov w2, %w4\n\t"
    "mov w3, %w5\n\t"
    "casp w0, w1, w2, w3, [%x6]\n\t"
    "mov %w0, w0\n\t"
    "mov %w1, w1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspa32 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov w0, %w2\n\t"
    "mov w1, %w3\n\t"
    "mov w2, %w4\n\t"
    "mov w3, %w5\n\t"
    "caspa w0, w1, w2, w3, [%x6]\n\t"
    "mov %w0, w0\n\t"
    "mov %w1, w1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspl32 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov w0, %w2\n\t"
    "mov w1, %w3\n\t"
    "mov w2, %w4\n\t"
    "mov w3, %w5\n\t"
    "caspl w0, w1, w2, w3, [%x6]\n\t"
    "mov %w0, w0\n\t"
    "mov %w1, w1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspal32 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov w0, %w2\n\t"
    "mov w1, %w3\n\t"
    "mov w2, %w4\n\t"
    "mov w3, %w5\n\t"
    "caspal w0, w1, w2, w3, [%x6]\n\t"
    "mov %w0, w0\n\t"
    "mov %w1, w1",
    ("x0", "x1", "x2", "x3", "memory"));

// --- 64-bit Pair CAS ---
constexpr auto Casp64 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov x0, %x2\n\t"
    "mov x1, %x3\n\t"
    "mov x2, %x4\n\t"
    "mov x3, %x5\n\t"
    "casp x0, x1, x2, x3, [%x6]\n\t"
    "mov %x0, x0\n\t"
    "mov %x1, x1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspa64 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov x0, %x2\n\t"
    "mov x1, %x3\n\t"
    "mov x2, %x4\n\t"
    "mov x3, %x5\n\t"
    "caspa x0, x1, x2, x3, [%x6]\n\t"
    "mov %x0, x0\n\t"
    "mov %x1, x1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspl64 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov x0, %x2\n\t"
    "mov x1, %x3\n\t"
    "mov x2, %x4\n\t"
    "mov x3, %x5\n\t"
    "caspl x0, x1, x2, x3, [%x6]\n\t"
    "mov %x0, x0\n\t"
    "mov %x1, x1",
    ("x0", "x1", "x2", "x3", "memory"));

constexpr auto Caspal64 = ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(
    "mov x0, %x2\n\t"
    "mov x1, %x3\n\t"
    "mov x2, %x4\n\t"
    "mov x3, %x5\n\t"
    "caspal x0, x1, x2, x3, [%x6]\n\t"
    "mov %x0, x0\n\t"
    "mov %x1, x1",
    ("x0", "x1", "x2", "x3", "memory"));

// =============================================================================
// Test Cases
// =============================================================================

#define TEST_CAS_MACRO(TestName, FuncName, Type)   \
  TEST(Arm64InsnTest, TestName) {                  \
    Type val = 10;                                 \
    Type res = FuncName(Type(10), Type(20), &val); \
    EXPECT_EQ(res, Type(10));                      \
    EXPECT_EQ(val, Type(20));                      \
    res = FuncName(Type(10), Type(30), &val);      \
    EXPECT_EQ(res, Type(20));                      \
    EXPECT_EQ(val, Type(20));                      \
  }

// 8-bit CAS Tests
TEST_CAS_MACRO(Cas8, Cas8, uint8_t)
TEST_CAS_MACRO(Casa8, Casa8, uint8_t)
TEST_CAS_MACRO(Casl8, Casl8, uint8_t)
TEST_CAS_MACRO(Casal8, Casal8, uint8_t)

// 16-bit CAS Tests
TEST_CAS_MACRO(Cas16, Cas16, uint16_t)
TEST_CAS_MACRO(Casa16, Casa16, uint16_t)
TEST_CAS_MACRO(Casl16, Casl16, uint16_t)
TEST_CAS_MACRO(Casal16, Casal16, uint16_t)

// 32-bit CAS Tests
TEST_CAS_MACRO(Cas32, Cas32, uint32_t)
TEST_CAS_MACRO(Casa32, Casa32, uint32_t)
TEST_CAS_MACRO(Casl32, Casl32, uint32_t)
TEST_CAS_MACRO(Casal32, Casal32, uint32_t)

// 64-bit CAS Tests
TEST_CAS_MACRO(Cas64, Cas64, uint64_t)
TEST_CAS_MACRO(Casa64, Casa64, uint64_t)
TEST_CAS_MACRO(Casl64, Casl64, uint64_t)
TEST_CAS_MACRO(Casal64, Casal64, uint64_t)

// --- Pair CAS Tests ---

#define TEST_CASP_32_MACRO(TestName, FuncName)                 \
  TEST(Arm64InsnTest, TestName) {                              \
    uint64_t val = 0x0000'0002'0000'0001ULL;                   \
    auto [res_lo, res_hi] = FuncName(1U, 2U, 3U, 4U, &val);    \
    EXPECT_EQ(res_lo, 1U);                                     \
    EXPECT_EQ(res_hi, 2U);                                     \
    EXPECT_EQ(val, 0x0000'0004'0000'0003ULL);                  \
    std::tie(res_lo, res_hi) = FuncName(1U, 2U, 5U, 6U, &val); \
    EXPECT_EQ(res_lo, 3U);                                     \
    EXPECT_EQ(res_hi, 4U);                                     \
    EXPECT_EQ(val, 0x0000'0004'0000'0003ULL);                  \
  }

TEST_CASP_32_MACRO(Casp32, Casp32)
TEST_CASP_32_MACRO(Caspa32, Caspa32)
TEST_CASP_32_MACRO(Caspl32, Caspl32)
TEST_CASP_32_MACRO(Caspal32, Caspal32)

#define TEST_CASP_64_MACRO(TestName, FuncName)                             \
  TEST(Arm64InsnTest, TestName) {                                          \
    alignas(16) __uint128_t val = (static_cast<__uint128_t>(2) << 64) | 1; \
    auto [res_lo, res_hi] = FuncName(1ULL, 2ULL, 3ULL, 4ULL, &val);        \
    EXPECT_EQ(res_lo, 1ULL);                                               \
    EXPECT_EQ(res_hi, 2ULL);                                               \
    EXPECT_EQ(val, (static_cast<__uint128_t>(4) << 64) | 3);               \
    std::tie(res_lo, res_hi) = FuncName(1ULL, 2ULL, 5ULL, 6ULL, &val);     \
    EXPECT_EQ(res_lo, 3ULL);                                               \
    EXPECT_EQ(res_hi, 4ULL);                                               \
    EXPECT_EQ(val, (static_cast<__uint128_t>(4) << 64) | 3);               \
  }

TEST_CASP_64_MACRO(Casp64, Casp64)
TEST_CASP_64_MACRO(Caspa64, Caspa64)
TEST_CASP_64_MACRO(Caspl64, Caspl64)
TEST_CASP_64_MACRO(Caspal64, Caspal64)

}  // namespace
