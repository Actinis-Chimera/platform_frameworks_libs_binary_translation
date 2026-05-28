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

// --- SADDLV (Signed Add Long Across Vector) Tests ---

constexpr auto Saddlv_16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlv %h0, %1.16b");
constexpr auto Saddlv_8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlv %s0, %1.8h");
constexpr auto Saddlv_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("saddlv %d0, %1.4s");

TEST(Arm64InsnTest, Saddlv_Bytes) {
  int8_t vn_bytes[16] = {1, -2, 3, -4, 5, -6, 7, -8, 10, -20, 30, -40, 50, -60, 70, -80};
  __uint128_t vn;
  std::memcpy(&vn, vn_bytes, 16);

  // 16B -> 16-bit sum
  // Sum: -44
  {
    __uint128_t expected = MakeUInt128(static_cast<uint16_t>(-44), 0);
    EXPECT_EQ(Saddlv_16b(vn), expected);
  }
}

TEST(Arm64InsnTest, Saddlv_Halfwords) {
  int16_t vn_lanes[8] = {1000, -2000, 3000, -4000, 5000, -6000, 7000, -8000};
  __uint128_t vn;
  std::memcpy(&vn, vn_lanes, 16);

  // 8H -> 32-bit sum
  // Sum: -4000
  {
    __uint128_t expected = MakeUInt128(static_cast<uint32_t>(-4000), 0);
    EXPECT_EQ(Saddlv_8h(vn), expected);
  }
}

TEST(Arm64InsnTest, Saddlv_Words) {
  __uint128_t vn = MakeU32x4(100000, -200000, 300000, -400000);

  // 4S -> 64-bit sum
  // Sum: -200000
  {
    __uint128_t expected = MakeUInt128(static_cast<uint64_t>(-200000LL), 0);
    EXPECT_EQ(Saddlv_4s(vn), expected);
  }
}

}  // namespace
