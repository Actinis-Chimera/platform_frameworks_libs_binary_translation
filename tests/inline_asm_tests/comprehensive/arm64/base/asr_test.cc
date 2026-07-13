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

// --- ASR (Immediate) Tests ---

TEST(Arm64InsnTest, Asr_Imm64) {
  constexpr auto kAsrImm64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("asr %x0, %x1, #4");

  // Shift positive
  EXPECT_EQ(kAsrImm64(0x1230ULL), 0x123ULL);

  // Shift negative (sign extension)
  EXPECT_EQ(kAsrImm64(0xf000'0000'0000'0000ULL), 0xff00'0000'0000'0000ULL);
}

TEST(Arm64InsnTest, Asr_Imm32) {
  constexpr auto kAsrImm32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("asr %w0, %w1, #4");

  // Shift positive
  EXPECT_EQ(static_cast<uint32_t>(kAsrImm32(0x1230U)), 0x123U);

  // Shift negative (sign extension)
  EXPECT_EQ(static_cast<uint32_t>(kAsrImm32(0xf000'0000U)), 0xff00'0000U);
}

// --- ASRV (Variable) Tests ---

TEST(Arm64InsnTest, Asrv_64) {
  constexpr auto kAsrv64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("asrv %x0, %x1, %x2");

  // Positive
  EXPECT_EQ(kAsrv64(0x1230ULL, 4ULL), 0x123ULL);

  // Negative
  EXPECT_EQ(kAsrv64(0xf000'0000'0000'0000ULL, 4ULL), 0xff00'0000'0000'0000ULL);

  // Shift amount modulo 64
  EXPECT_EQ(kAsrv64(0x1230ULL, 68ULL), 0x123ULL);  // 68 % 64 = 4
}

TEST(Arm64InsnTest, Asrv_32) {
  constexpr auto kAsrv32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("asrv %w0, %w1, %w2");

  // Positive
  EXPECT_EQ(static_cast<uint32_t>(kAsrv32(0x1230U, 4U)), 0x123U);

  // Negative
  EXPECT_EQ(static_cast<uint32_t>(kAsrv32(0xf000'0000U, 4U)), 0xff00'0000U);

  // Shift amount modulo 32
  EXPECT_EQ(static_cast<uint32_t>(kAsrv32(0x1230U, 36U)), 0x123U);  // 36 % 32 = 4
}

}  // namespace
