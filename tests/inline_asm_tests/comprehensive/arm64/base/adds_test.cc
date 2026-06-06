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

}  // namespace
