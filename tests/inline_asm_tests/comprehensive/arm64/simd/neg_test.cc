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

// --- NEG (Negate) Tests ---

constexpr auto Neg8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.8b, %1.8b");
constexpr auto Neg16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.16b, %1.16b");
constexpr auto Neg4h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.4h, %1.4h");
constexpr auto Neg8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.8h, %1.8h");
constexpr auto Neg2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.2s, %1.2s");
constexpr auto Neg4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.4s, %1.4s");
constexpr auto Neg2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("neg %0.2d, %1.2d");

TEST(Arm64InsnTest, Neg8b) {
  // 8B: input bytes: 00, 01, ff (-1), 7f (127), 81 (-127), 80 (-128), ce (-50), 32 (50)
  // expected: 00, ff (-1), 01 (1), 81 (-127), 7f (127), 80 (-128), 32 (50), ce (-50)
  EXPECT_EQ(Neg8b(MakeUInt128(0x32ce'8081'7fff'0100ULL, 0ULL)),
            MakeUInt128(0xce32'807f'8101'ff00ULL, 0ULL));
}

TEST(Arm64InsnTest, Neg16b) {
  EXPECT_EQ(Neg16b(MakeUInt128(0x32ce'8081'7fff'0100ULL, 0x32ce'8081'7fff'0100ULL)),
            MakeUInt128(0xce32'807f'8101'ff00ULL, 0xce32'807f'8101'ff00ULL));
}

TEST(Arm64InsnTest, Neg4h) {
  // 4H: input halfwords: 0000 (0), ffff (-1), 8000 (-32768), 7fff (32767)
  // expected: 0000 (0), 0001 (1), 8000 (-32768), 8001 (-32767)
  EXPECT_EQ(Neg4h(MakeUInt128(0x7fff'8000'ffff'0000ULL, 0ULL)),
            MakeUInt128(0x8001'8000'0001'0000ULL, 0ULL));
}

TEST(Arm64InsnTest, Neg8h) {
  EXPECT_EQ(Neg8h(MakeUInt128(0x7fff'8000'ffff'0000ULL, 0x7fff'8000'ffff'0000ULL)),
            MakeUInt128(0x8001'8000'0001'0000ULL, 0x8001'8000'0001'0000ULL));
}

TEST(Arm64InsnTest, Neg2s) {
  // 2S: input words: ffffff9c (-100), 80000000 (min int32)
  // expected: 00000064 (100), 80000000 (min int32)
  EXPECT_EQ(Neg2s(MakeUInt128(0x8000'0000'ffff'ff9cULL, 0ULL)),
            MakeUInt128(0x8000'0000'0000'0064ULL, 0ULL));
}

TEST(Arm64InsnTest, Neg4s) {
  EXPECT_EQ(Neg4s(MakeUInt128(0x8000'0000'ffff'ff9cULL, 0x8000'0000'ffff'ff9cULL)),
            MakeUInt128(0x8000'0000'0000'0064ULL, 0x8000'0000'0000'0064ULL));
}

TEST(Arm64InsnTest, Neg2d) {
  // 2D: input doublewords: ffffffffffffffa6 (-90), 8000000000000000 (min int64)
  // expected: 000000000000005a (90), 8000000000000000 (min int64)
  EXPECT_EQ(Neg2d(MakeUInt128(0xffff'ffff'ffff'ffa6ULL, 0x8000'0000'0000'0000ULL)),
            MakeUInt128(0x0000'0000'0000'005aULL, 0x8000'0000'0000'0000ULL));
}

}  // namespace
