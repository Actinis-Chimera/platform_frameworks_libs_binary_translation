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

// --- REV64 (Reverse elements within 64-bit doublewords) Tests ---

constexpr auto Rev64_8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.8b, %1.8b");
constexpr auto Rev64_16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.16b, %1.16b");

constexpr auto Rev64_4h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.4h, %1.4h");
constexpr auto Rev64_8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.8h, %1.8h");

constexpr auto Rev64_2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.2s, %1.2s");
constexpr auto Rev64_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("rev64 %0.4s, %1.4s");

TEST(Arm64InsnTest, Rev64_Bytes) {
  __uint128_t vn = Simd128{.u8_x16 = {0x00,
                                      0x01,
                                      0x02,
                                      0x03,
                                      0x04,
                                      0x05,
                                      0x06,
                                      0x07,
                                      0x08,
                                      0x09,
                                      0x0a,
                                      0x0b,
                                      0x0c,
                                      0x0d,
                                      0x0e,
                                      0x0f}}
                       .u128;

  // 8B
  {
    __uint128_t expected =
        Simd128{.u8_x16 = {0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x00, 0, 0, 0, 0, 0, 0, 0, 0}}
            .u128;
    EXPECT_EQ(Rev64_8b(vn), expected);
  }

  // 16B
  {
    __uint128_t expected = Simd128{.u8_x16 = {0x07,
                                              0x06,
                                              0x05,
                                              0x04,
                                              0x03,
                                              0x02,
                                              0x01,
                                              0x00,
                                              0x0f,
                                              0x0e,
                                              0x0d,
                                              0x0c,
                                              0x0b,
                                              0x0a,
                                              0x09,
                                              0x08}}
                               .u128;
    EXPECT_EQ(Rev64_16b(vn), expected);
  }
}

TEST(Arm64InsnTest, Rev64_Halfwords) {
  __uint128_t vn = Simd128{.s16_x8 = {0, 1, 2, 3, 4, 5, 6, 7}}.u128;

  // 4H
  {
    __uint128_t expected = Simd128{.s16_x8 = {3, 2, 1, 0, 0, 0, 0, 0}}.u128;
    EXPECT_EQ(Rev64_4h(vn), expected);
  }

  // 8H
  {
    __uint128_t expected = Simd128{.s16_x8 = {3, 2, 1, 0, 7, 6, 5, 4}}.u128;
    EXPECT_EQ(Rev64_8h(vn), expected);
  }
}

TEST(Arm64InsnTest, Rev64_Words) {
  __uint128_t vn = MakeU32x4(0, 1, 2, 3);

  // 2S
  {
    __uint128_t expected = MakeU32x4(1, 0, 0, 0);
    EXPECT_EQ(Rev64_2s(vn), expected);
  }

  // 4S
  {
    __uint128_t expected = MakeU32x4(1, 0, 3, 2);
    EXPECT_EQ(Rev64_4s(vn), expected);
  }
}

}  // namespace
