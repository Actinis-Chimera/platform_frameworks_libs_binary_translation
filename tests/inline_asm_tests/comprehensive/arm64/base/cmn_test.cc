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

constexpr auto Cmn64 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %x1, %x2");
constexpr auto Cmn32 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %w1, %w2");

constexpr auto Cmn64Imm20 = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("cmn %x1, #20");
constexpr auto Cmn32Imm20 = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("cmn %w1, #20");

constexpr auto Cmn64ShiftedImm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("cmn %x1, #20, lsl #12");
constexpr auto Cmn32ShiftedImm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("cmn %w1, #20, lsl #12");

constexpr auto Cmn64ShiftedBy2 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %x1, %x2, lsl #2");
constexpr auto Cmn32ShiftedBy2 = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %w1, %w2, lsl #2");

constexpr auto Cmn64ExtendedUxtb = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %x1, %w2, uxtb #2");
constexpr auto Cmn32ExtendedSxth = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("cmn %w1, %w2, sxth #1");

TEST(Arm64InsnTest, Cmn64_Register) {
  // No flags
  EXPECT_EQ(Cmn64(10, 20, MakeNZCV(0b0000)), MakeNZCV(0b0000));

  // Zero flag (Z=1)
  EXPECT_EQ(Cmn64(0, 0, MakeNZCV(0b0000)), MakeNZCV(0b0100));

  // Zero with carry (Z=1, C=1)
  EXPECT_EQ(Cmn64(-10, 10, MakeNZCV(0b0000)), MakeNZCV(0b0110));
  EXPECT_EQ(Cmn64(0xffff'ffff'ffff'ffffULL, 1, MakeNZCV(0b0000)), MakeNZCV(0b0110));

  // Negative flag (N=1)
  EXPECT_EQ(Cmn64(-10, 5, MakeNZCV(0b0000)), MakeNZCV(0b1000));

  // Signed overflow (N=1, V=1)
  EXPECT_EQ(Cmn64(0x7fff'ffff'ffff'ffffULL, 1, MakeNZCV(0b0000)), MakeNZCV(0b1001));
}

TEST(Arm64InsnTest, Cmn32_Register) {
  // No flags
  EXPECT_EQ(Cmn32(10, 20, MakeNZCV(0b0000)), MakeNZCV(0b0000));

  // Zero flag (Z=1)
  EXPECT_EQ(Cmn32(0, 0, MakeNZCV(0b0000)), MakeNZCV(0b0100));

  // Zero with carry (Z=1, C=1)
  EXPECT_EQ(Cmn32(-10, 10, MakeNZCV(0b0000)), MakeNZCV(0b0110));
  EXPECT_EQ(Cmn32(0xffff'ffffU, 1, MakeNZCV(0b0000)), MakeNZCV(0b0110));

  // Negative flag (N=1)
  EXPECT_EQ(Cmn32(-10, 5, MakeNZCV(0b0000)), MakeNZCV(0b1000));

  // Signed overflow (N=1, V=1)
  EXPECT_EQ(Cmn32(0x7fff'ffffU, 1, MakeNZCV(0b0000)), MakeNZCV(0b1001));
}

TEST(Arm64InsnTest, Cmn64_Immediate) {
  EXPECT_EQ(Cmn64Imm20(10, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  EXPECT_EQ(Cmn64Imm20(-20, MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn32_Immediate) {
  EXPECT_EQ(Cmn32Imm20(10, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  EXPECT_EQ(Cmn32Imm20(-20, MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn64_ShiftedImmediate) {
  EXPECT_EQ(Cmn64ShiftedImm(10, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  EXPECT_EQ(Cmn64ShiftedImm(-(20LL << 12), MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn32_ShiftedImmediate) {
  EXPECT_EQ(Cmn32ShiftedImm(10, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  EXPECT_EQ(Cmn32ShiftedImm(static_cast<uint32_t>(-(20 << 12)), MakeNZCV(0b0000)),
            MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn64_ShiftedRegister) {
  // 10 + (5 << 2) = 30
  EXPECT_EQ(Cmn64ShiftedBy2(10, 5, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  // -20 + (5 << 2) = 0 with carry
  EXPECT_EQ(Cmn64ShiftedBy2(-20, 5, MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn32_ShiftedRegister) {
  // 10 + (5 << 2) = 30
  EXPECT_EQ(Cmn32ShiftedBy2(10, 5, MakeNZCV(0b0000)), MakeNZCV(0b0000));
  // -20 + (5 << 2) = 0 with carry
  EXPECT_EQ(Cmn32ShiftedBy2(-20, 5, MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn64_ExtendedRegister) {
  // -480 + (0x78 << 2) = -480 + 480 = 0 with carry
  EXPECT_EQ(Cmn64ExtendedUxtb(static_cast<uint64_t>(-480LL), 0x1234'5678ULL, MakeNZCV(0b0000)),
            MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Cmn32_ExtendedRegister) {
  // 4 + (-2 << 1) = 4 - 4 = 0 with carry
  EXPECT_EQ(Cmn32ExtendedSxth(4U, 0xfffeU, MakeNZCV(0b0000)), MakeNZCV(0b0110));
}

}  // namespace
