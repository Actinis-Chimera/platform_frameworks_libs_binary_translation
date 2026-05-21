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

}  // namespace
