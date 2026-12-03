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

// --- UMADDL (Unsigned Multiply-Add Long) Tests ---

TEST(Arm64InsnTest, Umaddl) {
  constexpr auto umaddl = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("umaddl %x0, %w1, %w2, %x3");

  // (2^32 - 1) * 2 + 5 = 8589934595 (0x2'0000'0003).
  EXPECT_EQ(umaddl(0xffff'ffffU, 2U, 5ULL), 0x2'0000'0003ULL);
}

// --- UMNEGL (Unsigned Multiply-Negate Long) Tests ---

TEST(Arm64InsnTest, Umnegl) {
  constexpr auto umnegl = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("umnegl %x0, %w1, %w2");

  // -(100 * 5) = -500 in 64-bit.
  EXPECT_EQ(umnegl(100U, 5U), static_cast<uint64_t>(-500LL));
}

// --- UMSUBL (Unsigned Multiply-Subtract Long) Tests ---

TEST(Arm64InsnTest, Umsubl) {
  constexpr auto umsubl = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("umsubl %x0, %w1, %w2, %x3");

  // 1000 - (100 * 5) = 500.
  EXPECT_EQ(umsubl(100U, 5U, 1000ULL), 500ULL);
}

// --- UMULH (Unsigned Multiply High) Tests ---

TEST(Arm64InsnTest, Umulh) {
  constexpr auto umulh = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("umulh %x0, %x1, %x2");

  // High 64 bits of 2^63 * 4 (2^65) is 2.
  EXPECT_EQ(umulh(0x8000'0000'0000'0000ULL, 4ULL), 2ULL);

  // High 64 bits of (2^64 - 1) * (2^64 - 1) is 2^64 - 2.
  EXPECT_EQ(umulh(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL), 0xffff'ffff'ffff'fffeULL);
}

}  // namespace
