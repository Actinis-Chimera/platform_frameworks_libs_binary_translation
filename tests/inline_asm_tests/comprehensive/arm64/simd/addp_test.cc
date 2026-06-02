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

// --- ADDP (Add Pairwise) Tests ---

constexpr auto Addp_8b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.8b, %1.8b, %2.8b");
constexpr auto Addp_16b = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.16b, %1.16b, %2.16b");

constexpr auto Addp_4h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.4h, %1.4h, %2.4h");
constexpr auto Addp_8h = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.8h, %1.8h, %2.8h");

constexpr auto Addp_2s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.2s, %1.2s, %2.2s");
constexpr auto Addp_4s = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.4s, %1.4s, %2.4s");

constexpr auto Addp_2d = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("addp %0.2d, %1.2d, %2.2d");

constexpr auto Addp_scalar = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("addp %d0, %1.2d");

TEST(Arm64InsnTest, Addp_Vector8B_16B) {
  uint8_t vn_bytes[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  uint8_t vm_bytes[16] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};

  __uint128_t vn, vm;
  std::memcpy(&vn, vn_bytes, 16);
  std::memcpy(&vm, vm_bytes, 16);

  // 8B
  {
    uint8_t expected_bytes[16] = {3, 7, 11, 15, 21, 25, 29, 33, 0, 0, 0, 0, 0, 0, 0, 0};
    __uint128_t expected;
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Addp_8b(vn, vm), expected);
  }

  // 16B
  {
    uint8_t expected_bytes[16] = {3, 7, 11, 15, 19, 23, 27, 31, 21, 25, 29, 33, 37, 41, 45, 49};
    __uint128_t expected;
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Addp_16b(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Addp_Vector4H_8H) {
  __uint128_t vn = MakeUInt128(0x0004'0003'0002'0001ULL, 0x0008'0007'0006'0005ULL);
  __uint128_t vm = MakeUInt128(0x0028'001e'0014'000aULL,
                               0x0050'0046'003c'0032ULL);  // 10, 20, 30, 40, 50, 60, 70, 80

  // 4H
  {
    __uint128_t expected = MakeUInt128(0x0046'001e'0007'0003ULL, 0ULL);  // 3, 7, 30, 70
    EXPECT_EQ(Addp_4h(vn, vm), expected);
  }

  // 8H
  {
    __uint128_t expected = MakeUInt128(0x000f'000b'0007'0003ULL,
                                       0x0096'006e'0046'001eULL);  // 3, 7, 11, 15, 30, 70, 110, 150
    EXPECT_EQ(Addp_8h(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Addp_Vector2S_4S) {
  __uint128_t vn = MakeU32x4(1, 2, 3, 4);
  __uint128_t vm = MakeU32x4(10, 20, 30, 40);

  // 2S
  {
    __uint128_t expected = MakeU32x4(3, 30, 0, 0);
    EXPECT_EQ(Addp_2s(vn, vm), expected);
  }

  // 4S
  {
    __uint128_t expected = MakeU32x4(3, 7, 30, 70);
    EXPECT_EQ(Addp_4s(vn, vm), expected);
  }
}

TEST(Arm64InsnTest, Addp_Vector2D) {
  __uint128_t vn = MakeUInt128(1, 2);
  __uint128_t vm = MakeUInt128(10, 20);
  __uint128_t expected = MakeUInt128(3, 30);
  EXPECT_EQ(Addp_2d(vn, vm), expected);
}

TEST(Arm64InsnTest, Addp_Scalar) {
  __uint128_t arg = MakeUInt128(1, 2);
  __uint128_t expected = MakeUInt128(3, 0);
  EXPECT_EQ(Addp_scalar(arg), expected);
}

}  // namespace
