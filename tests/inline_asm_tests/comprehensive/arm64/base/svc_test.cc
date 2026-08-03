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

#include <sys/types.h>
#include <unistd.h>
#include <cstdint>

#include "utility.h"

namespace {

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

// --- SVC (Supervisor Call - System Call) Tests ---

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Svc_Getpid)) {
  constexpr auto Svc = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov x8, #172\n\t"  // __NR_getpid on arm64.
      "svc #0\n\t"
      "mov %x0, x0\n\t",
      ("x8", "x0"));
  EXPECT_EQ(Svc(), static_cast<uint64_t>(getpid()));
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Svc_Getuid)) {
  constexpr auto Svc = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov x8, #174\n\t"  // __NR_getuid on arm64.
      "svc #0\n\t"
      "mov %x0, x0\n\t",
      ("x8", "x0"));
  EXPECT_EQ(Svc(), static_cast<uint64_t>(getuid()));
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Svc_Getgid)) {
  constexpr auto Svc = ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(
      "mov x8, #176\n\t"  // __NR_getgid on arm64.
      "svc #0\n\t"
      "mov %x0, x0\n\t",
      ("x8", "x0"));
  EXPECT_EQ(Svc(), static_cast<uint64_t>(getgid()));
}

}  // namespace
