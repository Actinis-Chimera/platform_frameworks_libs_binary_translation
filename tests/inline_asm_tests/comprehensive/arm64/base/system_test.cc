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

// --- SYSTEM (Cache & Memory Maintenance) Instructions ---
//
// Note these are just sanity tests to make sure we aren't throwing an
// exception or crashing when decoding.

TEST(Arm64InsnTest, DcCvac) {
  uint64_t data = 0x1234'5678'9abc'def0ULL;
  constexpr auto kDcCvac = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dc cvac, %x1\n\t"  // Data cache clean by VA to Point of Coherency.
      "mov %x0, %x1");
  EXPECT_EQ(kDcCvac(reinterpret_cast<uint64_t>(&data)), reinterpret_cast<uint64_t>(&data));
}

TEST(Arm64InsnTest, DcCvau) {
  uint64_t data = 0x1234'5678'9abc'def0ULL;
  constexpr auto kDcCvau = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dc cvau, %x1\n\t"  // Data cache clean by VA to Point of Unification.
      "mov %x0, %x1");
  EXPECT_EQ(kDcCvau(reinterpret_cast<uint64_t>(&data)), reinterpret_cast<uint64_t>(&data));
}

TEST(Arm64InsnTest, DcCivac) {
  uint64_t data = 0x1234'5678'9abc'def0ULL;
  constexpr auto kDcCivac = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dc civac, %x1\n\t"  // Data cache clean & invalidate by VA to Point of Coherency.
      "mov %x0, %x1");
  EXPECT_EQ(kDcCivac(reinterpret_cast<uint64_t>(&data)), reinterpret_cast<uint64_t>(&data));
}

TEST(Arm64InsnTest, IcIvau) {
  uint64_t data = 0x1234'5678'9abc'def0ULL;
  constexpr auto kIcIvau = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "ic ivau, %x1\n\t"  // Instruction cache invalidate by VA to Point of Unification.
      "mov %x0, %x1");
  EXPECT_EQ(kIcIvau(reinterpret_cast<uint64_t>(&data)), reinterpret_cast<uint64_t>(&data));
}

}  // namespace
