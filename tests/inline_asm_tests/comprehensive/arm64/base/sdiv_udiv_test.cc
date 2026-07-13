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

// --- SDIV (Signed Divide) Tests ---

TEST(Arm64InsnTest, Sdiv_64) {
  constexpr auto sdiv_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sdiv %x0, %x1, %x2");

  // Positive by positive.
  EXPECT_EQ(sdiv_64(100ULL, 5ULL), 20ULL);

  // Negative by positive.
  EXPECT_EQ(sdiv_64(static_cast<uint64_t>(-100LL), 5ULL), static_cast<uint64_t>(-20LL));

  // Division by zero in ARM64 returns 0.
  EXPECT_EQ(sdiv_64(100ULL, 0ULL), 0ULL);

  // Signed overflow (INT64_MIN / -1) returns INT64_MIN.
  EXPECT_EQ(sdiv_64(0x8000'0000'0000'0000ULL, static_cast<uint64_t>(-1LL)),
            0x8000'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, Sdiv_32) {
  constexpr auto sdiv_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sdiv %w0, %w1, %w2");

  // Positive by positive.
  EXPECT_EQ(static_cast<uint32_t>(sdiv_32(100U, 5U)), 20U);

  // Negative by positive.
  EXPECT_EQ(static_cast<uint32_t>(sdiv_32(static_cast<uint32_t>(-100), 5U)),
            static_cast<uint32_t>(-20));

  // Division by zero in ARM64 returns 0.
  EXPECT_EQ(static_cast<uint32_t>(sdiv_32(100U, 0U)), 0U);

  // Signed overflow (INT32_MIN / -1) returns INT32_MIN.
  EXPECT_EQ(static_cast<uint32_t>(sdiv_32(0x8000'0000U, static_cast<uint32_t>(-1))), 0x8000'0000U);
}

// --- UDIV (Unsigned Divide) Tests ---

TEST(Arm64InsnTest, Udiv_64) {
  constexpr auto udiv_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("udiv %x0, %x1, %x2");

  // Standard unsigned division.
  EXPECT_EQ(udiv_64(0x8000'0000'0000'0000ULL, 2ULL), 0x4000'0000'0000'0000ULL);

  // Division by zero in ARM64 returns 0.
  EXPECT_EQ(udiv_64(100ULL, 0ULL), 0ULL);
}

TEST(Arm64InsnTest, Udiv_32) {
  constexpr auto udiv_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("udiv %w0, %w1, %w2");

  // Standard unsigned division.
  EXPECT_EQ(static_cast<uint32_t>(udiv_32(100U, 5U)), 20U);

  // Division by zero in ARM64 returns 0.
  EXPECT_EQ(static_cast<uint32_t>(udiv_32(100U, 0U)), 0U);
}

}  // namespace
