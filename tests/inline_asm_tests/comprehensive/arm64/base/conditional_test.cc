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

constexpr auto Ccmp64Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmp %x1, %x2, #4, eq");
constexpr auto Ccmp32Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmp %w1, %w2, #4, eq");
constexpr auto Ccmp64Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmp %x1, #10, #4, eq");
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

constexpr auto Ccmn64Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmn %x1, %x2, #4, eq");
constexpr auto Ccmn32Reg = ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG("ccmn %w1, %w2, #4, eq");
constexpr auto Ccmn64Imm = ASM_INSN_WRAP_FUNC_F_RES_RF_ARG("ccmn %x1, #10, #4, eq");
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

// --- CSEL (Conditional Select) Tests ---

constexpr auto Csel64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csel %x0, %x2, %x3, eq");
constexpr auto Csel32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csel %w0, %w2, %w3, eq");

TEST(Arm64InsnTest, Csel64Met) {
  auto [res, _] = Csel64(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Csel64NotMet) {
  auto [res, _] = Csel64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, 20U);
}

TEST(Arm64InsnTest, Csel32Met) {
  auto [res, _] = Csel32(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Csel32NotMet) {
  auto [res, _] = Csel32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 20U);
}

// --- CSINC, CSINV, CSNEG (Conditional Select Variants) Tests ---

constexpr auto Csinc64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csinc %x0, %x2, %x3, eq");
constexpr auto Csinc32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csinc %w0, %w2, %w3, eq");
constexpr auto Csinv64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csinv %x0, %x2, %x3, eq");
constexpr auto Csinv32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csinv %w0, %w2, %w3, eq");
constexpr auto Csneg64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csneg %x0, %x2, %x3, eq");
constexpr auto Csneg32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("csneg %w0, %w2, %w3, eq");

TEST(Arm64InsnTest, Csinc64Met) {
  auto [res, _] = Csinc64(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Csinc64NotMet) {
  auto [res, _] = Csinc64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, 21U);
}

TEST(Arm64InsnTest, Csinc32Met) {
  auto [res, _] = Csinc32(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Csinc32NotMet) {
  auto [res, _] = Csinc32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 21U);
}

TEST(Arm64InsnTest, Csinv64Met) {
  auto [res, _] = Csinv64(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Csinv64NotMet) {
  auto [res, _] = Csinv64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, ~20ULL);
}

TEST(Arm64InsnTest, Csinv32Met) {
  auto [res, _] = Csinv32(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Csinv32NotMet) {
  auto [res, _] = Csinv32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), ~20U);
}

TEST(Arm64InsnTest, Csneg64Met) {
  auto [res, _] = Csneg64(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Csneg64NotMet) {
  auto [res, _] = Csneg64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, -20ULL);
}

TEST(Arm64InsnTest, Csneg32Met) {
  auto [res, _] = Csneg32(10, 20, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Csneg32NotMet) {
  auto [res, _] = Csneg32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), -20U);
}

// --- CINC, CINV, CNEG (Conditional Helpers - Aliases) Tests ---

constexpr auto Cinc64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cinc %x0, %x2, eq");
constexpr auto Cinc32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cinc %w0, %w2, eq");
constexpr auto Cinv64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cinv %x0, %x2, eq");
constexpr auto Cinv32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cinv %w0, %w2, eq");
constexpr auto Cneg64 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cneg %x0, %x2, eq");
constexpr auto Cneg32 = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("cneg %w0, %w2, eq");

TEST(Arm64InsnTest, Cinc64Met) {
  auto [res, _] = Cinc64(10, MakeNZCV(0b0100));
  EXPECT_EQ(res, 11U);
}

TEST(Arm64InsnTest, Cinc64NotMet) {
  auto [res, _] = Cinc64(10, MakeNZCV(0b0000));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Cinc32Met) {
  auto [res, _] = Cinc32(10, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 11U);
}

TEST(Arm64InsnTest, Cinc32NotMet) {
  auto [res, _] = Cinc32(10, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Cinv64Met) {
  auto [res, _] = Cinv64(10, MakeNZCV(0b0100));
  EXPECT_EQ(res, ~10ULL);
}

TEST(Arm64InsnTest, Cinv64NotMet) {
  auto [res, _] = Cinv64(10, MakeNZCV(0b0000));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Cinv32Met) {
  auto [res, _] = Cinv32(10, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), ~10U);
}

TEST(Arm64InsnTest, Cinv32NotMet) {
  auto [res, _] = Cinv32(10, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

TEST(Arm64InsnTest, Cneg64Met) {
  auto [res, _] = Cneg64(10, MakeNZCV(0b0100));
  EXPECT_EQ(res, -10ULL);
}

TEST(Arm64InsnTest, Cneg64NotMet) {
  auto [res, _] = Cneg64(10, MakeNZCV(0b0000));
  EXPECT_EQ(res, 10U);
}

TEST(Arm64InsnTest, Cneg32Met) {
  auto [res, _] = Cneg32(10, MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), -10U);
}

TEST(Arm64InsnTest, Cneg32NotMet) {
  auto [res, _] = Cneg32(10, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 10U);
}

// --- CSET, CSETM (Conditional Set - Aliases) Tests ---

constexpr auto Cset64 = ASM_INSN_WRAP_FUNC_RF_RES_F_ARG("cset %x0, eq");
constexpr auto Cset32 = ASM_INSN_WRAP_FUNC_RF_RES_F_ARG("cset %w0, eq");
constexpr auto Csetm64 = ASM_INSN_WRAP_FUNC_RF_RES_F_ARG("csetm %x0, eq");
constexpr auto Csetm32 = ASM_INSN_WRAP_FUNC_RF_RES_F_ARG("csetm %w0, eq");

TEST(Arm64InsnTest, Cset64Met) {
  auto [res, _] = Cset64(MakeNZCV(0b0100));
  EXPECT_EQ(res, 1U);
}

TEST(Arm64InsnTest, Cset64NotMet) {
  auto [res, _] = Cset64(MakeNZCV(0b0000));
  EXPECT_EQ(res, 0U);
}

TEST(Arm64InsnTest, Cset32Met) {
  auto [res, _] = Cset32(MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 1U);
}

TEST(Arm64InsnTest, Cset32NotMet) {
  auto [res, _] = Cset32(MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
}

TEST(Arm64InsnTest, Csetm64Met) {
  auto [res, _] = Csetm64(MakeNZCV(0b0100));
  EXPECT_EQ(res, -1ULL);
}

TEST(Arm64InsnTest, Csetm64NotMet) {
  auto [res, _] = Csetm64(MakeNZCV(0b0000));
  EXPECT_EQ(res, 0U);
}

TEST(Arm64InsnTest, Csetm32Met) {
  auto [res, _] = Csetm32(MakeNZCV(0b0100));
  EXPECT_EQ(static_cast<uint32_t>(res), 0xffff'ffffU);
}

TEST(Arm64InsnTest, Csetm32NotMet) {
  auto [res, _] = Csetm32(MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
}

}  // namespace
