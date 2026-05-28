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

// --- DUP (element) Tests ---

constexpr auto Dup8b_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8b, %1.b[0]");
constexpr auto Dup8b_idx7 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8b, %1.b[7]");
constexpr auto Dup8b_idx15 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8b, %1.b[15]");

constexpr auto Dup16b_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.16b, %1.b[0]");
constexpr auto Dup16b_idx15 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.16b, %1.b[15]");

constexpr auto Dup4h_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4h, %1.h[0]");
constexpr auto Dup4h_idx7 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4h, %1.h[7]");

constexpr auto Dup8h_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8h, %1.h[0]");
constexpr auto Dup8h_idx7 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.8h, %1.h[7]");

constexpr auto Dup2s_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.2s, %1.s[0]");
constexpr auto Dup2s_idx3 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.2s, %1.s[3]");

constexpr auto Dup4s_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4s, %1.s[0]");
constexpr auto Dup4s_idx3 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.4s, %1.s[3]");

constexpr auto Dup2d_idx0 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.2d, %1.d[0]");
constexpr auto Dup2d_idx1 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("dup %0.2d, %1.d[1]");

TEST(Arm64InsnTest, DupElement_DistinctBytes) {
  __uint128_t arg = MakeUInt128(0x0706'0504'0302'0100ULL, 0x0f0e'0d0c'0b0a'0908ULL);

  // 8b
  EXPECT_EQ(Dup8b_idx0(arg), MakeUInt128(0x0000'0000'0000'0000ULL, 0ULL));
  EXPECT_EQ(Dup8b_idx7(arg), MakeUInt128(0x0707'0707'0707'0707ULL, 0ULL));
  EXPECT_EQ(Dup8b_idx15(arg), MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0ULL));

  // 16b
  EXPECT_EQ(Dup16b_idx0(arg), MakeUInt128(0ULL, 0ULL));
  EXPECT_EQ(Dup16b_idx15(arg), MakeUInt128(0x0f0f'0f0f'0f0f'0f0fULL, 0x0f0f'0f0f'0f0f'0f0fULL));

  // 4h
  EXPECT_EQ(Dup4h_idx0(arg), MakeUInt128(0x0100'0100'0100'0100ULL, 0ULL));
  EXPECT_EQ(Dup4h_idx7(arg), MakeUInt128(0x0f0e'0f0e'0f0e'0f0eULL, 0ULL));

  // 8h
  EXPECT_EQ(Dup8h_idx0(arg), MakeUInt128(0x0100'0100'0100'0100ULL, 0x0100'0100'0100'0100ULL));
  EXPECT_EQ(Dup8h_idx7(arg), MakeUInt128(0x0f0e'0f0e'0f0e'0f0eULL, 0x0f0e'0f0e'0f0e'0f0eULL));

  // 2s
  EXPECT_EQ(Dup2s_idx0(arg), MakeUInt128(0x0302'0100'0302'0100ULL, 0ULL));
  EXPECT_EQ(Dup2s_idx3(arg), MakeUInt128(0x0f0e'0d0c'0f0e'0d0cULL, 0ULL));

  // 4s
  EXPECT_EQ(Dup4s_idx0(arg), MakeUInt128(0x0302'0100'0302'0100ULL, 0x0302'0100'0302'0100ULL));
  EXPECT_EQ(Dup4s_idx3(arg), MakeUInt128(0x0f0e'0d0c'0f0e'0d0cULL, 0x0f0e'0d0c'0f0e'0d0cULL));

  // 2d
  EXPECT_EQ(Dup2d_idx0(arg), MakeUInt128(0x0706'0504'0302'0100ULL, 0x0706'0504'0302'0100ULL));
  EXPECT_EQ(Dup2d_idx1(arg), MakeUInt128(0x0f0e'0d0c'0b0a'0908ULL, 0x0f0e'0d0c'0b0a'0908ULL));
}

TEST(Arm64InsnTest, DupElement_AllOnes) {
  __uint128_t arg = MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL);
  EXPECT_EQ(Dup16b_idx0(arg), arg);
  EXPECT_EQ(Dup8h_idx7(arg), arg);
  EXPECT_EQ(Dup4s_idx3(arg), arg);
  EXPECT_EQ(Dup2d_idx1(arg), arg);
}

}  // namespace
