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

TEST(Arm64InsnTest, B_Unconditional) {
  uint64_t res = 0;
  asm volatile(
      "mov %0, #1\n\t"
      "b 2f\n\t"
      "mov %0, #2\n\t"
      "2:\n\t"
      : "+r"(res)
      :
      : "cc");
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, B_Backward) {
  uint64_t res = 0;
  asm volatile(
      "mov %0, #1\n\t"
      "b 2f\n\t"
      "1:\n\t"
      "mov %0, #3\n\t"
      "b 3f\n\t"
      "2:\n\t"
      "b 1b\n\t"
      "3:\n\t"
      : "+r"(res)
      :
      : "cc");
  // Sequence:
  // res = 1
  // branch to 2:
  // 2: branch to 1b
  // 1: res = 3
  // branch to 3:
  // 3: end
  EXPECT_EQ(res, 3U);
}

}  // namespace
