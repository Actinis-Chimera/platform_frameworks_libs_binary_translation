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
  ASM_INSN_WRAP_VOID_RWW_ARG("st2 {%1.8b, %2.8b}, [%x0]")(buffer, val1, val2);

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
  ASM_INSN_WRAP_VOID_R_INOUT_WW_ARG("st2 {%1.8b, %2.8b}, [%x0], #16")(ptr, val1, val2);
  EXPECT_EQ(ptr, buffer + 16);
  EXPECT_EQ(std::memcmp(buffer, expected, 16), 0);
}

TEST(Arm64InsnTest, St2_Multiple_4s) {
  alignas(16) uint32_t buffer[8];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeU32x4(1, 2, 3, 4);
  __uint128_t val2 = MakeU32x4(11, 12, 13, 14);

  ASM_INSN_WRAP_VOID_RWW_ARG("st2 {%1.4s, %2.4s}, [%x0]")(buffer, val1, val2);

  uint32_t expected[] = {1, 11, 2, 12, 3, 13, 4, 14};
  EXPECT_EQ(std::memcmp(buffer, expected, 32), 0);
}

TEST(Arm64InsnTest, St2_Single_Element_2s) {
  alignas(16) uint32_t buffer[2];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeU32x4(1, 2, 0, 0);
  __uint128_t val2 = MakeU32x4(11, 12, 0, 0);

  // Store a single 2-element structure from lane index 1
  ASM_INSN_WRAP_VOID_RWW_ARG("st2 {%1.s, %2.s}[1], [%x0]")(buffer, val1, val2);

  uint32_t expected[] = {2, 12};
  EXPECT_EQ(buffer[0], expected[0]);
  EXPECT_EQ(buffer[1], expected[1]);
}

}  // namespace
