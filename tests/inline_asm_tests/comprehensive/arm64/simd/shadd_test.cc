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

// --- SHADD (Signed Halving Add) Tests ---

constexpr auto Shadd_8b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.8b, %1.8b, %2.8b");
constexpr auto Shadd_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.16b, %1.16b, %2.16b");

constexpr auto Shadd_4h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.4h, %1.4h, %2.4h");
constexpr auto Shadd_8h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.8h, %1.8h, %2.8h");

constexpr auto Shadd_2s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.2s, %1.2s, %2.2s");
constexpr auto Shadd_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("shadd %0.4s, %1.4s, %2.4s");

TEST(Arm64InsnTest, Shadd_Vector8B_16B) {
  __uint128_t vn = Simd128{.s8_x16 = {3, -3, 3, -3, 3, -3, 10, -10, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;
  __uint128_t vm = Simd128{.s8_x16 = {4, -4, -4, 4, 5, -5, 20, -20, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;

  // 8B
  {
    __uint128_t expected =
        Simd128{.s8_x16 = {3, -4, -1, 0, 4, -4, 15, -15, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;
    EXPECT_EQ(Shadd_8b(vn, vm), expected);
  }

  // 16B
  {
    __uint128_t expected =
        Simd128{.s8_x16 = {3, -4, -1, 0, 4, -4, 15, -15, 0, 0, 0, 0, 0, 0, 0, 0}}.u128;
    EXPECT_EQ(Shadd_16b(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Shadd_Vector4H_8H) {
  __uint128_t vn = Simd128{.s16_x8 = {300, -300, 300, -300, 300, -300, 1000, -1000}}.u128;
  __uint128_t vm = Simd128{.s16_x8 = {400, -400, -400, 400, 500, -500, 2000, -2000}}.u128;

  // 4H
  {
    __uint128_t expected = Simd128{.s16_x8 = {350, -350, -50, 50, 0, 0, 0, 0}}.u128;
    EXPECT_EQ(Shadd_4h(vn, vm), expected);
  }

  // 8H
  {
    __uint128_t expected = Simd128{.s16_x8 = {350, -350, -50, 50, 400, -400, 1500, -1500}}.u128;
    EXPECT_EQ(Shadd_8h(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Shadd_Vector2S_4S) {
  __uint128_t vn = MakeU32x4(30000, -30000, 30000, -30000);
  __uint128_t vm = MakeU32x4(40000, -40000, -40000, 40000);

  // 2S
  {
    __uint128_t expected = MakeU32x4(35000, static_cast<uint32_t>(-35000), 0, 0);
    EXPECT_EQ(Shadd_2s(vn, vm), expected);
  }

  // 4S
  {
    __uint128_t expected =
        MakeU32x4(35000, static_cast<uint32_t>(-35000), static_cast<uint32_t>(-5000), 5000);
    EXPECT_EQ(Shadd_4s(vn, vm), expected);
  }
}

}  // namespace
