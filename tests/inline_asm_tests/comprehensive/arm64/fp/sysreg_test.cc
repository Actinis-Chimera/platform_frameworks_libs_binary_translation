/*
 * Copyright (C) 2019 The Android Open Source Project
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

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <limits>

#include "utility.h"

namespace {

class FpcrBitSupport : public testing::TestWithParam<uint64_t> {};

TEST_P(FpcrBitSupport, SupportsBit) {
  constexpr auto FpcrSupport = ASM_INSN_WRAP_FUNC_R_RES_R_ARG(
      "msr fpcr, %x1\n\t"
      "mrs %x0, fpcr");
  ASSERT_EQ(FpcrSupport(static_cast<uint64_t>(GetParam())), GetParam())
      << "Should be able to set then get FPCR bit: " << GetParam();
};

// Note: The exception enablement flags (such as IOE) are not checked, because when tested on actual
// ARM64 device we find that the tests fail either because they cannot be written or are RAZ (read
// as zero).
INSTANTIATE_TEST_SUITE_P(Arm64InsnTest,
                         FpcrBitSupport,
                         testing::Values(kFpcrRModeTieEven,
                                         kFpcrRModeZero,
                                         kFpcrRModeNegInf,
                                         kFpcrRModePosInf,
                                         kFpcrFzBit,
                                         kFpcrDnBit,
                                         0));

// If FPSR is supported at all then we would test these bits (Q may be absent), but if FPSR is not
// supported then we shouldn't define SupportsBit test at all or GgoogleTest would complain.
#ifdef FPSR_BITS_TO_TEST
class FpsrBitSupport : public testing::TestWithParam<uint64_t> {};

TEST_P(FpsrBitSupport, SupportsBit) {
  constexpr auto FpsrSupport = ASM_INSN_WRAP_FUNC_R_RES_R_ARG(
      "msr fpsr, %x1\n\t"
      "mrs %x0, fpsr");
  ASSERT_EQ(FpsrSupport(static_cast<uint64_t>(GetParam())), GetParam())
      << "Should be able to set then get FPSR bit";
};

INSTANTIATE_TEST_SUITE_P(Arm64InsnTest, FpsrBitSupport, testing::Values(FPSR_BITS_TO_TEST));
#endif

}  // namespace
