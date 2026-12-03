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

constexpr auto kEon64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eon %x0, %x1, %x2");
constexpr auto kEon64LslBy4 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eon %x0, %x1, %x2, lsl #4");

constexpr auto kEon32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eon %w0, %w1, %w2");
constexpr auto kEon32LslBy4 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("eon %w0, %w1, %w2, lsl #4");

TEST(Arm64InsnTest, Eon64_Register) {
  // 0 ^ ~0 = -1.
  EXPECT_EQ(kEon64(0ULL, 0ULL), 0xffff'ffff'ffff'ffffULL);

  // -1 ^ ~0 = 0.
  EXPECT_EQ(kEon64(0xffff'ffff'ffff'ffffULL, 0ULL), 0ULL);

  // X ^ ~X = -1.
  EXPECT_EQ(kEon64(0x1234'5678'9abc'def0ULL, 0x1234'5678'9abc'def0ULL), 0xffff'ffff'ffff'ffffULL);

  // X ^ ~(~X) = 0.
  EXPECT_EQ(kEon64(0xf0f0'f0f0'f0f0'f0f0ULL, 0x0f0f'0f0f'0f0f'0f0fULL), 0ULL);
}

TEST(Arm64InsnTest, Eon64_ShiftedRegister) {
  // 0 ^ ~(1 << 4) = ~16.
  EXPECT_EQ(kEon64LslBy4(0ULL, 1ULL), 0xffff'ffff'ffff'ffefULL);
}

TEST(Arm64InsnTest, Eon32_Register) {
  // 0 ^ ~0 = -1.
  EXPECT_EQ(kEon32(0U, 0U), 0xffff'ffffU);

  // -1 ^ ~0 = 0.
  EXPECT_EQ(kEon32(0xffff'ffffU, 0U), 0U);

  // X ^ ~X = -1.
  EXPECT_EQ(kEon32(0x1234'5678U, 0x1234'5678U), 0xffff'ffffU);

  // X ^ ~(~X) = 0.
  EXPECT_EQ(kEon32(0xf0f0'f0f0U, 0x0f0f'0f0fU), 0U);
}

TEST(Arm64InsnTest, Eon32_ShiftedRegister) {
  // 0 ^ ~(1 << 4) = ~16.
  EXPECT_EQ(kEon32LslBy4(0U, 1U), 0xffff'ffefU);
}

}  // namespace
