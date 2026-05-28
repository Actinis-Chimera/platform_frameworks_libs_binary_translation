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

#include <bit>
#include <cmath>
#include <cstdint>
#include <limits>

#include "utility.h"

namespace {

// --- FCVTNS (scalar) Tests ---

constexpr auto Fcvtns_w_s = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fcvtns %w0, %s1");
constexpr auto Fcvtns_x_s = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fcvtns %x0, %s1");

constexpr auto Fcvtns_w_d = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fcvtns %w0, %d1");
constexpr auto Fcvtns_x_d = ASM_INSN_WRAP_FUNC_R_RES_W_ARG("fcvtns %x0, %d1");

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Fcvtns_Scalar_FloatTo32Int) {
  // Ties to even
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(0.5f), 0))), 0);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(1.5f), 0))), 2);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(-0.5f), 0))), 0);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(-1.5f), 0))), -2);

  // Standard
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(0.4f), 0))), 0);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(0.6f), 0))), 1);

  // Saturation & NaN
  float nan = std::numeric_limits<float>::quiet_NaN();
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(nan), 0))), 0);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(1e15f), 0))),
            std::numeric_limits<int32_t>::max());
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_s(MakeUInt128(AsU32(-1e15f), 0))),
            std::numeric_limits<int32_t>::min());
}

TEST(Arm64InsnTest, Fcvtns_Scalar_FloatTo64Int) {
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_s(MakeUInt128(AsU32(1.5f), 0))), 2LL);
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_s(MakeUInt128(AsU32(-1.5f), 0))), -2LL);
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_s(MakeUInt128(AsU32(1e25f), 0))),
            std::numeric_limits<int64_t>::max());
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_s(MakeUInt128(AsU32(-1e25f), 0))),
            std::numeric_limits<int64_t>::min());
}

TEST(Arm64InsnTest, Fcvtns_Scalar_DoubleTo32Int) {
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_d(MakeUInt128(AsU64(1.5), 0))), 2);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_d(MakeUInt128(AsU64(-1.5), 0))), -2);
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_d(MakeUInt128(AsU64(1e15), 0))),
            std::numeric_limits<int32_t>::max());
  EXPECT_EQ(static_cast<int32_t>(Fcvtns_w_d(MakeUInt128(AsU64(-1e15), 0))),
            std::numeric_limits<int32_t>::min());
}

TEST(Arm64InsnTest, Fcvtns_Scalar_DoubleTo64Int) {
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_d(MakeUInt128(AsU64(1.5), 0))), 2LL);
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_d(MakeUInt128(AsU64(-1.5), 0))), -2LL);
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_d(MakeUInt128(AsU64(1e25), 0))),
            std::numeric_limits<int64_t>::max());
  EXPECT_EQ(static_cast<int64_t>(Fcvtns_x_d(MakeUInt128(AsU64(-1e25), 0))),
            std::numeric_limits<int64_t>::min());
}

}  // namespace
