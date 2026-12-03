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

// --- SWP Family (Atomic Swap - FEAT_LSE) ---

TEST(Arm64InsnTest, Swp_64) {
  constexpr auto kSwp64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swp %x1, %x0, [%x2]");
  constexpr auto kSwpa64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpa %x1, %x0, [%x2]");
  constexpr auto kSwpl64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpl %x1, %x0, [%x2]");
  constexpr auto kSwpal64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpal %x1, %x0, [%x2]");
  uint64_t val = 0x1111'2222'3333'4444ULL;

  EXPECT_EQ(kSwp64(0xaaaa'bbbb'cccc'ddddULL, &val), 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(val, 0xaaaa'bbbb'cccc'ddddULL);

  EXPECT_EQ(kSwpa64(0x5555'6666'7777'8888ULL, &val), 0xaaaa'bbbb'cccc'ddddULL);
  EXPECT_EQ(val, 0x5555'6666'7777'8888ULL);

  EXPECT_EQ(kSwpl64(0x9999'aaaa'bbbb'ccccULL, &val), 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(val, 0x9999'aaaa'bbbb'ccccULL);

  EXPECT_EQ(kSwpal64(0x1234'5678'9abc'def0ULL, &val), 0x9999'aaaa'bbbb'ccccULL);
  EXPECT_EQ(val, 0x1234'5678'9abc'def0ULL);
}

TEST(Arm64InsnTest, Swp_32) {
  constexpr auto kSwp32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swp %w1, %w0, [%x2]");
  constexpr auto kSwpa32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpa %w1, %w0, [%x2]");
  constexpr auto kSwpl32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpl %w1, %w0, [%x2]");
  constexpr auto kSwpal32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpal %w1, %w0, [%x2]");
  uint32_t val = 0x1234'5678U;

  EXPECT_EQ(static_cast<uint32_t>(kSwp32(0xaaaa'bbbbU, &val)), 0x1234'5678U);
  EXPECT_EQ(val, 0xaaaa'bbbbU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpa32(0x5555'6666U, &val)), 0xaaaa'bbbbU);
  EXPECT_EQ(val, 0x5555'6666U);

  EXPECT_EQ(static_cast<uint32_t>(kSwpl32(0x9999'aaaaU, &val)), 0x5555'6666U);
  EXPECT_EQ(val, 0x9999'aaaaU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpal32(0x1122'3344U, &val)), 0x9999'aaaaU);
  EXPECT_EQ(val, 0x1122'3344U);
}

TEST(Arm64InsnTest, Swpb) {
  constexpr auto kSwpb =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpb %w1, %w0, [%x2]");
  constexpr auto kSwpab =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpab %w1, %w0, [%x2]");
  constexpr auto kSwplb =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swplb %w1, %w0, [%x2]");
  constexpr auto kSwpalb =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpalb %w1, %w0, [%x2]");
  uint8_t val = 0x12U;

  EXPECT_EQ(static_cast<uint32_t>(kSwpb(0xabU, &val)), 0x12U);
  EXPECT_EQ(val, 0xabU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpab(0xcdU, &val)), 0xabU);
  EXPECT_EQ(val, 0xcdU);

  EXPECT_EQ(static_cast<uint32_t>(kSwplb(0xefU, &val)), 0xcdU);
  EXPECT_EQ(val, 0xefU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpalb(0x34U, &val)), 0xefU);
  EXPECT_EQ(val, 0x34U);
}

TEST(Arm64InsnTest, Swph) {
  constexpr auto kSwph =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swph %w1, %w0, [%x2]");
  constexpr auto kSwpah =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpah %w1, %w0, [%x2]");
  constexpr auto kSwplh =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swplh %w1, %w0, [%x2]");
  constexpr auto kSwpalh =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("swpalh %w1, %w0, [%x2]");
  uint16_t val = 0x1234U;

  EXPECT_EQ(static_cast<uint32_t>(kSwph(0xaaaaU, &val)), 0x1234U);
  EXPECT_EQ(val, 0xaaaaU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpah(0xbbbbU, &val)), 0xaaaaU);
  EXPECT_EQ(val, 0xbbbbU);

  EXPECT_EQ(static_cast<uint32_t>(kSwplh(0xccccU, &val)), 0xbbbbU);
  EXPECT_EQ(val, 0xccccU);

  EXPECT_EQ(static_cast<uint32_t>(kSwpalh(0xddddU, &val)), 0xccccU);
  EXPECT_EQ(val, 0xddddU);
}

}  // namespace
