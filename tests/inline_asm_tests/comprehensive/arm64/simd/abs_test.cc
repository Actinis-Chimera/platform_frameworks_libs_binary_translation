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
#include <limits>

#include "utility.h"

namespace {

TEST(Arm64InsnTest, AbsInt8x16) {
  // 16B
  __uint128_t arg = MakeUInt128(0x32ce'8081'7fff'0100ULL, 0x32ce'8081'7fff'0100ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.16b, %1.16b")(arg);
  EXPECT_EQ(res, MakeUInt128(0x3232'807f'7f01'0100ULL, 0x3232'807f'7f01'0100ULL));
}

TEST(Arm64InsnTest, AbsInt16x4) {
  // 4H
  __uint128_t arg = MakeUInt128(0x7fff'8000'ffff'0000ULL, 0ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.4h, %1.4h")(arg);
  EXPECT_EQ(res, MakeUInt128(0x7fff'8000'0001'0000ULL, 0ULL));
}

TEST(Arm64InsnTest, AbsInt16x8) {
  // 8H
  __uint128_t arg = MakeUInt128(0x7fff'8000'ffff'0000ULL, 0x7fff'8000'ffff'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.8h, %1.8h")(arg);
  EXPECT_EQ(res, MakeUInt128(0x7fff'8000'0001'0000ULL, 0x7fff'8000'0001'0000ULL));
}

TEST(Arm64InsnTest, AbsInt32x2) {
  // 2S
  __uint128_t arg = MakeUInt128(0x8000'0000'ffff'fff6ULL, 0ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.2s, %1.2s")(arg);
  EXPECT_EQ(res, MakeUInt128(0x8000'0000'0000'000aULL, 0ULL));
}

TEST(Arm64InsnTest, AbsInt32x4) {
  // 4S
  __uint128_t arg = MakeUInt128(0x8000'0000'ffff'fff6ULL, 0x8000'0000'ffff'fff6ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.4s, %1.4s")(arg);
  EXPECT_EQ(res, MakeUInt128(0x8000'0000'0000'000aULL, 0x8000'0000'0000'000aULL));
}

TEST(Arm64InsnTest, AbsInt64x2) {
  // 2D
  __uint128_t arg = MakeUInt128(0xffff'ffff'ffff'ff9cULL, 0x8000'0000'0000'0000ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("abs %0.2d, %1.2d")(arg);
  EXPECT_EQ(res, MakeUInt128(0x0000'0000'0000'0064ULL, 0x8000'0000'0000'0000ULL));
}

}  // namespace
