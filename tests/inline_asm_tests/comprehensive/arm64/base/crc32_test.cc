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

// --- CRC32 (ISO 3309 polynomial 0x04C11DB7) Wrappers ---
constexpr auto Crc32b = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32b %w0, %w1, %w2");
constexpr auto Crc32h = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32h %w0, %w1, %w2");
constexpr auto Crc32w = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32w %w0, %w1, %w2");
constexpr auto Crc32x = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32x %w0, %w1, %x2");

// --- CRC32C (Castagnoli polynomial 0x1EDC6F41) Wrappers ---
constexpr auto Crc32cb = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32cb %w0, %w1, %w2");
constexpr auto Crc32ch = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32ch %w0, %w1, %w2");
constexpr auto Crc32cw = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32cw %w0, %w1, %w2");
constexpr auto Crc32cx = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("crc32cx %w0, %w1, %x2");

TEST(Arm64InsnTest, Crc32_Zero) {
  EXPECT_EQ(Crc32b(0U, 0U), 0U);
  EXPECT_EQ(Crc32h(0U, 0U), 0U);
  EXPECT_EQ(Crc32w(0U, 0U), 0U);
  EXPECT_EQ(Crc32x(0U, 0ULL), 0U);
}

TEST(Arm64InsnTest, Crc32c_Zero) {
  EXPECT_EQ(Crc32cb(0U, 0U), 0U);
  EXPECT_EQ(Crc32ch(0U, 0U), 0U);
  EXPECT_EQ(Crc32cw(0U, 0U), 0U);
  EXPECT_EQ(Crc32cx(0U, 0ULL), 0U);
}

TEST(Arm64InsnTest, Crc32_Composition) {
  uint32_t init = 0xffff'ffffU;

  // Two bytes vs One halfword.
  uint32_t step_b1 = Crc32b(init, 0x12U);
  uint32_t step_b2 = Crc32b(step_b1, 0x34U);
  EXPECT_EQ(step_b2, Crc32h(init, 0x3412U));

  // Two halfwords vs One word.
  uint32_t step_h1 = Crc32h(init, 0x3412U);
  uint32_t step_h2 = Crc32h(step_h1, 0x7856U);
  EXPECT_EQ(step_h2, Crc32w(init, 0x7856'3412U));

  // Two words vs One doubleword.
  uint32_t step_w1 = Crc32w(init, 0x7856'3412U);
  uint32_t step_w2 = Crc32w(step_w1, 0xfedc'ba98U);
  EXPECT_EQ(step_w2, Crc32x(init, 0xfedc'ba98'7856'3412ULL));
}

TEST(Arm64InsnTest, Crc32c_Composition) {
  uint32_t init = 0xffff'ffffU;

  // Two bytes vs One halfword.
  uint32_t step_b1 = Crc32cb(init, 0x12U);
  uint32_t step_b2 = Crc32cb(step_b1, 0x34U);
  EXPECT_EQ(step_b2, Crc32ch(init, 0x3412U));

  // Two halfwords vs One word.
  uint32_t step_h1 = Crc32ch(init, 0x3412U);
  uint32_t step_h2 = Crc32ch(step_h1, 0x7856U);
  EXPECT_EQ(step_h2, Crc32cw(init, 0x7856'3412U));

  // Two words vs One doubleword.
  uint32_t step_w1 = Crc32cw(init, 0x7856'3412U);
  uint32_t step_w2 = Crc32cw(step_w1, 0xfedc'ba98U);
  EXPECT_EQ(step_w2, Crc32cx(init, 0xfedc'ba98'7856'3412ULL));
}

}  // namespace
