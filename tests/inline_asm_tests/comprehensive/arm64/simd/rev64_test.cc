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
  uint8_t vn_bytes[16] = {0x00,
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
                          0x0f};
  __uint128_t vn;
  std::memcpy(&vn, vn_bytes, 16);

  // 8B
  {
    uint8_t expected_bytes[16] = {
        0x07, 0x06, 0x05, 0x04, 0x03, 0x02, 0x01, 0x00, 0, 0, 0, 0, 0, 0, 0, 0};
    __uint128_t expected;
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Rev64_8b(vn), expected);
  }

  // 16B
  {
    uint8_t expected_bytes[16] = {0x07,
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
                                  0x08};
    __uint128_t expected;
    std::memcpy(&expected, expected_bytes, 16);
    EXPECT_EQ(Rev64_16b(vn), expected);
  }
}

TEST(Arm64InsnTest, Rev64_Halfwords) {
  int16_t vn_lanes[8] = {0, 1, 2, 3, 4, 5, 6, 7};
  __uint128_t vn;
  std::memcpy(&vn, vn_lanes, 16);

  // 4H
  {
    int16_t expected_lanes[8] = {3, 2, 1, 0, 0, 0, 0, 0};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
    EXPECT_EQ(Rev64_4h(vn), expected);
  }

  // 8H
  {
    int16_t expected_lanes[8] = {3, 2, 1, 0, 7, 6, 5, 4};
    __uint128_t expected;
    std::memcpy(&expected, expected_lanes, 16);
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
