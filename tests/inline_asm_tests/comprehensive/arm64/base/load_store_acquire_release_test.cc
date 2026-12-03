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

// --- LDAR and STLR (Load-Acquire / Store-Release Register) ---

TEST(Arm64InsnTest, Ldar_Stlr_64) {
  constexpr auto kStlr64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stlr %x0, [%x1]");
  constexpr auto kLdar64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldar %x0, [%x2]");
  uint64_t val = 0;

  // Store 64-bit value with release semantics, then load with acquire semantics.
  kStlr64(0x1234'5678'9abc'def0ULL, &val);
  EXPECT_EQ(val, 0x1234'5678'9abc'def0ULL);
  EXPECT_EQ(kLdar64(0ULL, &val), 0x1234'5678'9abc'def0ULL);
}

TEST(Arm64InsnTest, Ldar_Stlr_32) {
  constexpr auto kStlr32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stlr %w0, [%x1]");
  constexpr auto kLdar32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldar %w0, [%x2]");
  uint32_t val = 0;

  // Store 32-bit value with release semantics, then load with acquire semantics.
  kStlr32(0xaabb'ccddU, &val);
  EXPECT_EQ(val, 0xaabb'ccddU);
  EXPECT_EQ(static_cast<uint32_t>(kLdar32(0U, &val)), 0xaabb'ccddU);
}

TEST(Arm64InsnTest, Ldarb_Stlrb) {
  constexpr auto kStlrb = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stlrb %w0, [%x1]");
  constexpr auto kLdarb = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldarb %w0, [%x2]");
  uint8_t val = 0;

  // Store byte with release semantics, then load zero-extended byte with acquire semantics.
  kStlrb(0x8fU, &val);
  EXPECT_EQ(val, 0x8fU);
  EXPECT_EQ(static_cast<uint32_t>(kLdarb(0U, &val)), 0x8fU);
}

TEST(Arm64InsnTest, Ldarh_Stlrh) {
  constexpr auto kStlrh = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stlrh %w0, [%x1]");
  constexpr auto kLdarh = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldarh %w0, [%x2]");
  uint16_t val = 0;

  // Store halfword with release semantics, then load zero-extended halfword with acquire semantics.
  kStlrh(0xf123U, &val);
  EXPECT_EQ(val, 0xf123U);
  EXPECT_EQ(static_cast<uint32_t>(kLdarh(0U, &val)), 0xf123U);
}

}  // namespace
