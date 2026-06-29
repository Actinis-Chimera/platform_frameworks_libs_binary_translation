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

// --- CLS (Count Leading Sign bits) Tests ---

constexpr auto Cls64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("cls %x0, %x1");
constexpr auto Cls32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("cls %w0, %w1");

TEST(Arm64InsnTest, Cls64) {
  EXPECT_EQ(Cls64(0x0000'0000'0000'0000ULL), 63ULL);
  EXPECT_EQ(Cls64(0xffff'ffff'ffff'ffffULL), 63ULL);
  EXPECT_EQ(Cls64(0x0000'0000'0000'0001ULL), 62ULL);
  EXPECT_EQ(Cls64(0xffff'ffff'ffff'fffeULL), 62ULL);
  EXPECT_EQ(Cls64(0x7fff'ffff'ffff'ffffULL), 0ULL);
  EXPECT_EQ(Cls64(0x8000'0000'0000'0000ULL), 0ULL);
  EXPECT_EQ(Cls64(0x3fff'ffff'ffff'ffffULL), 1ULL);
  EXPECT_EQ(Cls64(0xc000'0000'0000'0000ULL), 1ULL);
  EXPECT_EQ(Cls64(0x0000'0001'0000'0000ULL), 30ULL);
}

TEST(Arm64InsnTest, Cls32) {
  EXPECT_EQ(Cls32(0x0000'0000U), 31ULL);
  EXPECT_EQ(Cls32(0xffff'ffffU), 31ULL);
  EXPECT_EQ(Cls32(0x0000'0001U), 30ULL);
  EXPECT_EQ(Cls32(0xffff'fffeU), 30ULL);
  EXPECT_EQ(Cls32(0x7fff'ffffU), 0ULL);
  EXPECT_EQ(Cls32(0x8000'0000U), 0ULL);
  EXPECT_EQ(Cls32(0x3fff'ffffU), 1ULL);
  EXPECT_EQ(Cls32(0xc000'0000U), 1ULL);
  EXPECT_EQ(Cls32(0x0001'0000U), 14ULL);
}

// --- CLZ (Count Leading Zeros) Tests ---

constexpr auto Clz64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("clz %x0, %x1");
constexpr auto Clz32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("clz %w0, %w1");

TEST(Arm64InsnTest, Clz64) {
  EXPECT_EQ(Clz64(0x0000'0000'0000'0000ULL), 64ULL);
  EXPECT_EQ(Clz64(0x0000'0000'0000'0001ULL), 63ULL);
  EXPECT_EQ(Clz64(0x8000'0000'0000'0000ULL), 0ULL);
  EXPECT_EQ(Clz64(0xffff'ffff'ffff'ffffULL), 0ULL);
  EXPECT_EQ(Clz64(0x0000'0001'0000'0000ULL), 31ULL);
  EXPECT_EQ(Clz64(0x0080'0000'0000'0000ULL), 8ULL);
}

TEST(Arm64InsnTest, Clz32) {
  EXPECT_EQ(Clz32(0x0000'0000U), 32ULL);
  EXPECT_EQ(Clz32(0x0000'0001U), 31ULL);
  EXPECT_EQ(Clz32(0x8000'0000U), 0ULL);
  EXPECT_EQ(Clz32(0xffff'ffffU), 0ULL);
  EXPECT_EQ(Clz32(0x0001'0000U), 15ULL);
  EXPECT_EQ(Clz32(0x0080'0000U), 8ULL);
}

}  // namespace
