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

#include <gtest/gtest.h>

#include <bit>
#include <cstdint>

#include "utility.h"

namespace {

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(MulF32IndexedElemVixlBug)) {
  // Hardcode s0 (output), s1 (arg1), and v0.s[2] (arg2) and clobber "v0", "v1".
  // This guarantees a collision between output s0 and input v0 (both use register 0).
  // In real AArch64 hardware, source reads happen atomically before destination writes.
  // Under VIXL simulation, dst.ClearForWrite() clears v0 before reading v0.s[2], returning 0.
  constexpr auto AsmFmul = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG_CLOBBER(
      "mov v1.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "fmul s0, s1, v0.s[2]\n\t"
      "mov %0.16b, v0.16b",
      ("v0", "v1"));
  __uint128_t arg1 = MakeF32x4(2.0f, 3.0f, 5.0f, 7.0f);
  __uint128_t arg2 = MakeF32x4(11.0f, 13.0f, 17.0f, 19.0f);
  ASSERT_EQ(static_cast<uint32_t>(AsmFmul(arg1, arg2)), std::bit_cast<uint32_t>(34.0f));
}

}  // namespace
