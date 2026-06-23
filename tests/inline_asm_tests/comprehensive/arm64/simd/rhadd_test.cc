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

// SRHADD, URHADD take Vd (dest), Vn, Vm
constexpr auto Srhadd_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srhadd %0.4s, %1.4s, %2.4s");
constexpr auto Urhadd_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urhadd %0.4s, %1.4s, %2.4s");

constexpr auto Srhadd_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("srhadd %0.16b, %1.16b, %2.16b");
constexpr auto Urhadd_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("urhadd %0.16b, %1.16b, %2.16b");

TEST(Arm64InsnTest, Rhadd) {
  // --- 4S Tests ---
  // SRHADD 4S
  EXPECT_EQ(Srhadd_4s(MakeUInt128(0x5555'5555'aaaa'aaa5ULL, 0x3333'3333'cccc'ccccULL),
                      MakeUInt128(0x7777'7777'8888'8888ULL, 0x9999'9999'0000'0000ULL)),
            MakeUInt128(0x6666'6666'9999'9997ULL, 0xe666'6666'e666'6666ULL));

  // URHADD 4S
  EXPECT_EQ(Urhadd_4s(MakeUInt128(0x5555'5555'aaaa'aaa5ULL, 0x3333'3333'cccc'ccccULL),
                      MakeUInt128(0x7777'7777'8888'8888ULL, 0x9999'9999'0000'0000ULL)),
            MakeUInt128(0x6666'6666'9999'9997ULL, 0x6666'6666'6666'6666ULL));

  // --- 16B Tests ---
  // SRHADD 16B
  EXPECT_EQ(Srhadd_16b(MakeUInt128(0x5555'5555'aaaa'aaa5ULL, 0x3333'3333'cccc'ccccULL),
                       MakeUInt128(0x7777'7777'8888'8888ULL, 0x9999'9999'0000'0000ULL)),
            MakeUInt128(0x6666'6666'9999'9997ULL, 0xe6e6'e6e6'e6e6'e6e6ULL));

  // URHADD 16B
  EXPECT_EQ(Urhadd_16b(MakeUInt128(0x5555'5555'aaaa'aaa5ULL, 0x3333'3333'cccc'ccccULL),
                       MakeUInt128(0x7777'7777'8888'8888ULL, 0x9999'9999'0000'0000ULL)),
            MakeUInt128(0x6666'6666'9999'9997ULL, 0x6666'6666'6666'6666ULL));
}

}  // namespace
