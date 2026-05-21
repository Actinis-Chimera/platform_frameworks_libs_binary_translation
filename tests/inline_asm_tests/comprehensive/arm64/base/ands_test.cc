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

constexpr auto Ands64 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("ands %x0, %x2, %x3");
constexpr auto Ands32 = ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG("ands %w0, %w2, %w3");

TEST(Arm64InsnTest, Ands64_NoFlags) {
  // ands(3, 1) -> 1. Should clear C and V if they were set.
  auto [res, nzcv_out] = Ands64(3, 1, MakeNZCV(0b0011));
  EXPECT_EQ(res, 1U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ands64_Zero) {
  // ands(2, 1) -> 0. Z=1. Should clear C and V.
  auto [res, nzcv_out] = Ands64(2, 1, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ands64_Negative) {
  // ands(0x8000..., 0x8000...) -> 0x8000... N=1. Should clear C and V.
  auto [res, nzcv_out] =
      Ands64(0x8000'0000'0000'0000ULL, 0x8000'0000'0000'0000ULL, MakeNZCV(0b0011));
  EXPECT_EQ(res, 0x8000'0000'0000'0000ULL);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

TEST(Arm64InsnTest, Ands32_NoFlags) {
  auto [res, nzcv_out] = Ands32(3, 1, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 1U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0000));
}

TEST(Arm64InsnTest, Ands32_Zero) {
  auto [res, nzcv_out] = Ands32(2, 1, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b0100));
}

TEST(Arm64InsnTest, Ands32_Negative) {
  auto [res, nzcv_out] = Ands32(0x8000'0000U, 0x8000'0000U, MakeNZCV(0b0011));
  EXPECT_EQ(static_cast<uint32_t>(res), 0x8000'0000U);
  EXPECT_EQ(nzcv_out, MakeNZCV(0b1000));
}

}  // namespace
