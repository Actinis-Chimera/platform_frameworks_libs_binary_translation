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

// --- AESD (AES single round decryption) Tests ---

constexpr auto kAesd16b = ASM_INSN_WRAP_FUNC_W_RES_W0_ARG("aesd %0.16b, %1.16b");

TEST(Arm64InsnTest, Aesd16b) {
  __uint128_t state = MakeUInt128(0x16ea'82ee'eaf5'eeeeULL, 0xf5ea'eeee'ea16'ee82ULL);
  __uint128_t key = MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0xeeee'ffff'0000'9999ULL);
  state ^= key;
  EXPECT_EQ(kAesd16b(key, state) ^ key,
            MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
}

TEST(Arm64InsnTest, Aesd16b_AllZeros) {
  EXPECT_EQ(kAesd16b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL),
                     MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x5252'5252'5252'5252ULL, 0x5252'5252'5252'5252ULL));
}

TEST(Arm64InsnTest, Aesd16b_AllOnes) {
  EXPECT_EQ(kAesd16b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL),
                     MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x5252'5252'5252'5252ULL, 0x5252'5252'5252'5252ULL));
}

TEST(Arm64InsnTest, Aesd16b_Randomish1) {
  EXPECT_EQ(kAesd16b(MakeUInt128(0x7766'5544'3322'1100ULL, 0xffee'ddcc'bbaa'9988ULL),
                     MakeUInt128(0x8899'aabb'ccdd'eeffULL, 0x0011'2233'4455'6677ULL)),
            MakeUInt128(0x7d7d'7d7d'7d7d'7d7dULL, 0x7d7d'7d7d'7d7d'7d7dULL));
}

TEST(Arm64InsnTest, Aesd16b_Randomish2) {
  EXPECT_EQ(kAesd16b(MakeUInt128(0x5a5a'5a5a'5a5a'5a5aULL, 0xa5a5'a5a5'a5a5'a5a5ULL),
                     MakeUInt128(0x0fed'cba9'8765'4321ULL, 0x1234'5678'9abc'def0ULL)),
            MakeUInt128(0x25ac'8e7e'ed8e'7e03ULL, 0xc920'03c9'2025'acedULL));
}

// --- DecodeCryptoAES: case 0b00101 (kAesd) ---
TEST(Arm64InsnTest, AesdOpcodeCase) {
  __uint128_t data = MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfe43'2109'8765'4321ULL);
  __uint128_t key = MakeUInt128(0x0f0e'0d0c'0b0a'0908ULL, 0x0706'0504'0302'0100ULL);
  __uint128_t res = kAesd16b(key, data);
  EXPECT_NE(res, 0U);
}

}  // namespace
