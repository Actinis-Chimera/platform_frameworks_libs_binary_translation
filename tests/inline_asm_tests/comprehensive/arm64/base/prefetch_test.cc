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

// --- PRFM and PRFUM (Prefetch Memory) Instructions ---
//
// Note: Prefetch (PRFM/PRFUM) instructions provide cache prefetching hints to the CPU hardware
// and do not write to any destination register or modify memory contents.
// In CPU emulation and translation, they are treated as safe no-ops.
// These tests serve as sanity tests verifying that prefetch instructions with various addressing
// modes (immediate offset, unscaled negative offset, register offset) decode and execute cleanly.

TEST(Arm64InsnTest, Prfm_Imm) {
  uint64_t data[2] = {0x1234'5678'9abc'def0ULL, 0x0fed'cba9'8765'4321ULL};
  constexpr auto kPrfm = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "prfm pldl1keep, [%x1, #8]\n\t"  // Prefetch data with unsigned immediate offset.
      "mov %x0, %x1");
  EXPECT_EQ(kPrfm(reinterpret_cast<uint64_t>(data)), reinterpret_cast<uint64_t>(data));
}

TEST(Arm64InsnTest, Prfm_NoOffset) {
  uint64_t data = 0x1234'5678'9abc'def0ULL;
  constexpr auto kPrfm = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "prfm pldl1strm, [%x1]\n\t"  // Prefetch data with zero offset.
      "mov %x0, %x1");
  EXPECT_EQ(kPrfm(reinterpret_cast<uint64_t>(&data)), reinterpret_cast<uint64_t>(&data));
}

TEST(Arm64InsnTest, Prfm_Pstl1keep) {
  uint64_t data[2] = {0x1234'5678'9abc'def0ULL, 0x0fed'cba9'8765'4321ULL};
  constexpr auto kPrfm = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "prfm pstl1keep, [%x1, #8]\n\t"  // Prefetch for store with unsigned immediate offset.
      "mov %x0, %x1");
  EXPECT_EQ(kPrfm(reinterpret_cast<uint64_t>(data)), reinterpret_cast<uint64_t>(data));
}

TEST(Arm64InsnTest, Prfum_Unscaled) {
  uint64_t data[2] = {0x1234'5678'9abc'def0ULL, 0x0fed'cba9'8765'4321ULL};
  constexpr auto kPrfum = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "prfum pldl1keep, [%x1, #-8]\n\t"  // Prefetch data with signed unscaled offset.
      "mov %x0, %x1");
  EXPECT_EQ(kPrfum(reinterpret_cast<uint64_t>(&data[1])), reinterpret_cast<uint64_t>(&data[1]));
}

TEST(Arm64InsnTest, Prfm_RegisterOffset) {
  uint64_t data[4] = {1, 2, 3, 4};
  constexpr auto kPrfm = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(
      "prfm pldl1keep, [%x1, %x2]\n\t"  // Prefetch data with register offset.
      "mov %x0, %x1");
  EXPECT_EQ(kPrfm(reinterpret_cast<uint64_t>(data), 8ULL), reinterpret_cast<uint64_t>(data));
}

}  // namespace
