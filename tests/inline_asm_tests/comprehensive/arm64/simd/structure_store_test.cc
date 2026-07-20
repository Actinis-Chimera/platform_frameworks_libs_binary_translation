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
#include <cstring>

#include "utility.h"

namespace {

// --- ST2 (Store Multiple 2-Element Structures) Tests ---

TEST(Arm64InsnTest, St2_Multiple_8b) {
  alignas(16) uint8_t buffer[16];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x0807'0605'0403'0201ULL, 0ULL);
  __uint128_t val2 = MakeUInt128(0x1817'1615'1413'1211ULL, 0ULL);

  // Standard interleave store
  constexpr auto St2_8b = ASM_INSN_WRAP_FUNC_VOID_WWR_CLOBBER(
      "mov v31.16b, %0.16b\n\t"
      "mov v0.16b, %1.16b\n\t"
      "st2 {v31.8b, v0.8b}, [%x2]",
      ("v31", "v0", "memory"));
  St2_8b(val1, val2, reinterpret_cast<uint64_t>(buffer));

  uint8_t expected[] = {0x01,
                        0x11,
                        0x02,
                        0x12,
                        0x03,
                        0x13,
                        0x04,
                        0x14,
                        0x05,
                        0x15,
                        0x06,
                        0x16,
                        0x07,
                        0x17,
                        0x08,
                        0x18};
  EXPECT_EQ(std::memcmp(buffer, expected, 16), 0);

  // Post-indexed interleave store
  std::memset(buffer, 0, sizeof(buffer));
  uint8_t* ptr = buffer;
  constexpr auto St2_8b_Post = ASM_INSN_WRAP_FUNC_VOID_R_INOUT_WW_CLOBBER(
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "st2 {v31.8b, v0.8b}, [%x0], #16",
      ("v31", "v0", "memory"));
  ptr = reinterpret_cast<uint8_t*>(St2_8b_Post(reinterpret_cast<uint64_t>(buffer), val1, val2));
  EXPECT_EQ(ptr, buffer + 16);
  EXPECT_EQ(std::memcmp(buffer, expected, 16), 0);
}

TEST(Arm64InsnTest, St2_Multiple_4s) {
  alignas(16) uint32_t buffer[8];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeU32x4(1, 2, 3, 4);
  __uint128_t val2 = MakeU32x4(11, 12, 13, 14);

  constexpr auto St2_4s = ASM_INSN_WRAP_FUNC_VOID_WWR_CLOBBER(
      "mov v31.16b, %0.16b\n\t"
      "mov v0.16b, %1.16b\n\t"
      "st2 {v31.4s, v0.4s}, [%x2]",
      ("v31", "v0", "memory"));
  St2_4s(val1, val2, reinterpret_cast<uint64_t>(buffer));

  uint32_t expected[] = {1, 11, 2, 12, 3, 13, 4, 14};
  EXPECT_EQ(std::memcmp(buffer, expected, 32), 0);
}

TEST(Arm64InsnTest, St2_Single_Element_2s) {
  alignas(16) uint32_t buffer[2];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeU32x4(1, 2, 0, 0);
  __uint128_t val2 = MakeU32x4(11, 12, 0, 0);

  // Store a single 2-element structure from lane index 1
  constexpr auto St2_Single_2s = ASM_INSN_WRAP_FUNC_VOID_WWR_CLOBBER(
      "mov v31.16b, %0.16b\n\t"
      "mov v0.16b, %1.16b\n\t"
      "st2 {v31.s, v0.s}[1], [%x2]",
      ("v31", "v0", "memory"));
  St2_Single_2s(val1, val2, reinterpret_cast<uint64_t>(buffer));

  uint32_t expected[] = {2, 12};
  EXPECT_EQ(std::memcmp(buffer, expected, sizeof(expected)), 0);
}

TEST(Arm64InsnTest, St3_Single_Element_3h) {
  alignas(16) uint16_t buffer[3];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x0000'2222'0000'0000ULL, 0);
  __uint128_t val2 = MakeUInt128(0x0000'3333'0000'0000ULL, 0);
  __uint128_t val3 = MakeUInt128(0x0000'4444'0000'0000ULL, 0);

  // Store a single 3-element structure from lane index 2
  constexpr auto St3_Single_3h = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "st3 {v30.h, v31.h, v0.h}[2], [%x3]",
      ("v30", "v31", "v0", "memory"));
  St3_Single_3h(val1, val2, val3, reinterpret_cast<uint64_t>(buffer));

  uint16_t expected[] = {0x2222, 0x3333, 0x4444};
  EXPECT_EQ(std::memcmp(buffer, expected, sizeof(expected)), 0);
}

TEST(Arm64InsnTest, St4_Single_Element_4b) {
  alignas(16) uint8_t buffer[4];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x0000'0000'aa00'0000ULL, 0);
  __uint128_t val2 = MakeUInt128(0x0000'0000'bb00'0000ULL, 0);
  __uint128_t val3 = MakeUInt128(0x0000'0000'cc00'0000ULL, 0);
  __uint128_t val4 = MakeUInt128(0x0000'0000'dd00'0000ULL, 0);

  // Store a single 4-element structure from lane index 3
  constexpr auto St4_Single_4b = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v28.16b, %0.16b\n\t"
      "mov v29.16b, %1.16b\n\t"
      "mov v30.16b, %2.16b\n\t"
      "mov v31.16b, %3.16b\n\t"
      "st4 {v28.b, v29.b, v30.b, v31.b}[3], [%x4]",
      ("v28", "v29", "v30", "v31", "memory"));
  St4_Single_4b(val1, val2, val3, val4, reinterpret_cast<uint64_t>(buffer));

  uint8_t expected[] = {0xaa, 0xbb, 0xcc, 0xdd};
  EXPECT_EQ(std::memcmp(buffer, expected, sizeof(expected)), 0);
}

TEST(Arm64InsnTest, St3_Multiple_8b) {
  alignas(16) uint8_t buffer[24];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x0807'0605'0403'0201ULL, 0ULL);
  __uint128_t val2 = MakeUInt128(0x1817'1615'1413'1211ULL, 0ULL);
  __uint128_t val3 = MakeUInt128(0x2827'2625'2423'2221ULL, 0ULL);

  constexpr auto kSt3_8b = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "st3 {v30.8b, v31.8b, v0.8b}, [%x3]",
      ("v30", "v31", "v0", "memory"));
  kSt3_8b(val1, val2, val3, reinterpret_cast<uint64_t>(buffer));

  uint8_t expected[] = {0x01, 0x11, 0x21, 0x02, 0x12, 0x22, 0x03, 0x13, 0x23, 0x04, 0x14, 0x24,
                        0x05, 0x15, 0x25, 0x06, 0x16, 0x26, 0x07, 0x17, 0x27, 0x08, 0x18, 0x28};
  EXPECT_EQ(std::memcmp(buffer, expected, sizeof(expected)), 0);
}

TEST(Arm64InsnTest, St4_Multiple_8b) {
  alignas(16) uint8_t buffer[32];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x0807'0605'0403'0201ULL, 0ULL);
  __uint128_t val2 = MakeUInt128(0x1817'1615'1413'1211ULL, 0ULL);
  __uint128_t val3 = MakeUInt128(0x2827'2625'2423'2221ULL, 0ULL);
  __uint128_t val4 = MakeUInt128(0x3837'3635'3433'3231ULL, 0ULL);

  constexpr auto kSt4_8b = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v28.16b, %0.16b\n\t"
      "mov v29.16b, %1.16b\n\t"
      "mov v30.16b, %2.16b\n\t"
      "mov v31.16b, %3.16b\n\t"
      "st4 {v28.8b, v29.8b, v30.8b, v31.8b}, [%x4]",
      ("v28", "v29", "v30", "v31", "memory"));
  kSt4_8b(val1, val2, val3, val4, reinterpret_cast<uint64_t>(buffer));

  uint8_t expected[] = {0x01, 0x11, 0x21, 0x31, 0x02, 0x12, 0x22, 0x32, 0x03, 0x13, 0x23,
                        0x33, 0x04, 0x14, 0x24, 0x34, 0x05, 0x15, 0x25, 0x35, 0x06, 0x16,
                        0x26, 0x36, 0x07, 0x17, 0x27, 0x37, 0x08, 0x18, 0x28, 0x38};
  EXPECT_EQ(std::memcmp(buffer, expected, sizeof(expected)), 0);
}

}  // namespace
