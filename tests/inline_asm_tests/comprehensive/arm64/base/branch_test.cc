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

// --- B (Unconditional Branch) Tests. ---

TEST(Arm64InsnTest, B_Unconditional) {
  constexpr auto B = ASM_INSN_WRAP_FUNC_R_RES(
      "mov %x0, #1\n\t"
      "b 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B(), 1U);
}

TEST(Arm64InsnTest, B_Backward) {
  constexpr auto B = ASM_INSN_WRAP_FUNC_R_RES(
      "mov %x0, #1\n\t"
      "b 2f\n\t"
      "1:\n\t"
      "mov %x0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "b 1b\n\t"
      "3:\n\t");
  EXPECT_EQ(B(), 3U);
}

// --- B.cond (Conditional Branch) Tests. ---

TEST(Arm64InsnTest, B_cond_EQ_branched) {
  constexpr auto B_eq = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(
      "mov %x0, #1\n\t"
      "cmp %x1, %x2\n\t"
      "b.eq 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_eq(10ULL, 10ULL), 1U);
}

TEST(Arm64InsnTest, B_cond_EQ_fallback) {
  constexpr auto B_eq = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(
      "mov %x0, #1\n\t"
      "cmp %x1, %x2\n\t"
      "b.eq 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_eq(10ULL, 20ULL), 2U);
}

TEST(Arm64InsnTest, B_cond_NE_branched) {
  constexpr auto B_ne = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(
      "mov %x0, #1\n\t"
      "cmp %x1, %x2\n\t"
      "b.ne 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_ne(10ULL, 20ULL), 1U);
}

TEST(Arm64InsnTest, B_cond_NE_fallback) {
  constexpr auto B_ne = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(
      "mov %x0, #1\n\t"
      "cmp %x1, %x2\n\t"
      "b.ne 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_ne(10ULL, 10ULL), 2U);
}

TEST(Arm64InsnTest, B_cond_AL) {
  constexpr auto B_al = ASM_INSN_WRAP_FUNC_R_RES(
      "mov %x0, #1\n\t"
      "b.al 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_al(), 1U);
}

TEST(Arm64InsnTest, B_cond_NV) {
  constexpr auto B_nv = ASM_INSN_WRAP_FUNC_R_RES(
      "mov %x0, #1\n\t"
      "b.nv 2f\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t");
  EXPECT_EQ(B_nv(), 1U);
}

// --- BL (Branch with Link) and RET Tests. ---

TEST(Arm64InsnTest, Bl_And_Ret) {
  constexpr auto Bl = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov %x0, #1\n\t"
      "bl 2f\n\t"
      "mov %x0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "mov %x0, #2\n\t"
      "ret\n\t"
      "3:\n\t",
      ("x30", "cc"));
  EXPECT_EQ(Bl(), 3U);
}

// --- BR (Branch to Register) Tests. ---

TEST(Arm64InsnTest, Br) {
  constexpr auto Br = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov %x0, #1\n\t"
      "adr x9, 2f\n\t"
      "br x9\n\t"
      "mov %x0, #2\n\t"
      "2:\n\t",
      ("x9"));
  EXPECT_EQ(Br(), 1U);
}

// --- BLR (Branch with Link to Register) Tests. ---

TEST(Arm64InsnTest, Blr) {
  constexpr auto Blr = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov %x0, #1\n\t"
      "adr x9, 2f\n\t"
      "blr x9\n\t"
      "mov %x0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "mov %x0, #2\n\t"
      "ret\n\t"
      "3:\n\t",
      ("x9", "x30", "cc"));
  EXPECT_EQ(Blr(), 3U);
}

// --- CBZ (Compare and Branch on Zero) Tests. ---

constexpr auto Cbz64 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %x0, #1\n\t"
    "cbz %x1, 2f\n\t"
    "mov %x0, #2\n\t"
    "2:\n\t");

constexpr auto Cbz32 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %w0, #1\n\t"
    "cbz %w1, 2f\n\t"
    "mov %w0, #2\n\t"
    "2:\n\t");

TEST(Arm64InsnTest, Cbz_Zero_64) {
  EXPECT_EQ(Cbz64(0ULL), 1U);
}

TEST(Arm64InsnTest, Cbz_NonZero_64) {
  EXPECT_EQ(Cbz64(10ULL), 2U);
}

TEST(Arm64InsnTest, Cbz_Zero_32) {
  EXPECT_EQ(Cbz32(0U), 1U);
}

TEST(Arm64InsnTest, Cbz_NonZero_32) {
  EXPECT_EQ(Cbz32(10U), 2U);
}

// --- CBNZ (Compare and Branch on Non-Zero) Tests. ---

constexpr auto Cbnz64 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %x0, #1\n\t"
    "cbnz %x1, 2f\n\t"
    "mov %x0, #2\n\t"
    "2:\n\t");

constexpr auto Cbnz32 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %w0, #1\n\t"
    "cbnz %w1, 2f\n\t"
    "mov %w0, #2\n\t"
    "2:\n\t");

TEST(Arm64InsnTest, Cbnz_Zero_64) {
  EXPECT_EQ(Cbnz64(0ULL), 2U);
}

TEST(Arm64InsnTest, Cbnz_NonZero_64) {
  EXPECT_EQ(Cbnz64(10ULL), 1U);
}

TEST(Arm64InsnTest, Cbnz_Zero_32) {
  EXPECT_EQ(Cbnz32(0U), 2U);
}

TEST(Arm64InsnTest, Cbnz_NonZero_32) {
  EXPECT_EQ(Cbnz32(10U), 1U);
}

// --- TBZ (Test and Branch on Zero) Tests. ---

constexpr auto Tbz64 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %x0, #1\n\t"
    "tbz %x1, #3, 2f\n\t"
    "mov %x0, #2\n\t"
    "2:\n\t");

constexpr auto Tbz32 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %w0, #1\n\t"
    "tbz %w1, #3, 2f\n\t"
    "mov %w0, #2\n\t"
    "2:\n\t");

TEST(Arm64InsnTest, Tbz_BitZero_64) {
  EXPECT_EQ(Tbz64(0ULL), 1U);
}

TEST(Arm64InsnTest, Tbz_BitOne_64) {
  EXPECT_EQ(Tbz64(8ULL), 2U);
}

TEST(Arm64InsnTest, Tbz_BitZero_32) {
  EXPECT_EQ(Tbz32(0U), 1U);
}

TEST(Arm64InsnTest, Tbz_BitOne_32) {
  EXPECT_EQ(Tbz32(8U), 2U);
}

// --- TBNZ (Test and Branch on Non-Zero) Tests. ---

constexpr auto Tbnz64 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %x0, #1\n\t"
    "tbnz %x1, #3, 2f\n\t"
    "mov %x0, #2\n\t"
    "2:\n\t");

constexpr auto Tbnz32 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
    "mov %w0, #1\n\t"
    "tbnz %w1, #3, 2f\n\t"
    "mov %w0, #2\n\t"
    "2:\n\t");

TEST(Arm64InsnTest, Tbnz_BitZero_64) {
  EXPECT_EQ(Tbnz64(0ULL), 2U);
}

TEST(Arm64InsnTest, Tbnz_BitOne_64) {
  EXPECT_EQ(Tbnz64(8ULL), 1U);
}

TEST(Arm64InsnTest, Tbnz_BitZero_32) {
  EXPECT_EQ(Tbnz32(0U), 2U);
}

TEST(Arm64InsnTest, Tbnz_BitOne_32) {
  EXPECT_EQ(Tbnz32(8U), 1U);
}

}  // namespace
