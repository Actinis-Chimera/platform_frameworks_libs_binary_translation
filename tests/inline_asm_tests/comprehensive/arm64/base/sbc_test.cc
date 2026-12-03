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

constexpr auto Sbc64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("sbc %x0, %x2, %x3");
constexpr auto Sbc32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("sbc %w0, %w2, %w3");
constexpr auto Sbcs64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("sbcs %x0, %x2, %x3");
constexpr auto Sbcs32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("sbcs %w0, %w2, %w3");

// --- SBC (Subtract with Carry) Tests ---

TEST(Arm64InsnTest, Sbc64_Carry1) {
  // C=1 (no borrow): 30 - 10 - 0 = 20.
  auto [res, nzcv_out] = Sbc64(30ULL, 10ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res, 20ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Sbc64_Carry0) {
  // C=0 (borrow): 30 - 10 - 1 = 19.
  auto [res, nzcv_out] = Sbc64(30ULL, 10ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res, 19ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Sbc32_Carry1) {
  // C=1 (no borrow): 30 - 10 - 0 = 20.
  auto [res, nzcv_out] = Sbc32(30U, 10U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 20U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Sbc32_Carry0) {
  // C=0 (borrow): 30 - 10 - 1 = 19.
  auto [res, nzcv_out] = Sbc32(30U, 10U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 19U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

// --- SBCS (Subtract with Carry and Set Flags) Tests ---

TEST(Arm64InsnTest, Sbcs64_NoBorrow) {
  // 20 - 10 = 10. C=1.
  auto [res, nzcv_out] = Sbcs64(20ULL, 10ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res, 10ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Sbcs64_BorrowOut) {
  // 10 - 20 = -10. N=1, C=0 (borrow occurred).
  auto [res, nzcv_out] = Sbcs64(10ULL, 20ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res, static_cast<uint64_t>(-10LL));
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Sbcs64_Zero) {
  // 10 - 10 = 0. Z=1, C=1.
  auto [res, nzcv_out] = Sbcs64(10ULL, 10ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res, 0ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Sbcs64_SignedOverflow) {
  // -2^63 - 1 = 2^63 - 1. C=1, V=1.
  auto [res, nzcv_out] = Sbcs64(0x8000'0000'0000'0000ULL, 1ULL, MakeNZCV(0b0010));
  EXPECT_EQ(res, 0x7fff'ffff'ffff'ffffULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0011));
}

TEST(Arm64InsnTest, Sbcs32_NoBorrow) {
  // 20 - 10 = 10. C=1.
  auto [res, nzcv_out] = Sbcs32(20U, 10U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Sbcs32_BorrowOut) {
  // 10 - 20 = -10. N=1, C=0.
  auto [res, nzcv_out] = Sbcs32(10U, 20U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), static_cast<uint32_t>(-10));
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Sbcs32_Zero) {
  // 10 - 10 = 0. Z=1, C=1.
  auto [res, nzcv_out] = Sbcs32(10U, 10U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Sbcs32_SignedOverflow) {
  // -2^31 - 1 = 2^31 - 1. C=1, V=1.
  auto [res, nzcv_out] = Sbcs32(0x8000'0000U, 1U, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x7fff'ffffU);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0011));
}

}  // namespace
