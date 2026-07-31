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
#include <limits>

#include "utility.h"

namespace {

constexpr auto Adds64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adds %x0, %x2, %x3");
constexpr auto Adds32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adds %w0, %w2, %w3");

TEST(Arm64InsnTest, Adds64_NoFlags) {
  auto [res, nzcv_out] = Adds64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, 30U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Adds64_Zero) {
  auto [res, nzcv_out] = Adds64(0, 0, MakeNZCV(0b0000));
  EXPECT_EQ(res, 0U);
  // Z=1 -> 0b0100
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Adds64_Negative) {
  auto [res, nzcv_out] = Adds64(-10, 5, MakeNZCV(0b0000));
  EXPECT_EQ(res, -5ULL);  // -5 as uint64_t
  // N=1 -> 0b1000
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Adds64_Carry) {
  auto [res, nzcv_out] = Adds64(0xffff'ffff'ffff'ffffULL, 1, MakeNZCV(0b0000));
  EXPECT_EQ(res, 0U);
  // Z=1, C=1 -> 0b0110
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Adds64_Overflow) {
  auto [res, nzcv_out] = Adds64(0x7fff'ffff'ffff'ffffULL, 1, MakeNZCV(0b0000));
  EXPECT_EQ(res, 0x8000'0000'0000'0000ULL);
  // N=1, V=1 -> 0b1001
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1001));
}

TEST(Arm64InsnTest, Adds32_NoFlags) {
  auto [res, nzcv_out] = Adds32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 30U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Adds32_Zero) {
  auto [res, nzcv_out] = Adds32(0, 0, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  // Z=1 -> 0b0100
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Adds32_Negative) {
  auto [res, nzcv_out] = Adds32(-10, 5, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), static_cast<uint32_t>(-5));
  // N=1 -> 0b1000
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Adds32_Carry) {
  auto [res, nzcv_out] = Adds32(0xffff'ffffU, 1, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  // Z=1, C=1 -> 0b0110
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Adds32_Overflow) {
  auto [res, nzcv_out] = Adds32(0x7fff'ffffU, 1, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x8000'0000U);
  // N=1, V=1 -> 0b1001
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1001));
}

// --- ADD (Add without flags) ---

TEST(Arm64InsnTest, Add64) {
  constexpr auto add_64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("add %x0, %x1, %x2");
  EXPECT_EQ(add_64(20ULL, 10ULL), 30ULL);
}

TEST(Arm64InsnTest, Add32) {
  constexpr auto add_32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("add %w0, %w1, %w2");
  EXPECT_EQ(static_cast<uint32_t>(add_32(20U, 10U)), 30U);
}

TEST(Arm64InsnTest, Add64_Imm) {
  constexpr auto add_64_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("add %x0, %x1, #10");
  EXPECT_EQ(add_64_imm(25ULL), 35ULL);
}

TEST(Arm64InsnTest, Add32_Imm) {
  constexpr auto add_32_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("add %w0, %w1, #10");
  EXPECT_EQ(static_cast<uint32_t>(add_32_imm(25U)), 35U);
}

TEST(Arm64InsnTest, Add64_ShiftedImm) {
  constexpr auto add_64_shifted_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("add %x0, %x1, #10, lsl #12");
  EXPECT_EQ(add_64_shifted_imm(25ULL), 25ULL + (10ULL << 12));
}

TEST(Arm64InsnTest, Add32_ShiftedImm) {
  constexpr auto add_32_shifted_imm = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("add %w0, %w1, #10, lsl #12");
  EXPECT_EQ(static_cast<uint32_t>(add_32_shifted_imm(25U)), 25U + (10U << 12));
}

// --- ADDS (Add with immediate / shifted immediate and set flags) ---

TEST(Arm64InsnTest, Adds64_Imm) {
  constexpr auto adds_64_imm = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("adds %x0, %x2, #10");

  // 20 + 10 = 30. No flags (0b0000).
  auto [res1, flags1] = adds_64_imm(20ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 30ULL);
  EXPECT_EQ(flags1, MakeNZCV(0b0000));

  // -10 + 10 = 0. Z=1, C=1 (0b0110).
  auto [res2, flags2] = adds_64_imm(static_cast<uint64_t>(-10LL), MakeNZCV(0b0000));
  EXPECT_EQ(res2, 0ULL);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // -20 + 10 = -10. N=1 (0b1000).
  auto [res3, flags3] = adds_64_imm(static_cast<uint64_t>(-20LL), MakeNZCV(0b0000));
  EXPECT_EQ(res3, static_cast<uint64_t>(-10LL));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Adds32_Imm) {
  constexpr auto adds_32_imm = ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("adds %w0, %w2, #10");

  // 20 + 10 = 30. No flags (0b0000).
  auto [res1, flags1] = adds_32_imm(20U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 30U);
  EXPECT_EQ(flags1, MakeNZCV(0b0000));

  // -10 + 10 = 0. Z=1, C=1 (0b0110).
  auto [res2, flags2] = adds_32_imm(static_cast<uint32_t>(-10), MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), 0U);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // -20 + 10 = -10. N=1 (0b1000).
  auto [res3, flags3] = adds_32_imm(static_cast<uint32_t>(-20), MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res3), static_cast<uint32_t>(-10));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Adds64_ShiftedImm) {
  constexpr auto adds_64_shifted_imm =
      ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("adds %x0, %x2, #10, lsl #12");

  // 20 + (10 << 12) = 40980. No flags (0b0000).
  auto [res1, flags1] = adds_64_shifted_imm(20ULL, MakeNZCV(0b0000));
  EXPECT_EQ(res1, 20ULL + (10ULL << 12));
  EXPECT_EQ(flags1, MakeNZCV(0b0000));

  // -(10 << 12) + (10 << 12) = 0. Z=1, C=1 (0b0110).
  auto [res2, flags2] = adds_64_shifted_imm(static_cast<uint64_t>(-(10LL << 12)), MakeNZCV(0b0000));
  EXPECT_EQ(res2, 0ULL);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // -50000 + (10 << 12) = -9040. N=1 (0b1000).
  auto [res3, flags3] = adds_64_shifted_imm(static_cast<uint64_t>(-50000LL), MakeNZCV(0b0000));
  EXPECT_EQ(res3, static_cast<uint64_t>(-50000LL + (10LL << 12)));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Adds32_ShiftedImm) {
  constexpr auto adds_32_shifted_imm =
      ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG("adds %w0, %w2, #10, lsl #12");

  // 20 + (10 << 12) = 40980. No flags (0b0000).
  auto [res1, flags1] = adds_32_shifted_imm(20U, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res1), 20U + (10U << 12));
  EXPECT_EQ(flags1, MakeNZCV(0b0000));

  // -(10 << 12) + (10 << 12) = 0. Z=1, C=1 (0b0110).
  auto [res2, flags2] = adds_32_shifted_imm(static_cast<uint32_t>(-(10 << 12)), MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res2), 0U);
  EXPECT_EQ(flags2, MakeNZCV(0b0110));

  // -50000 + (10 << 12) = -9040. N=1 (0b1000).
  auto [res3, flags3] = adds_32_shifted_imm(static_cast<uint32_t>(-50000), MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res3), static_cast<uint32_t>(-50000 + (10 << 12)));
  EXPECT_EQ(flags3, MakeNZCV(0b1000));
}

}  // namespace
