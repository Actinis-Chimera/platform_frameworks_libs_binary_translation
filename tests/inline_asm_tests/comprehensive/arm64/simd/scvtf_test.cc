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

// --- SCVTF (vector) Tests ---

constexpr auto Scvtf_2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("scvtf %0.2s, %1.2s");
constexpr auto Scvtf_4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("scvtf %0.4s, %1.4s");
constexpr auto Scvtf_2d = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("scvtf %0.2d, %1.2d");

constexpr auto Scvtf_4s_fbits8 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("scvtf %0.4s, %1.4s, #8");
constexpr auto Scvtf_2d_fbits16 = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("scvtf %0.2d, %1.2d, #16");

TEST(Arm64InsnTest, Scvtf_VectorStandard) {
  // 2S / 4S
  {
    __uint128_t vn = MakeU32x4(100, static_cast<uint32_t>(-200), 0, 123456);

    __uint128_t expected_2s = MakeF32x4(100.0f, -200.0f, 0.0f, 0.0f);
    EXPECT_EQ(Scvtf_2s(vn), expected_2s);

    __uint128_t expected_4s = MakeF32x4(100.0f, -200.0f, 0.0f, 123456.0f);
    EXPECT_EQ(Scvtf_4s(vn), expected_4s);
  }

  // 2D
  {
    __uint128_t vn =
        MakeUInt128(static_cast<uint64_t>(10000000000LL), static_cast<uint64_t>(-20000000000LL));
    __uint128_t expected = MakeF64x2(10000000000.0, -20000000000.0);
    EXPECT_EQ(Scvtf_2d(vn), expected);
  }
}

TEST(Arm64InsnTest, Scvtf_VectorFixedPoint) {
  // 4S fbits=8 (divide by 256)
  {
    __uint128_t vn = MakeU32x4(256, static_cast<uint32_t>(-512), 0, 123456);
    __uint128_t expected = MakeF32x4(1.0f, -2.0f, 0.0f, 482.25f);
    EXPECT_EQ(Scvtf_4s_fbits8(vn), expected);
  }

  // 2D fbits=16 (divide by 65536)
  {
    __uint128_t vn =
        MakeUInt128(static_cast<uint64_t>(655360LL), static_cast<uint64_t>(-1310720LL));
    __uint128_t expected = MakeF64x2(10.0, -20.0);
    EXPECT_EQ(Scvtf_2d_fbits16(vn), expected);
  }
}

}  // namespace
