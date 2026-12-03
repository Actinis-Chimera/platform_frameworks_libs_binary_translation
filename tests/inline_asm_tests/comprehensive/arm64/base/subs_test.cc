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

// --- SUB (Subtract without flags) ---

TEST(Arm64InsnTest, Sub64) {
  constexpr auto sub_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %x0, %x1, %x2");
  EXPECT_EQ(sub_64(20ULL, 10ULL), 10ULL);
  EXPECT_EQ(sub_64(5ULL, 10ULL), static_cast<uint64_t>(-5LL));
}

TEST(Arm64InsnTest, Sub32) {
  constexpr auto sub_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %w0, %w1, %w2");
  EXPECT_EQ(static_cast<uint32_t>(sub_32(20U, 10U)), 10U);
  EXPECT_EQ(static_cast<uint32_t>(sub_32(5U, 10U)), static_cast<uint32_t>(-5));
}

TEST(Arm64InsnTest, Sub64_Imm) {
  constexpr auto sub_64_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sub %x0, %x1, #10");
  EXPECT_EQ(sub_64_imm(25ULL), 15ULL);
}

TEST(Arm64InsnTest, Sub32_Imm) {
  constexpr auto sub_32_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sub %w0, %w1, #10");
  EXPECT_EQ(static_cast<uint32_t>(sub_32_imm(25U)), 15U);
}

TEST(Arm64InsnTest, Sub64_ShiftedImm) {
  constexpr auto sub_64_shifted_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sub %x0, %x1, #10, lsl #12");
  EXPECT_EQ(sub_64_shifted_imm(50000ULL), 50000ULL - (10ULL << 12));
}

TEST(Arm64InsnTest, Sub32_ShiftedImm) {
  constexpr auto sub_32_shifted_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("sub %w0, %w1, #10, lsl #12");
  EXPECT_EQ(static_cast<uint32_t>(sub_32_shifted_imm(50000U)), 50000U - (10U << 12));
}

// --- SUBS (Subtract and set flags) ---

TEST(Arm64InsnTest, Subs64) {
  constexpr auto subs_64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %x0, %x2, %x3");

  // 20 - 10 = 10. No borrow (C=1).
  auto [res1, flags1] = subs_64(20ULL, 10ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 10ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // 10 - 10 = 0. Z=1, C=1.
  auto [res2, flags2] = subs_64(10ULL, 10ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res2, 0ULL);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // 5 - 10 = -5. N=1, C=0 (borrow).
  auto [res3, flags3] = subs_64(5ULL, 10ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res3, static_cast<uint64_t>(-5LL));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));

  // Signed overflow: INT64_MIN - 1 = INT64_MAX. C=1, V=1.
  auto [res4, flags4] = subs_64(0x8000'0000'0000'0000ULL, 1ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res4, 0x7fff'ffff'ffff'ffffULL);
  EXPECT_EQ(flags4, MakeNZCV(0b0011));
}

TEST(Arm64InsnTest, Subs32) {
  constexpr auto subs_32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %w0, %w2, %w3");

  // 20 - 10 = 10. C=1.
  auto [res1, flags1] = subs_32(20U, 10U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 10U);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // 10 - 10 = 0. Z=1, C=1.
  auto [res2, flags2] = subs_32(10U, 10U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), 0U);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // 5 - 10 = -5. N=1, C=0.
  auto [res3, flags3] = subs_32(5U, 10U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res3), static_cast<uint32_t>(-5));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));

  // Signed overflow: INT32_MIN - 1 = INT32_MAX. C=1, V=1.
  auto [res4, flags4] = subs_32(0x8000'0000U, 1U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res4), 0x7fff'ffffU);
  EXPECT_EQ(flags4, MakeNZCV(0b0011));
}

