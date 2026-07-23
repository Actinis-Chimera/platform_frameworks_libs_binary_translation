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

// --- AESMC (AES mix columns) Tests ---

constexpr auto kAesmc16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("aesmc %0.16b, %1.16b");

TEST(Arm64InsnTest, Aesmc16b) {
  __uint128_t arg = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(kAesmc16b(arg), MakeUInt128(0x7711'4422'dd33'aa44ULL, 0x3355'0066'9277'6d88ULL));
}

TEST(Arm64InsnTest, Aesmc16b_AllZeros) {
  EXPECT_EQ(kAesmc16b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, Aesmc16b_AllOnes) {
  EXPECT_EQ(kAesmc16b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL));
}

TEST(Arm64InsnTest, Aesmc16b_Randomish1) {
  EXPECT_EQ(kAesmc16b(MakeUInt128(0x8899'aabb'ccdd'eeffULL, 0x0011'2233'4455'6677ULL)),
            MakeUInt128(0xeebb'cc99'aaff'88ddULL, 0x6633'4411'2277'0055ULL));
}

TEST(Arm64InsnTest, Aesmc16b_Randomish2) {
  EXPECT_EQ(kAesmc16b(MakeUInt128(0x0fed'cba9'8765'4321ULL, 0x1234'5678'9abc'def0ULL)),
            MakeUInt128(0xd8b2'07ed'503a'8f65ULL, 0xce70'9a2c'46f8'12a4ULL));
}

// --- DecodeCryptoAES: case 0b00110 (kAesmc) ---
TEST(Arm64InsnTest, AesmcOpcodeCase) {
  __uint128_t data = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfe43'2109'8765'4321ULL);
  __uint128_t res = kAesmc16b(data);
  EXPECT_NE(res, 0U);
}

}  // namespace
