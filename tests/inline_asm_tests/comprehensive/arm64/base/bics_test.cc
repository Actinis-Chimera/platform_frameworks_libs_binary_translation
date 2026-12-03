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

// --- BIC (Bitwise Bit Clear without flags) Tests ---

TEST(Arm64InsnTest, Bic64) {
  constexpr auto kBic64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("bic %x0, %x1, %x2");

  // 0x13 & ~0x1 = 0x12.
  EXPECT_EQ(kBic64(0x13ULL, 0x1ULL), 0x12ULL);
  EXPECT_EQ(kBic64(0xffff'ffff'ffff'ffffULL, 0x0000'0000'0000'00ffULL), 0xffff'ffff'ffff'ff00ULL);
}

TEST(Arm64InsnTest, Bic64_Shifted) {
  constexpr auto kBic64Lsl4 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("bic %x0, %x1, %x2, lsl #4");

  // 0x13 & ~(0x1 << 4) = 0x13 & ~0x10 = 0x03.
  EXPECT_EQ(kBic64Lsl4(0x13ULL, 0x1ULL), 0x3ULL);
}

TEST(Arm64InsnTest, Bic32) {
  constexpr auto kBic32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("bic %w0, %w1, %w2");

  // 0x13 & ~0x1 = 0x12.
  EXPECT_EQ(static_cast<uint32_t>(kBic32(0x13U, 0x1U)), 0x12U);
  EXPECT_EQ(static_cast<uint32_t>(kBic32(0xffff'ffffU, 0x0000'00ffU)), 0xffff'ff00U);
}

TEST(Arm64InsnTest, Bic32_Shifted) {
  constexpr auto kBic32Lsl4 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("bic %w0, %w1, %w2, lsl #4");

  // 0x13 & ~(0x1 << 4) = 0x13 & ~0x10 = 0x03.
  EXPECT_EQ(static_cast<uint32_t>(kBic32Lsl4(0x13U, 0x1U)), 0x3U);
}

// --- BICS (Bitwise Bit Clear setting flags) Tests ---

TEST(Arm64InsnTest, Bics64_NoFlags) {
  constexpr auto kBics64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3");

  // 3 & ~1 = 2. Clears C and V if they were set.
  auto [res, nzcv_out] = kBics64(3ULL, 1ULL, MakeNZCV(0b0011));
  EXPECT_EQ(res, 2ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Bics64_Zero) {
  constexpr auto kBics64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3");

  // 1 & ~1 = 0. Sets Z=1. Clears C and V.
  auto [res, nzcv_out] = kBics64(1ULL, 1ULL, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Bics64_Negative) {
  constexpr auto kBics64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3");

  // 0x8000... & ~0 = 0x8000... Sets N=1. Clears C and V.
  auto [res, nzcv_out] = kBics64(0x8000'0000'0000'0000ULL, 0ULL, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0x8000'0000'0000'0000ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Bics64_Lsl4) {
  constexpr auto kBics64Lsl4 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3, lsl #4");

  // 0x13 & ~(0x1 << 4) = 0x13 & ~0x10 = 0x03. Clears C and V.
  auto [res, nzcv_out] = kBics64Lsl4(0x13ULL, 1ULL, MakeNZCV(0b0011));
  EXPECT_EQ(res, 3ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Bics32_NoFlags) {
  constexpr auto kBics32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3");

  // 3 & ~1 = 2. Clears C and V.
  auto [res, nzcv_out] = kBics32(3U, 1U, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 2U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Bics32_Zero) {
  constexpr auto kBics32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3");

  // 1 & ~1 = 0. Sets Z=1. Clears C and V.
  auto [res, nzcv_out] = kBics32(1U, 1U, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Bics32_Negative) {
  constexpr auto kBics32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3");

  // 0x8000... & ~0 = 0x8000... Sets N=1. Clears C and V.
  auto [res, nzcv_out] = kBics32(0x8000'0000U, 0U, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x8000'0000U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Bics32_Lsl4) {
  constexpr auto kBics32Lsl4 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3, lsl #4");

  // 0x13 & ~(0x1 << 4) = 0x13 & ~0x10 = 0x03. Clears C and V.
  auto [res, nzcv_out] = kBics32Lsl4(0x13U, 1U, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 3U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

}  // namespace
