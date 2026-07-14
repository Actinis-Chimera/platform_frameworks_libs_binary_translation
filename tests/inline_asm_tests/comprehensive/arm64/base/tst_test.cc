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

// --- TST (Test bits, alias of ANDS setting flags and discarding result) ---

TEST(Arm64InsnTest, Tst64_Register) {
  constexpr auto tst_64 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("tst %x1, %x2");

  // Non-zero result: 0x3 & 0x1 = 0x1. Clears C and V.
  EXPECT_EQ(tst_64(0x3ULL, 0x1ULL, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // Zero result: 0x2 & 0x1 = 0. Sets Z=1. Clears C and V.
  EXPECT_EQ(tst_64(0x2ULL, 0x1ULL, MakeNZCV(0b0011)), MakeNZCV(0b0100));

  // Sign bit set: bit 63 is 1. Sets N=1. Clears C and V.
  EXPECT_EQ(tst_64(0x8000'0000'0000'0000ULL, 0x8000'0000'0000'0000ULL, MakeNZCV(0b0011)),
            MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Tst32_Register) {
  constexpr auto tst_32 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("tst %w1, %w2");

  // Non-zero result: 0x3 & 0x1 = 0x1. Clears C and V.
  EXPECT_EQ(tst_32(0x3U, 0x1U, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // Zero result: 0x2 & 0x1 = 0. Sets Z=1. Clears C and V.
  EXPECT_EQ(tst_32(0x2U, 0x1U, MakeNZCV(0b0011)), MakeNZCV(0b0100));

  // Sign bit set: bit 31 is 1. Sets N=1. Clears C and V.
  EXPECT_EQ(tst_32(0x8000'0000U, 0x8000'0000U, MakeNZCV(0b0011)), MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Tst64_Immediate) {
  constexpr auto tst_64_imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("tst %x1, #0x20");

  // Non-zero result: 0x30 & 0x20 = 0x20.
  EXPECT_EQ(tst_64_imm(0x30ULL, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // Zero result: 0x10 & 0x20 = 0. Sets Z=1.
  EXPECT_EQ(tst_64_imm(0x10ULL, MakeNZCV(0b0011)), MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Tst32_Immediate) {
  constexpr auto tst_32_imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("tst %w1, #0x20");

  // Non-zero result: 0x30 & 0x20 = 0x20.
  EXPECT_EQ(tst_32_imm(0x30U, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // Zero result: 0x10 & 0x20 = 0. Sets Z=1.
  EXPECT_EQ(tst_32_imm(0x10U, MakeNZCV(0b0011)), MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Tst64_ShiftedRegister) {
  constexpr auto tst_64_shifted = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("tst %x1, %x2, lsl #2");

  // 0x20 & (0x08 << 2) = 0x20 & 0x20 = 0x20.
  EXPECT_EQ(tst_64_shifted(0x20ULL, 0x08ULL, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // 0x10 & (0x08 << 2) = 0x10 & 0x20 = 0. Sets Z=1.
  EXPECT_EQ(tst_64_shifted(0x10ULL, 0x08ULL, MakeNZCV(0b0011)), MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Tst32_ShiftedRegister) {
  constexpr auto tst_32_shifted = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("tst %w1, %w2, lsl #2");

  // 0x20 & (0x08 << 2) = 0x20 & 0x20 = 0x20.
  EXPECT_EQ(tst_32_shifted(0x20U, 0x08U, MakeNZCV(0b0011)), MakeNZCV(0b0000));

  // 0x10 & (0x08 << 2) = 0x10 & 0x20 = 0. Sets Z=1.
  EXPECT_EQ(tst_32_shifted(0x10U, 0x08U, MakeNZCV(0b0011)), MakeNZCV(0b0100));
}

}  // namespace
