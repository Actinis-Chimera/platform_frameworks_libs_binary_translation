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

// --- MVN (Bitwise NOT / Move Inverted) ---

TEST(Arm64InsnTest, Mvn_64) {
  constexpr auto kMvn64 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("mvn %x0, %x1");
  constexpr auto kMvn64ShiftedBy4 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("mvn %x0, %x1, lsl #4");

  EXPECT_EQ(kMvn64(0x0123'4567'89ab'cdefULL), ~0x0123'4567'89ab'cdefULL);
  EXPECT_EQ(kMvn64(0ULL), ~0ULL);
  EXPECT_EQ(kMvn64ShiftedBy4(0x0123'4567'89ab'cdefULL), ~(0x0123'4567'89ab'cdefULL << 4));
}

TEST(Arm64InsnTest, Mvn_32) {
  constexpr auto kMvn32 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("mvn %w0, %w1");
  constexpr auto kMvn32ShiftedBy2 = ASM_INSN_WRAP_FUNC_R_RES_R_ARG("mvn %w0, %w1, lsr #2");

  EXPECT_EQ(static_cast<uint32_t>(kMvn32(0x1234'5678U)), ~0x1234'5678U);
  EXPECT_EQ(static_cast<uint32_t>(kMvn32ShiftedBy2(0x1234'5678U)), ~(0x1234'5678U >> 2));
}

}  // namespace
