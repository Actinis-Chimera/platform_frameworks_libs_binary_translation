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

constexpr auto Adc64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adc %x0, %x2, %x3");
constexpr auto Adc32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adc %w0, %w2, %w3");
constexpr auto Adcs64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adcs %x0, %x2, %x3");
constexpr auto Adcs32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("adcs %w0, %w2, %w3");

TEST(Arm64InsnTest, Adc64_Carry0) {
  auto [res, nzcv_out] = Adc64(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(res, 30U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Adc64_Carry1) {
  auto [res, nzcv_out] = Adc64(10, 20, MakeNZCV(0b0010));
  EXPECT_EQ(res, 31U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Adc64_UnsignedOverflow) {
  auto [res, nzcv_out] = Adc64(0xffff'ffff'ffff'ffffULL, 0, MakeNZCV(0b0010));
  EXPECT_EQ(res, 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Adc32_Carry0) {
  auto [res, nzcv_out] = Adc32(10, 20, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 30U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Adc32_Carry1) {
  auto [res, nzcv_out] = Adc32(10, 20, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 31U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Adc32_UnsignedOverflow) {
  auto [res, nzcv_out] = Adc32(0xffff'ffffU, 0, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0010));
}

TEST(Arm64InsnTest, Adcs64_CarryOut) {
  auto [res, nzcv_out] = Adcs64(0xffff'ffff'ffff'ffffULL, 1, MakeNZCV(0b0000));
  EXPECT_EQ(res, 0U);
  // Z=1, C=1 -> 0b0110
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Adcs64_SignedOverflow) {
  auto [res, nzcv_out] = Adcs64(0x7fff'ffff'ffff'ffffULL, 0, MakeNZCV(0b0010));
  EXPECT_EQ(res, 0x8000'0000'0000'0000ULL);
  // N=1, V=1 -> 0b1001
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1001));
}

TEST(Arm64InsnTest, Adcs32_CarryOut) {
  auto [res, nzcv_out] = Adcs32(0xffff'ffffU, 1, MakeNZCV(0b0000));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  // Z=1, C=1 -> 0b0110
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0110));
}

TEST(Arm64InsnTest, Adcs32_SignedOverflow) {
  auto [res, nzcv_out] = Adcs32(0x7fff'ffffU, 0, MakeNZCV(0b0010));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x8000'0000U);
  // N=1, V=1 -> 0b1001
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1001));
}

}  // namespace
