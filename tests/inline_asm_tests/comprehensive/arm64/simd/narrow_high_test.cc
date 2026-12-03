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

// --- RADDHN2 (Rounding Add Narrow High) Tests ---

TEST(Arm64InsnTest, Raddhn2_16b) {
  __uint128_t arg1 = MakeUInt128(0x0010'00ff'fffe'0001ULL, 0x7fff'8000'1000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x0020'0001'0001'0002ULL, 0x0001'0001'7000'0100ULL);
  __uint128_t prior = MakeUInt128(0x0807'0605'0403'0201ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (8 to 15) calculated via rounding formula:
  // Lane 8:  round(0x0000 + 0x0100) = (0x0100 + 0x80) >> 8 = 0x01
  // Lane 9:  round(0x1000 + 0x7000) = (0x8000 + 0x80) >> 8 = 0x80
  // Lane 10: round(0x8000 + 0x0001) = (0x8001 + 0x80) >> 8 = 0x80
  // Lane 11: round(0x7fff + 0x0001) = (0x8000 + 0x80) >> 8 = 0x80
  // Lane 12: round(0x0001 + 0x0002) = (0x0003 + 0x80) >> 8 = 0x00
  // Lane 13: round(0xfffe + 0x0001) = (0xffff + 0x80) >> 8 = 0x00 (truncated)
  // Lane 14: round(0x00ff + 0x0001) = (0x0100 + 0x80) >> 8 = 0x01
  // Lane 15: round(0x0010 + 0x0020) = (0x0030 + 0x80) >> 8 = 0x00
  // Expected high 64-bit: 0x8080'8001'0001'0000ULL
  __uint128_t expected = MakeUInt128(0x0807'0605'0403'0201ULL, 0x8080'8001'0001'0000ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("raddhn2 %0.16b, %1.8h, %2.8h")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, Raddhn2_8h) {
  __uint128_t arg1 = MakeU32x4(0x0000'0000U, 0x1000'0000U, 0x8000'0000U, 0x7fff'ffffU);
  __uint128_t arg2 = MakeU32x4(0x0000'8000U, 0x7000'0000U, 0x0000'0001U, 0x0000'0001U);
  __uint128_t prior = MakeUInt128(0x0004'0003'0002'0001ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (4 to 7) 16-bit elements:
  // Lane 4: round(0x0000'0000 + 0x0000'8000) = (0x8000 + 0x8000) >> 16 = 0x01
  // Lane 5: round(0x1000'0000 + 0x7000'0000) = (0x8000'0000 + 0x8000) >> 16 = 0x8000
  // Lane 6: round(0x8000'0000 + 0x0000'0001) = (0x8000'0001 + 0x8000) >> 16 = 0x8000
  // Lane 7: round(0x7fff'ffff + 0x0000'0001) = (0x8000'0000 + 0x8000) >> 16 = 0x8000
  // Expected high 64-bit: 0x8000'8000'8000'0001ULL
  __uint128_t expected = MakeUInt128(0x0004'0003'0002'0001ULL, 0x8000'8000'8000'0001ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("raddhn2 %0.8h, %1.4s, %2.4s")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, Raddhn2_4s) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x8000'0000'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'8000'0000ULL, 0x0000'0000'0000'0001ULL);
  __uint128_t prior = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (2 to 3) 32-bit elements:
  // Lane 2: round(0x0ULL + 0x0000'0000'8000'0000ULL) = (0x8000'0000 + 0x8000'0000) >> 32 = 0x01
  // Lane 3: round(0x8000'0000'0000'0000ULL + 0x1ULL) = (0x8000'0000'0000'0001ULL + 0x8000'0000ULL)
  // >> 32 = 0x8000'0000U Expected high 64-bit: 0x8000'0000'0000'0001ULL
  __uint128_t expected = MakeUInt128(0x0000'0002'0000'0001ULL, 0x8000'0000'0000'0001ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("raddhn2 %0.4s, %1.2d, %2.2d")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

// --- RSUBHN2 (Rounding Subtract Narrow High) Tests ---

TEST(Arm64InsnTest, Rsubhn2_16b) {
  __uint128_t arg1 = MakeUInt128(0x0010'00ff'fffe'0001ULL, 0x7fff'8000'1000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'00ff'ffff'0000ULL, 0x0000'0001'9000'0100ULL);
  __uint128_t prior = MakeUInt128(0x0807'0605'0403'0201ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (8 to 15) calculated via rounding subtract formula:
  // Lane 8:  round(0x0000 - 0x0100) = (-0x0100 + 0x80) >> 8 = -1 (0xff)
  // Lane 9:  round(0x1000 - 0x9000) = (-0x8000 + 0x80) >> 8 = -0x80 (0x80)
  // Lane 10: round(0x8000 - 0x0001) = (0x7fff + 0x80) >> 8 = 0x80
  // Lane 11: round(0x7fff - 0x0000) = (0x7fff + 0x80) >> 8 = 0x80
  // Lane 12: round(0x0001 - 0x0000) = (0x0001 + 0x80) >> 8 = 0x00
  // Lane 13: round(0xfffe - 0xffff) = (-1 + 0x80) >> 8 = 0x00
  // Lane 14: round(0x00ff - 0x00ff) = (0 + 0x80) >> 8 = 0x00
  // Lane 15: round(0x0010 - 0x0000) = (0x0010 + 0x80) >> 8 = 0x00
  // Expected high 64-bit: 0x8080'80ff'0000'0000ULL
  __uint128_t expected = MakeUInt128(0x0807'0605'0403'0201ULL, 0x8080'80ff'0000'0000ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("rsubhn2 %0.16b, %1.8h, %2.8h")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, Rsubhn2_8h) {
  __uint128_t arg1 = MakeU32x4(0x0000'0000U, 0x1000'0000U, 0x8000'0000U, 0x7fff'ffffU);
  __uint128_t arg2 = MakeU32x4(0x0000'8000U, 0x9000'0000U, 0x0000'0001U, 0x0000'0000U);
  __uint128_t prior = MakeUInt128(0x0004'0003'0002'0001ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (4 to 7) 16-bit elements:
  // Lane 4: round(0x0000'0000 - 0x0000'8000) = (-0x8000 + 0x8000) >> 16 = 0x00
  // Lane 5: round(0x1000'0000 - 0x9000'0000) = (-0x8000'0000 + 0x8000) >> 16 = 0x8000 (truncated)
  // Lane 6: round(0x8000'0000 - 0x0000'0001) = (0x7fff'ffff + 0x8000) >> 16 = 0x8000
  // Lane 7: round(0x7fff'ffff - 0x0000'0000) = (0x7fff'ffff + 0x8000) >> 16 = 0x8000
  // Expected high 64-bit: 0x8000'8000'8000'0000ULL
  __uint128_t expected = MakeUInt128(0x0004'0003'0002'0001ULL, 0x8000'8000'8000'0000ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("rsubhn2 %0.8h, %1.4s, %2.4s")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, Rsubhn2_4s) {
  __uint128_t arg1 = MakeUInt128(0x0000'0000'0000'0000ULL, 0x8000'0000'0000'0000ULL);
  __uint128_t arg2 = MakeUInt128(0x0000'0000'8000'0000ULL, 0x0000'0000'0000'0000ULL);
  __uint128_t prior = MakeUInt128(0x0000'0002'0000'0001ULL, 0x0000'0000'0000'0000ULL);

  // Expected high-half lanes (2 to 3) 32-bit elements:
  // Lane 2: round(0x0ULL - 0x0000'0000'8000'0000ULL) = (-0x8000'0000LL + 0x8000'0000LL) >> 32 =
  // 0x00 Lane 3: round(0x8000'0000'0000'0000ULL - 0x0ULL) = (0x8000'0000'0000'0000ULL +
  // 0x8000'0000LL) >> 32 = 0x8000'0000U Expected high 64-bit: 0x8000'0000'0000'0000ULL
  __uint128_t expected = MakeUInt128(0x0000'0002'0000'0001ULL, 0x8000'0000'0000'0000ULL);

  __uint128_t res =
      ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG("rsubhn2 %0.4s, %1.2d, %2.2d")(arg1, arg2, prior);
  EXPECT_EQ(res, expected);
}

}  // namespace
