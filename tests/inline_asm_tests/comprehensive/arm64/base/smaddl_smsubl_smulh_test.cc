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

// --- SMADDL (Signed Multiply-Add Long) Tests ---

TEST(Arm64InsnTest, Smaddl) {
  constexpr auto smaddl = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("smaddl %x0, %w1, %w2, %x3");

  // (2^31 - 1) * 2 + 5 = 4294967299.
  EXPECT_EQ(smaddl(0x7fff'ffffU, 2U, 5ULL), 0x1'0000'0003ULL);
}

// --- SMNEGL (Signed Multiply-Negate Long) Tests ---

TEST(Arm64InsnTest, Smnegl) {
  constexpr auto smnegl = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("smnegl %x0, %w1, %w2");

  // -(-100 * 5) = 500.
  EXPECT_EQ(smnegl(static_cast<uint32_t>(-100), 5U), 500ULL);
}

// --- SMSUBL (Signed Multiply-Subtract Long) Tests ---

TEST(Arm64InsnTest, Smsubl) {
  constexpr auto smsubl = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("smsubl %x0, %w1, %w2, %x3");

  // 1000 - (100 * 5) = 500.
  EXPECT_EQ(smsubl(100U, 5U, 1000ULL), 500ULL);
}

// --- SMULH (Signed Multiply High) Tests ---

TEST(Arm64InsnTest, Smulh) {
  constexpr auto smulh = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("smulh %x0, %x1, %x2");

  // High 64 bits of 2^62 * 4 (2^64) is 1.
  EXPECT_EQ(smulh(0x4000'0000'0000'0000ULL, 4ULL), 1ULL);
}

// --- SMULL (Signed Multiply Long) Tests ---

TEST(Arm64InsnTest, Smull) {
  constexpr auto kSmull = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("smull %x0, %w1, %w2");

  // Signed 32x32 -> 64 multiply: -100 * 5 = -500.
  EXPECT_EQ(kSmull(static_cast<uint32_t>(-100), 5U), static_cast<uint64_t>(-500LL));
  EXPECT_EQ(kSmull(0x7fff'ffffU, 2U), 0xffff'fffeULL);
}

// --- UMULL (Unsigned Multiply Long) Tests ---

TEST(Arm64InsnTest, Umull) {
  constexpr auto kUmull = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("umull %x0, %w1, %w2");

  // Unsigned 32x32 -> 64 multiply.
  EXPECT_EQ(kUmull(0xffff'ffffU, 2U), 0x1'ffff'fffeULL);
  EXPECT_EQ(kUmull(0xffff'ffffU, 0xffff'ffffU), 0xffff'fffe'0000'0001ULL);
}

}  // namespace
