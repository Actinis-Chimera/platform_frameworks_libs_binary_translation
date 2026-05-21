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

constexpr auto Bics64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3");
constexpr auto Bics64_Lsl4 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %x0, %x2, %x3, LSL #4");
constexpr auto Bics32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3");
constexpr auto Bics32_Lsl4 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("bics %w0, %w2, %w3, LSL #4");

// --- 64-bit Tests ---

TEST(Arm64InsnTest, Bics64_NoFlags) {
  // 3 & ~1 = 2. Clear C and V if they were set.
  auto [res, nzcv_out] = Bics64(3, 1, MakeNZCV(0b0011));
  EXPECT_EQ(res, 2U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Bics64_Zero) {
  // 1 & ~1 = 0. Z=1. Clear C and V.
  auto [res, nzcv_out] = Bics64(1, 1, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Bics64_Negative) {
  // 0x8000... & ~0 = 0x8000... N=1. Clear C and V.
  auto [res, nzcv_out] = Bics64(0x8000'0000'0000'0000ULL, 0, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0x8000'0000'0000'0000ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Bics64_Lsl4) {
  // 0x13 & ~(0x1 << 4) = 0x13 & ~0x10 = 0x13 & 0xff...ef = 0x03
  auto [res, nzcv_out] = Bics64_Lsl4(0x13, 1, MakeNZCV(0b0011));
  EXPECT_EQ(res, 3U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

// --- 32-bit Tests ---

TEST(Arm64InsnTest, Bics32_NoFlags) {
  auto [res, nzcv_out] = Bics32(3, 1, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 2U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Bics32_Zero) {
  auto [res, nzcv_out] = Bics32(1, 1, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Bics32_Negative) {
  auto [res, nzcv_out] = Bics32(0x8000'0000U, 0, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x8000'0000U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Bics32_Lsl4) {
  auto [res, nzcv_out] = Bics32_Lsl4(0x13, 1, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 3U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

}  // namespace
