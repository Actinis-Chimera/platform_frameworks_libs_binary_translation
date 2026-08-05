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

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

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

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Mrs_Msr_TpidrEl0)) {
  constexpr auto kMrsTpidr = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, tpidr_el0");
  constexpr auto kMsrMrsTpidr = ASM_INSN_WRAP_FUNC_R_RES_R_ARG(
      "msr tpidr_el0, %x1\n\t"
      "mrs %x0, tpidr_el0");

  uint64_t orig_tpidr = kMrsTpidr();
  uint64_t test_val = 0x1234'5678'9abc'def0ULL;

  EXPECT_EQ(kMsrMrsTpidr(test_val), test_val);

  // Restore original TLS pointer.
  ASM_INSN_WRAP_VOID_R_ARG("msr tpidr_el0, %x0")(orig_tpidr);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Mrs_CtrEl0)) {
  constexpr auto kMrsCtr = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, ctr_el0");
  EXPECT_NE(kMrsCtr(), 0U);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Mrs_DczidEl0)) {
  constexpr auto kMrsDczid = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, dczid_el0");
  uint64_t dczid = kMrsDczid();
  // Either DC ZVA is prohibited (DZP=1, as in Berberis) or permitted with a valid block size
  // (DZP=0, as on native ARM64/QEMU).
  EXPECT_TRUE((dczid & (1ULL << 4)) != 0 || (dczid & 0xf) != 0);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Mrs_CntfrqEl0)) {
  constexpr auto kMrsCntfrq = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, cntfrq_el0");
  EXPECT_GT(kMrsCntfrq(), 0U);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Mrs_CntvctEl0)) {
  constexpr auto kMrsCntvct = ASM_INSN_WRAP_FUNC_R_RES("mrs %x0, cntvct_el0");
  uint64_t v1 = kMrsCntvct();
  uint64_t v2 = kMrsCntvct();
  EXPECT_GE(v2, v1);
}

}  // namespace
