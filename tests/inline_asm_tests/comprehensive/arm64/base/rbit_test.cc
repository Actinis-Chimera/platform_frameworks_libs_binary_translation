// Copyright (C) 2026 The Android Open Source Project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//

#include <cstdint>

#include "gtest/gtest.h"
#include "utility.h"

namespace {

// --- RBIT (Reverse Bits) ---

TEST(Arm64InsnTest, Rbit_64) {
  constexpr auto kRbit64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rbit %x0, %x1");

  EXPECT_EQ(kRbit64(0x0000'0000'0000'0001ULL), 0x8000'0000'0000'0000ULL);
  EXPECT_EQ(kRbit64(0x8000'0000'0000'0000ULL), 0x0000'0000'0000'0001ULL);
  EXPECT_EQ(kRbit64(0ULL), 0ULL);
  EXPECT_EQ(kRbit64(~0ULL), ~0ULL);
}

TEST(Arm64InsnTest, Rbit_32) {
  constexpr auto kRbit32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("rbit %w0, %w1");

  EXPECT_EQ(static_cast<uint32_t>(kRbit32(1U)), 0x8000'0000U);
  EXPECT_EQ(static_cast<uint32_t>(kRbit32(0x8000'0000U)), 1U);
  EXPECT_EQ(static_cast<uint32_t>(kRbit32(0U)), 0U);
  EXPECT_EQ(static_cast<uint32_t>(kRbit32(0xf0f0'0f0fU)), 0xf0f0'0f0fU);
}

}  // namespace
