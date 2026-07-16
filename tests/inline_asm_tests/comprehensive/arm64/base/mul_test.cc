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

// --- MUL (Multiply) ---

TEST(Arm64InsnTest, Mul_64) {
  constexpr auto kMul64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("mul %x0, %x1, %x2");

  EXPECT_EQ(kMul64(123456789ULL, 987654321ULL), 123456789ULL * 987654321ULL);
  EXPECT_EQ(kMul64(0x1000'0000'0000'0000ULL, 16ULL), 0ULL);
}

TEST(Arm64InsnTest, Mul_32) {
  constexpr auto kMul32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG("mul %w0, %w1, %w2");

  EXPECT_EQ(static_cast<uint32_t>(kMul32(123456U, 654321U)), 123456U * 654321U);
  EXPECT_EQ(static_cast<uint32_t>(kMul32(0x8000'0000U, 2U)), 0U);
}

}  // namespace
