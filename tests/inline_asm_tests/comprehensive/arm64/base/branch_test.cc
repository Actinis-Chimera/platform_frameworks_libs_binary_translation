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

namespace {

// --- B (Unconditional Branch) Tests ---

TEST(Arm64InsnTest, B_Unconditional) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "b 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=r"(res)
      :
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, B_Backward) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "b 2f\n\t"
      "1:\n\t"
      "mov %0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "b 1b\n\t"
      "3:\n\t"
      : "=r"(res)
      :
      : "cc");
  EXPECT_EQ(res, 3U);
}

// --- B.cond (Conditional Branch) Tests ---

TEST(Arm64InsnTest, B_cond_EQ_branched) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "cmp %1, %2\n\t"
      "b.eq 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)  // Earlyclobber because we write before inputs %1, %2 are read.
      : "r"(10ULL), "r"(10ULL)
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, B_cond_EQ_fallback) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "cmp %1, %2\n\t"
      "b.eq 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(10ULL), "r"(20ULL)
      : "cc");
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, B_cond_NE_branched) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "cmp %1, %2\n\t"
      "b.ne 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(10ULL), "r"(20ULL)
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, B_cond_NE_fallback) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "cmp %1, %2\n\t"
      "b.ne 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(10ULL), "r"(10ULL)
      : "cc");
  EXPECT_EQ(res, 2U);
}

// --- BL (Branch with Link) and RET Tests ---

TEST(Arm64InsnTest, Bl_And_Ret) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "bl 2f\n\t"
      "mov %0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "mov %0, #2\n\t"
      "ret\n\t"
      "3:\n\t"
      : "=r"(res)::"x30", "cc");
  EXPECT_EQ(res, 3U);
}

// --- BR (Branch to Register) Tests ---

TEST(Arm64InsnTest, Br) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "adr x9, 2f\n\t"
      "br x9\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=r"(res)::"x9", "cc");
  EXPECT_EQ(res, 1U);
}

// --- BLR (Branch with Link to Register) Tests ---

TEST(Arm64InsnTest, Blr) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "adr x9, 2f\n\t"
      "blr x9\n\t"
      "mov %0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "mov %0, #2\n\t"
      "ret\n\t"
      "3:\n\t"
      : "=r"(res)::"x9", "x30", "cc");
  EXPECT_EQ(res, 3U);
}

// --- CBZ (Compare and Branch on Zero) Tests ---

#define ASM_CBZ_64(res, input_val) \
  asm volatile(                    \
      "mov %0, #1\n\t"             \
      "cbz %1, 2f\n\t"             \
      "mov %0, #2\n\t"             \
      "2:\n\t"                     \
      : "=&r"(res)                 \
      : "r"(input_val)             \
      : "cc")

#define ASM_CBZ_32(res, input_val) \
  asm volatile(                    \
      "mov %w0, #1\n\t"            \
      "cbz %w1, 2f\n\t"            \
      "mov %w0, #2\n\t"            \
      "2:\n\t"                     \
      : "=&r"(res)                 \
      : "r"(input_val)             \
      : "cc")

TEST(Arm64InsnTest, Cbz_Zero_64) {
  uint64_t res;
  ASM_CBZ_64(res, 0ULL);
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Cbz_NonZero_64) {
  uint64_t res;
  ASM_CBZ_64(res, 10ULL);
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Cbz_Zero_32) {
  uint32_t res;
  ASM_CBZ_32(res, 0U);
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Cbz_NonZero_32) {
  uint32_t res;
  ASM_CBZ_32(res, 10U);
  EXPECT_EQ(res, 2U);
}

// --- CBNZ (Compare and Branch on Non-Zero) Tests ---

#define ASM_CBNZ_64(res, input_val) \
  asm volatile(                     \
      "mov %0, #1\n\t"              \
      "cbnz %1, 2f\n\t"             \
      "mov %0, #2\n\t"              \
      "2:\n\t"                      \
      : "=&r"(res)                  \
      : "r"(input_val)              \
      : "cc")

#define ASM_CBNZ_32(res, input_val) \
  asm volatile(                     \
      "mov %w0, #1\n\t"             \
      "cbnz %w1, 2f\n\t"            \
      "mov %w0, #2\n\t"             \
      "2:\n\t"                      \
      : "=&r"(res)                  \
      : "r"(input_val)              \
      : "cc")

TEST(Arm64InsnTest, Cbnz_Zero_64) {
  uint64_t res;
  ASM_CBNZ_64(res, 0ULL);
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Cbnz_NonZero_64) {
  uint64_t res;
  ASM_CBNZ_64(res, 10ULL);
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Cbnz_Zero_32) {
  uint32_t res;
  ASM_CBNZ_32(res, 0U);
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Cbnz_NonZero_32) {
  uint32_t res;
  ASM_CBNZ_32(res, 10U);
  EXPECT_EQ(res, 1U);
}

// --- TBZ (Test and Branch on Zero) Tests ---

TEST(Arm64InsnTest, Tbz_BitZero_64) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "tbz %1, #3, 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(0ULL)
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Tbz_BitOne_64) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "tbz %1, #3, 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(8ULL)
      : "cc");
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Tbz_BitZero_32) {
  uint32_t res;
  asm volatile(
      "mov %w0, #1\n\t"
      "tbz %w1, #3, 2f\n\t"
      "mov %w0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(0U)
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Tbz_BitOne_32) {
  uint32_t res;
  asm volatile(
      "mov %w0, #1\n\t"
      "tbz %w1, #3, 2f\n\t"
      "mov %w0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(8U)
      : "cc");
  EXPECT_EQ(res, 2U);
}

// --- TBNZ (Test and Branch on Non-Zero) Tests ---

TEST(Arm64InsnTest, Tbnz_BitZero_64) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "tbnz %1, #3, 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(0ULL)
      : "cc");
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Tbnz_BitOne_64) {
  uint64_t res;
  asm volatile(
      "mov %0, #1\n\t"
      "tbnz %1, #3, 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(8ULL)
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Tbnz_BitZero_32) {
  uint32_t res;
  asm volatile(
      "mov %w0, #1\n\t"
      "tbnz %w1, #3, 2f\n\t"
      "mov %w0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(0U)
      : "cc");
  EXPECT_EQ(res, 2U);
}

TEST(Arm64InsnTest, Tbnz_BitOne_32) {
  uint32_t res;
  asm volatile(
      "mov %w0, #1\n\t"
      "tbnz %w1, #3, 2f\n\t"
      "mov %w0, #2\n\t"
      "2:\n\t"
      : "=&r"(res)
      : "r"(8U)
      : "cc");
  EXPECT_EQ(res, 1U);
}

}  // namespace
