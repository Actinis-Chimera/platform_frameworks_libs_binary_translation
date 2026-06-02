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

// --- AESE (AES single round encryption) Tests ---

constexpr auto Aese16b = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("aese %0.16b, %1.16b");

TEST(Arm64InsnTest, Aese16b_Legacy) {
  // Legacy test case from main_arm64.cc
  __uint128_t state = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  __uint128_t key = MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0xeeee'ffff'0000'9999ULL);
  EXPECT_EQ(Aese16b(key, state), MakeUInt128(0x16ea'82ee'eaf5'eeeeULL, 0xf5ea'eeee'ea16'ee82ULL));
}

TEST(Arm64InsnTest, Aese16b_AllZeros) {
  __uint128_t state = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t key = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL);
  EXPECT_EQ(Aese16b(key, state), MakeUInt128(0x6363'6363'6363'6363ULL, 0x6363'6363'6363'6363ULL));
}

TEST(Arm64InsnTest, Aese16b_AllOnes) {
  __uint128_t state = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL);
  __uint128_t key = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL);
  EXPECT_EQ(Aese16b(key, state), MakeUInt128(0x6363'6363'6363'6363ULL, 0x6363'6363'6363'6363ULL));
}

TEST(Arm64InsnTest, Aese16b_Randomish1) {
  __uint128_t state = MakeUInt128(0x8899'aabb'ccdd'eeffULL, 0x0011'2233'4455'6677ULL);
  __uint128_t key = MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL);
  EXPECT_EQ(Aese16b(key, state), MakeUInt128(0x1616'1616'1616'1616ULL, 0x1616'1616'1616'1616ULL));
}

TEST(Arm64InsnTest, Aese16b_Randomish2) {
  __uint128_t state = MakeUInt128(0x0fed'cba9'8765'4321ULL, 0x1234'5678'9abc'def0ULL);
  __uint128_t key = MakeUInt128(0x5a5a'5a5a'5a5a'5a5aULL, 0xa5a5'a5a5'a5a5'a5a5ULL);
  EXPECT_EQ(Aese16b(key, state), MakeUInt128(0xc181'210d'a9d4'8121ULL, 0x75a9'd4c1'fc75'0dfcULL));
}

}  // namespace
