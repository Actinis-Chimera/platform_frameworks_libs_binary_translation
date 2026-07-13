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

// --- NEG (Negate) Tests ---

TEST(Arm64InsnTest, Neg_64) {
  constexpr auto neg_64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("neg %x0, %x1");

  // Positive to negative.
  EXPECT_EQ(neg_64(5ULL), static_cast<uint64_t>(-5LL));

  // Negative to positive.
  EXPECT_EQ(neg_64(static_cast<uint64_t>(-5LL)), 5ULL);
}

TEST(Arm64InsnTest, Neg_32) {
  constexpr auto neg_32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("neg %w0, %w1");

  // Positive to negative.
  EXPECT_EQ(static_cast<uint32_t>(neg_32(5U)), static_cast<uint32_t>(-5));

  // Negative to positive.
  EXPECT_EQ(static_cast<uint32_t>(neg_32(static_cast<uint32_t>(-5))), 5U);
}

// --- NEGS (Negate and Set Flags) Tests ---

TEST(Arm64InsnTest, Negs_64) {
  constexpr auto negs_64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("negs %x0, %x2");

  // 0 - 0 = 0. Z=1, C=1 (no borrow occurred).
  auto [res1, flags1] = negs_64(0ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 0ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0110));

  // 0 - 5 = -5. N=1, C=0.
  auto [res2, flags2] = negs_64(5ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res2, static_cast<uint64_t>(-5LL));
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Negs_32) {
  constexpr auto negs_32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("negs %w0, %w2");

  // 0 - 0 = 0. Z=1, C=1.
  auto [res1, flags1] = negs_32(0U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 0U);
  EXPECT_EQ(flags1, MakeNZCV(0b0110));

  // 0 - 5 = -5. N=1.
  auto [res2, flags2] = negs_32(5U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), static_cast<uint32_t>(-5));
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

// --- NGC (Negate with Carry) Tests ---

TEST(Arm64InsnTest, Ngc_64) {
  constexpr auto ngc_64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("ngc %x0, %x2");

  // C=1: ~5 + 1 = -5.
  auto [res1, _] = ngc_64(5ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res1, static_cast<uint64_t>(-5LL));

  // C=0: ~5 + 0 = -6.
  auto [res2, _2] = ngc_64(5ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res2, static_cast<uint64_t>(-6LL));
}

TEST(Arm64InsnTest, Ngc_32) {
  constexpr auto ngc_32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("ngc %w0, %w2");

  // C=1: ~5 + 1 = -5.
  auto [res1, _] = ngc_32(5U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res1), static_cast<uint32_t>(-5));

  // C=0: ~5 + 0 = -6.
  auto [res2, _2] = ngc_32(5U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), static_cast<uint32_t>(-6));
}

// --- NGCS (Negate with Carry and Set Flags) Tests ---

TEST(Arm64InsnTest, Ngcs_64) {
  constexpr auto ngcs_64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("ngcs %x0, %x2");

  // C=1, arg 0: ~0 + 1 = 0. Z=1, C=1.
  auto [res1, flags1] = ngcs_64(0ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res1, 0ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0110));

  // C=0, arg 0: ~0 + 0 = -1. N=1, C=0.
  auto [res2, flags2] = ngcs_64(0ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res2, 0xffff'ffff'ffff'ffffULL);
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ngcs_32) {
  constexpr auto ngcs_32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("ngcs %w0, %w2");

  // C=1, arg 0: ~0 + 1 = 0. Z=1, C=1.
  auto [res1, flags1] = ngcs_32(0U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res1), 0U);
  EXPECT_EQ(flags1, MakeNZCV(0b0110));

  // C=0, arg 0: ~0 + 0 = -1. N=1, C=0.
  auto [res2, flags2] = ngcs_32(0U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), 0xffff'ffffU);
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

}  // namespace
