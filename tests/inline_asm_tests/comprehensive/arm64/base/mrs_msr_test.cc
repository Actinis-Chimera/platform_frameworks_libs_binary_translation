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

// --- MRS and MSR (Move to/from System Register - User-accessible registers) ---

TEST(Arm64InsnTest, Mrs_Msr_Nzcv) {
  constexpr auto kMrsNzcv = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, nzcv");
  constexpr auto kMsrMrsNzcv = ASM_INSN_WRAP_FUNC_R_RES_R_ARG(
      "msr nzcv, %x1\n\t"
      "mrs %x0, nzcv");

  uint64_t orig_nzcv = kMrsNzcv();

  // Write and verify condition flags (N=1, Z=1, C=1, V=1 -> top 4 bits set).
  uint64_t test_val = 0xf000'0000ULL;
  EXPECT_EQ(kMsrMrsNzcv(test_val) & 0xf000'0000ULL, test_val);

  // Restore original NZCV.
  ASM_INSN_WRAP_VOID_R_ARG("msr nzcv, %x0")(orig_nzcv);
}

TEST(Arm64InsnTest, Mrs_Msr_Fpcr) {
  constexpr auto kMrsFpcr = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, fpcr");
  constexpr auto kMsrMrsFpcr = ASM_INSN_WRAP_FUNC_R_RES_R_ARG(
      "msr fpcr, %x1\n\t"
      "mrs %x0, fpcr");

  uint64_t orig_fpcr = kMrsFpcr();

  // Write and verify test rounding mode bits (+Infinity rounding mode).
  uint64_t test_val = (orig_fpcr & ~(3ULL << 22)) | (1ULL << 22);
  EXPECT_EQ(kMsrMrsFpcr(test_val) & (3ULL << 22), (1ULL << 22));

  // Restore original FPCR.
  ASM_INSN_WRAP_VOID_R_ARG("msr fpcr, %x0")(orig_fpcr);
}

}  // namespace
