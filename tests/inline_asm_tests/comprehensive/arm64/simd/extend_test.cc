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

// --- SXTL2 (Signed Extend Long 2) Tests ---

constexpr auto Sxtl2_8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sxtl2 %0.8h, %1.16b");
constexpr auto Sxtl2_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sxtl2 %0.4s, %1.8h");
constexpr auto Sxtl2_2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("sxtl2 %0.2d, %1.4s");

TEST(Arm64InsnTest, Sxtl2_8h) {
  __uint128_t arg = MakeUInt128(0ULL, 0x807f'ff01'f0f1'0203ULL);
  __uint128_t expected = MakeUInt128(0xfff0'fff1'0002'0003ULL, 0xff80'007f'ffff'0001ULL);
  EXPECT_EQ(Sxtl2_8h(arg), expected);
}

TEST(Arm64InsnTest, Sxtl2_4s) {
  __uint128_t arg = MakeUInt128(0ULL, 0x8000'7fff'f000'0100ULL);
  __uint128_t expected = MakeUInt128(0xffff'f000'0000'0100ULL, 0xffff'8000'0000'7fffULL);
  EXPECT_EQ(Sxtl2_4s(arg), expected);
}

TEST(Arm64InsnTest, Sxtl2_2d) {
  __uint128_t arg = MakeUInt128(0ULL, 0x8000'0000'7fff'ffffULL);
  __uint128_t expected = MakeUInt128(0x0000'0000'7fff'ffffULL, 0xffff'ffff'8000'0000ULL);
  EXPECT_EQ(Sxtl2_2d(arg), expected);
}

// --- UXTL2 (Unsigned Extend Long 2) Tests ---

constexpr auto Uxtl2_8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uxtl2 %0.8h, %1.16b");
constexpr auto Uxtl2_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uxtl2 %0.4s, %1.8h");
constexpr auto Uxtl2_2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("uxtl2 %0.2d, %1.4s");

TEST(Arm64InsnTest, Uxtl2_8h) {
  __uint128_t arg = MakeUInt128(0ULL, 0x807f'ff01'f0f1'0203ULL);
  __uint128_t expected = MakeUInt128(0x00f0'00f1'0002'0003ULL, 0x0080'007f'00ff'0001ULL);
  EXPECT_EQ(Uxtl2_8h(arg), expected);
}

TEST(Arm64InsnTest, Uxtl2_4s) {
  __uint128_t arg = MakeUInt128(0ULL, 0x8000'7fff'f000'0100ULL);
  __uint128_t expected = MakeUInt128(0x0000'f000'0000'0100ULL, 0x0000'8000'0000'7fffULL);
  EXPECT_EQ(Uxtl2_4s(arg), expected);
}

TEST(Arm64InsnTest, Uxtl2_2d) {
  __uint128_t arg = MakeUInt128(0ULL, 0x8000'0000'7fff'ffffULL);
  __uint128_t expected = MakeUInt128(0x0000'0000'7fff'ffffULL, 0x0000'0000'8000'0000ULL);
  EXPECT_EQ(Uxtl2_2d(arg), expected);
}

}  // namespace
