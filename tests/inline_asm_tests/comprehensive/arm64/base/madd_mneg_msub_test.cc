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

// --- MADD Tests ---

TEST(Arm64InsnTest, Madd_64) {
  constexpr auto madd_64 = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("madd %x0, %x1, %x2, %x3");

  // 3 * 4 + 5 = 17.
  EXPECT_EQ(madd_64(3ULL, 4ULL, 5ULL), 17ULL);
}

TEST(Arm64InsnTest, Madd_32) {
  constexpr auto madd_32 = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("madd %w0, %w1, %w2, %w3");

  // 3 * 4 + 5 = 17.
  EXPECT_EQ(static_cast<uint32_t>(madd_32(3U, 4U, 5U)), 17U);
}

// --- MNEG Tests ---

TEST(Arm64InsnTest, Mneg_64) {
  constexpr auto mneg_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("mneg %x0, %x1, %x2");

  // -(3 * 4) = -12.
  EXPECT_EQ(mneg_64(3ULL, 4ULL), static_cast<uint64_t>(-12LL));
}

TEST(Arm64InsnTest, Mneg_32) {
  constexpr auto mneg_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("mneg %w0, %w1, %w2");

  // -(3 * 4) = -12.
  EXPECT_EQ(static_cast<uint32_t>(mneg_32(3U, 4U)), static_cast<uint32_t>(-12));
}

// --- MSUB Tests ---

TEST(Arm64InsnTest, Msub_64) {
  constexpr auto msub_64 = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("msub %x0, %x1, %x2, %x3");

  // 20 - (3 * 4) = 8.
  EXPECT_EQ(msub_64(3ULL, 4ULL, 20ULL), 8ULL);
}

TEST(Arm64InsnTest, Msub_32) {
  constexpr auto msub_32 = ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG("msub %w0, %w1, %w2, %w3");

  // 20 - (3 * 4) = 8.
  EXPECT_EQ(static_cast<uint32_t>(msub_32(3U, 4U, 20U)), 8U);
}

}  // namespace
