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
#include <cstring>

#include "utility.h"

namespace {

// --- ORR (vector, immediate) Tests ---

auto Orr_2s_imm_55_lsl0 = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.2s, #0x55, LSL #0");
auto Orr_4s_imm_aa_lsl8 = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.4s, #0xaa, LSL #8");
auto Orr_8h_imm_55_lsl8 = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.8h, #0x55, LSL #8");

TEST(Arm64InsnTest, Orr_Vector2S_Immediate) {
  __uint128_t arg = MakeU32x4(0x1234'5678U, 0x9abc'def0U, 0, 0);
  __uint128_t expected = MakeU32x4(0x1234'567dU, 0x9abc'def5U, 0, 0);
  EXPECT_EQ(Orr_2s_imm_55_lsl0(arg), expected);
}

TEST(Arm64InsnTest, Orr_Vector4S_Immediate) {
  __uint128_t arg = MakeU32x4(0x1234'5678U, 0x9abc'def0U, 0x0000'0000U, 0xffff'ffffU);
  __uint128_t expected = MakeU32x4(0x1234'fe78U, 0x9abc'fef0U, 0x0000'aa00U, 0xffff'ffffU);
  EXPECT_EQ(Orr_4s_imm_aa_lsl8(arg), expected);
}

TEST(Arm64InsnTest, Orr_Vector8H_Immediate) {
  __uint128_t arg = Simd128{.s16_x8 = {0x1234,
                                       0x5678,
                                       static_cast<int16_t>(0x9abc),
                                       static_cast<int16_t>(0xdef0),
                                       0x0000,
                                       static_cast<int16_t>(0xffff),
                                       static_cast<int16_t>(0xaaaa),
                                       0x5555}}
                        .u128;
  __uint128_t expected = Simd128{.s16_x8 = {0x1234 | 0x5500,
                                            0x5678 | 0x5500,
                                            static_cast<int16_t>(0x9abc | 0x5500),
                                            static_cast<int16_t>(0xdef0 | 0x5500),
                                            0x5500,
                                            static_cast<int16_t>(0xffff),
                                            static_cast<int16_t>(0xaaaa | 0x5500),
                                            0x5555 | 0x5500}}
                             .u128;

  EXPECT_EQ(Orr_8h_imm_55_lsl8(arg), expected);
}

TEST(Arm64InsnTest, OrrVector4SImm) {
  __uint128_t initial = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL);
  constexpr auto kOrr = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.4s, #0x12, lsl #8");
  EXPECT_EQ(kOrr(initial), MakeUInt128(0x0000'1200'0000'1200ULL, 0x0000'1200'0000'1200ULL));
}

TEST(Arm64InsnTest, OrrVector8HImm) {
  __uint128_t initial = MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL);
  constexpr auto kOrr = ASM_INSN_WRAP_FUNC_W_RES_0_ARG("orr %0.8h, #0x12, lsl #8");
  EXPECT_EQ(kOrr(initial), MakeUInt128(0x1200'1200'1200'1200ULL, 0x1200'1200'1200'1200ULL));
}

}  // namespace