TEST(Arm64InsnTest, Subs64_Imm) {
  constexpr auto subs_64_imm = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("subs %x0, %x2, #10");

  // 20 - 10 = 10. C=1.
  auto [res1, flags1] = subs_64_imm(20ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 10ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // 5 - 10 = -5. N=1, C=0.
  auto [res2, flags2] = subs_64_imm(5ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res2, static_cast<uint64_t>(-5LL));
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Subs32_Imm) {
  constexpr auto subs_32_imm = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("subs %w0, %w2, #10");

  // 20 - 10 = 10. C=1.
  auto [res1, flags1] = subs_32_imm(20U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 10U);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // 5 - 10 = -5. N=1, C=0.
  auto [res2, flags2] = subs_32_imm(5U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), static_cast<uint32_t>(-5));
  EXPECT_EQ(flags2, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Subs64_ShiftedImm) {
  constexpr auto subs_64_shifted_imm =
      ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("subs %x0, %x2, #10, lsl #12");

  // (10 << 12) + 20 - (10 << 12) = 20. C=1.
  auto [res1, flags1] = subs_64_shifted_imm((10ULL << 12) + 20ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 20ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // (10 << 12) - (10 << 12) = 0. Z=1, C=1.
  auto [res2, flags2] = subs_64_shifted_imm(10ULL << 12, MakeNZCV(0b0000));
  EXPECT_EQ(res2, 0ULL);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // 5 - (10 << 12) = negative. N=1, C=0.
  auto [res3, flags3] = subs_64_shifted_imm(5ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res3, static_cast<uint64_t>(5LL - (10LL << 12)));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Subs32_ShiftedImm) {
  constexpr auto subs_32_shifted_imm =
      ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("subs %w0, %w2, #10, lsl #12");

  // (10 << 12) + 20 - (10 << 12) = 20. C=1.
  auto [res1, flags1] = subs_32_shifted_imm((10U << 12) + 20U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 20U);
  EXPECT_EQ(flags1, MakeNZCV(0b0010));

  // (10 << 12) - (10 << 12) = 0. Z=1, C=1.
  auto [res2, flags2] = subs_32_shifted_imm(10U << 12, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), 0U);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // 5 - (10 << 12) = negative. N=1, C=0.
  auto [res3, flags3] = subs_32_shifted_imm(5U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res3), static_cast<uint32_t>(5 - (10 << 12)));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

// --- SUB (Extended register) ---

TEST(Arm64InsnTest, Sub64_ExtendedReg_Uxtb_Shift) {
  constexpr auto sub_64_uxtb_shift = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %x0, %x1, %w2, uxtb #2");
  EXPECT_EQ(sub_64_uxtb_shift(500ULL, 0x1234'5678ULL), 500ULL - (0x78ULL << 2));
}

TEST(Arm64InsnTest, Sub64_ExtendedReg_Sxtw_Shift) {
  constexpr auto sub_64_sxtw_shift = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %x0, %x1, %w2, sxtw #1");
  EXPECT_EQ(sub_64_sxtw_shift(1000ULL, 0xffff'fff0ULL),
            1000ULL - static_cast<uint64_t>(-16LL << 1));
}

TEST(Arm64InsnTest, Sub32_ExtendedReg_Uxtb_Shift) {
  constexpr auto sub_32_uxtb_shift = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %w0, %w1, %w2, uxtb #1");
  EXPECT_EQ(static_cast<uint32_t>(sub_32_uxtb_shift(200U, 0x50U)), 200U - (0x50U << 1));
}

TEST(Arm64InsnTest, Sub32_ExtendedReg_Sxth_Shift) {
  constexpr auto sub_32_sxth_shift = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("sub %w0, %w1, %w2, sxth #2");
  EXPECT_EQ(static_cast<uint32_t>(sub_32_sxth_shift(100U, 0xfffeU)),
            static_cast<uint32_t>(100 - (-2 << 2)));
}

// --- SUBS (Extended register and set flags) ---

TEST(Arm64InsnTest, Subs64_ExtendedReg_Uxtb) {
  constexpr auto subs_64_uxtb = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %x0, %x2, %w3, uxtb #2");
  auto [res, flags] = subs_64_uxtb(500ULL, 0x1234'5678ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res, 500ULL - (0x78ULL << 2));
  EXPECT_EQ(flags, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Subs64_ExtendedReg_Sxtw) {
  constexpr auto subs_64_sxtw = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %x0, %x2, %w3, sxtw #2");
  auto [res, flags] = subs_64_sxtw(100ULL, 25ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res, 0ULL);
  EXPECT_EQ(flags, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Subs32_ExtendedReg_Uxtb) {
  constexpr auto subs_32_uxtb = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %w0, %w2, %w3, uxtb #1");
  auto [res, flags] = subs_32_uxtb(200U, 0x50U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 40U);
  EXPECT_EQ(flags, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Subs32_ExtendedReg_Sxtb) {
  constexpr auto subs_32_sxtb = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("subs %w0, %w2, %w3, sxtb #2");
  auto [res, flags] = subs_32_sxtb(0U, 0x05U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), static_cast<uint32_t>(-20));
  EXPECT_EQ(flags, MakeNZCV(0b1000));
}

}  // namespace
