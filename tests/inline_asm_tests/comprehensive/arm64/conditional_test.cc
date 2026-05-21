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
#include <tuple>

#include "utility.h"

namespace {

// --- CCMP (Conditional Compare) Tests ---

constexpr auto Ccmp64Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmp %1, %2, #4, eq");
constexpr auto Ccmp32Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmp %w1, %w2, #4, eq");
constexpr auto Ccmp64Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmp %1, #10, #4, eq");
constexpr auto Ccmp32Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmp %w1, #10, #4, eq");

TEST(Arm64InsnTest, Ccmp64RegMetEqual) {
  uint64_t nzcv = Ccmp64Reg(10, 10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmp64RegMetNotEqual) {
  uint64_t nzcv = Ccmp64Reg(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ccmp64RegNotMet) {
  uint64_t nzcv = Ccmp64Reg(10, 10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmp64ImmMetEqual) {
  uint64_t nzcv = Ccmp64Imm(10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmp64ImmMetNotEqual) {
  uint64_t nzcv = Ccmp64Imm(5, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ccmp64ImmNotMet) {
  uint64_t nzcv = Ccmp64Imm(10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmp32RegMetEqual) {
  uint64_t nzcv = Ccmp32Reg(10, 10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmp32RegMetNotEqual) {
  uint64_t nzcv = Ccmp32Reg(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ccmp32RegNotMet) {
  uint64_t nzcv = Ccmp32Reg(10, 10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmp32ImmMetEqual) {
  uint64_t nzcv = Ccmp32Imm(10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmp32ImmMetNotEqual) {
  uint64_t nzcv = Ccmp32Imm(5, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ccmp32ImmNotMet) {
  uint64_t nzcv = Ccmp32Imm(10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

// --- CCMN (Conditional Compare Negative) Tests ---

constexpr auto Ccmn64Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmn %1, %2, #4, eq");
constexpr auto Ccmn32Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmn %w1, %w2, #4, eq");
constexpr auto Ccmn64Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmn %1, #10, #4, eq");
constexpr auto Ccmn32Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmn %w1, #10, #4, eq");

TEST(Arm64InsnTest, Ccmn64RegMetEqual) {
  uint64_t nzcv = Ccmn64Reg(10, 0xffff'ffff'ffff'fff6ULL, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmn64RegMetNotEqual) {
  uint64_t nzcv = Ccmn64Reg(10, 10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ccmn64RegNotMet) {
  uint64_t nzcv = Ccmn64Reg(10, 10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmn64ImmMetEqual) {
  uint64_t nzcv = Ccmn64Imm(0xffff'ffff'ffff'fff6ULL, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmn64ImmMetNotEqual) {
  uint64_t nzcv = Ccmn64Imm(10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ccmn64ImmNotMet) {
  uint64_t nzcv = Ccmn64Imm(10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmn32RegMetEqual) {
  uint64_t nzcv = Ccmn32Reg(10, 0xffff'fff6U, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmn32RegMetNotEqual) {
  uint64_t nzcv = Ccmn32Reg(10, 10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ccmn32RegNotMet) {
  uint64_t nzcv = Ccmn32Reg(10, 10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ccmn32ImmMetEqual) {
  uint64_t nzcv = Ccmn32Imm(0xffff'fff6U, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Ccmn32ImmMetNotEqual) {
  uint64_t nzcv = Ccmn32Imm(10, MakeNZCV(0b0100));
  EXPECT_EQ(nzcv, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ccmn32ImmNotMet) {
  uint64_t nzcv = Ccmn32Imm(10, MakeNZCV(0b0000));
  EXPECT_EQ(nzcv, MakeNZCV(0b0100));
}

}  // namespace
