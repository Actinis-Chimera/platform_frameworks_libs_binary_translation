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

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

// --- HINT Instructions ---

TEST(Arm64InsnTest, Hint_Nop) {
  constexpr auto kHint0 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #0\n\t"  // NOP.
      "mov %x0, %x1");
  EXPECT_EQ(kHint0(42ULL), 42ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Hint_Yield)) {
  constexpr auto kHint1 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #1\n\t"  // YIELD.
      "mov %x0, %x1");
  EXPECT_EQ(kHint1(100ULL), 100ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Hint_Sev)) {
  constexpr auto kHint4 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #4\n\t"  // SEV.
      "mov %x0, %x1");
  EXPECT_EQ(kHint4(400ULL), 400ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Hint_Sevl)) {
  constexpr auto kHint5 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #5\n\t"  // SEVL.
      "mov %x0, %x1");
  EXPECT_EQ(kHint5(500ULL), 500ULL);
}

TEST(Arm64InsnTest, Hint_Csdb_20) {
  constexpr auto kHint20 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #20\n\t"  // CSDB hint (> 5), decodes as kNop.
      "mov %x0, %x1");
  EXPECT_EQ(kHint20(200ULL), 200ULL);
}

TEST(Arm64InsnTest, Hint_Unallocated_32) {
  constexpr auto kHint32 = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "hint #32\n\t"  // Unallocated hint (> 5), decodes as kNop.
      "mov %x0, %x1");
  EXPECT_EQ(kHint32(320ULL), 320ULL);
}

}  // namespace
