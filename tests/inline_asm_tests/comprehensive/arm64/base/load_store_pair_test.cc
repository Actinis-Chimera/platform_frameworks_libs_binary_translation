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

// --- LDP (Load Pair of Registers) ---

TEST(Arm64InsnTest, Ldp32) {
  constexpr auto kLdp32 = ASM_INSN_WRAP_FUNC_RR_RES_R_ARG_MEMORY("ldp %w0, %w1, [%x2]");
  uint32_t buf[2] = {0x1111'2222U, 0x3333'4444U};
  auto [val1, val2] = kLdp32(buf);
  EXPECT_EQ(val1, 0x1111'2222U);
  EXPECT_EQ(val2, 0x3333'4444U);
}

TEST(Arm64InsnTest, Ldp64) {
  constexpr auto kLdp64 = ASM_INSN_WRAP_FUNC_RR_RES_R_ARG_MEMORY("ldp %x0, %x1, [%x2]");
  uint64_t buf[2] = {0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL};
  auto [val1, val2] = kLdp64(buf);
  EXPECT_EQ(val1, 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(val2, 0x5555'6666'7777'8888ULL);
}

// --- LDPSW (Load Pair of Registers Signed Word) ---

TEST(Arm64InsnTest, Ldpsw) {
  constexpr auto kLdpsw = ASM_INSN_WRAP_FUNC_XX_RES_R_ARG_MEMORY("ldpsw %x0, %x1, [%x2]");
  int32_t buf[2] = {-10, -500};
  auto [val1, val2] = kLdpsw(buf);
  EXPECT_EQ(val1, static_cast<uint64_t>(-10LL));
  EXPECT_EQ(val2, static_cast<uint64_t>(-500LL));
}

// --- STP (Store Pair of Registers) ---

TEST(Arm64InsnTest, Stp32) {
  constexpr auto kStp32 = ASM_INSN_WRAP_VOID_RRR_ARG_MEMORY("stp %w0, %w1, [%x2]");
  uint32_t buf[2] = {0, 0};
  kStp32(0xaabb'ccddU, 0x1122'3344U, buf);
  EXPECT_EQ(buf[0], 0xaabb'ccddU);
  EXPECT_EQ(buf[1], 0x1122'3344U);
}

TEST(Arm64InsnTest, Stp64) {
  constexpr auto kStp64 = ASM_INSN_WRAP_VOID_RRR_ARG_MEMORY("stp %x0, %x1, [%x2]");
  uint64_t buf[2] = {0, 0};
  kStp64(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL, buf);
  EXPECT_EQ(buf[0], 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(buf[1], 0x5555'6666'7777'8888ULL);
}

}  // namespace
