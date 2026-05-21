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

// --- MVN (Bitwise NOT Vector) Tests ---

constexpr auto Mvn8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("mvn %0.8b, %1.8b");
constexpr auto Mvn16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("mvn %0.16b, %1.16b");
TEST(Arm64InsnTest, Mvn8b) {
  __uint128_t arg = MakeUInt128(0x5555'5555'5555'5555ULL, 0xffff'ffff'ffff'ffffULL);
  // Lower 64 bits inverted, upper 64 bits zeroed.
  EXPECT_EQ(Mvn8b(arg), MakeUInt128(0xaaaa'aaaa'aaaa'aaaaULL, 0ULL));
}

TEST(Arm64InsnTest, Mvn16b) {
  __uint128_t arg = MakeUInt128(0x5555'5555'5555'5555ULL, 0x3333'3333'3333'3333ULL);
  EXPECT_EQ(Mvn16b(arg), MakeUInt128(0xaaaa'aaaa'aaaa'aaaaULL, 0xcccc'cccc'cccc'ccccULL));
}

}  // namespace
