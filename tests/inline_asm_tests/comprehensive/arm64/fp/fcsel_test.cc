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

#include <bit>
#include <cstdint>

#include "utility.h"

namespace {

// --- FCSEL (Floating-point Conditional Select) Tests ---

auto Fcsel_s_eq = [](uint64_t nzcv, __uint128_t arg1, __uint128_t arg2) -> __uint128_t {
  __uint128_t res;
  asm("msr nzcv, %x1\n\t"
      "fcsel %s0, %s2, %s3, eq"
      : "=w"(res), "+r"(nzcv)
      : "w"(arg1), "w"(arg2));
  return res;
};

auto Fcsel_d_ne = [](uint64_t nzcv, __uint128_t arg1, __uint128_t arg2) -> __uint128_t {
  __uint128_t res;
  asm("msr nzcv, %x1\n\t"
      "fcsel %d0, %d2, %d3, ne"
      : "=w"(res), "+r"(nzcv)
      : "w"(arg1), "w"(arg2));
  return res;
};

constexpr uint64_t kFlagZ = 0x40000000ULL;

uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}
uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

TEST(Arm64InsnTest, Fcsel_Scalar32) {
  __uint128_t arg1 = MakeUInt128(AsU32(1.0f), 0);
  __uint128_t arg2 = MakeUInt128(AsU32(2.0f), 0);

  // Pass (Z=1 -> eq passes) -> expected arg1 (1.0f)
  EXPECT_EQ(Fcsel_s_eq(kFlagZ, arg1, arg2), arg1);

  // Fail (Z=0 -> eq fails) -> expected arg2 (2.0f)
  EXPECT_EQ(Fcsel_s_eq(0, arg1, arg2), arg2);
}

TEST(Arm64InsnTest, Fcsel_Scalar64) {
  __uint128_t arg1 = MakeUInt128(AsU64(3.0), 0);
  __uint128_t arg2 = MakeUInt128(AsU64(4.0), 0);

  // Pass (Z=0 -> ne passes) -> expected arg1 (3.0)
  EXPECT_EQ(Fcsel_d_ne(0, arg1, arg2), arg1);

  // Fail (Z=1 -> ne fails) -> expected arg2 (4.0)
  EXPECT_EQ(Fcsel_d_ne(kFlagZ, arg1, arg2), arg2);
}

}  // namespace
