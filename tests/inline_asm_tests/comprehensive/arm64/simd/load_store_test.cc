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

// --- LDP (Load Pair of Registers) Tests ---

TEST(Arm64InsnTest, LdpQ) {
  alignas(16) uint64_t buffer[] = {0x1111'2222'3333'4444ULL,
                                   0x5555'6666'7777'8888ULL,
                                   0x9999'aaaa'bbbb'ccccULL,
                                   0xdddd'eeee'ffff'0000ULL,
                                   0xaaaa'bbbb'cccc'ddddULL,
                                   0x1234'5678'9abc'def0ULL};
  __uint128_t res1 = 0;
  __uint128_t res2 = 0;

  // LDP standard offset (0 bytes)
  asm volatile("ldp %q0, %q1, [%x2]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
  EXPECT_EQ(res2, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));

  // LDP signed immediate offset (16 bytes)
  res1 = 0;
  res2 = 0;
  asm volatile("ldp %q0, %q1, [%x2, #16]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(res2, MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0x1234'5678'9abc'def0ULL));

  // LDP pre-indexed
  res1 = 0;
  res2 = 0;
  uint64_t* ptr = buffer;
  asm volatile("ldp %q0, %q1, [%x2, #16]!" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(res2, MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0x1234'5678'9abc'def0ULL));
  EXPECT_EQ(ptr, buffer + 2);

  // LDP post-indexed
  res1 = 0;
  res2 = 0;
  ptr = buffer;
  asm volatile("ldp %q0, %q1, [%x2], #32" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
  EXPECT_EQ(res2, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(ptr, buffer + 4);
}

TEST(Arm64InsnTest, LdpD) {
  alignas(8) uint64_t buffer[6] = {0x1111'2222'3333'4444ULL,
                                   0x5555'6666'7777'8888ULL,
                                   0x9999'aaaa'bbbb'ccccULL,
                                   0xdddd'eeee'ffff'0000ULL,
                                   0xaaaa'bbbb'cccc'ddddULL,
                                   0x1234'5678'9abc'def0ULL};
  uint64_t res1 = 0;
  uint64_t res2 = 0;

  // LDP standard offset
  asm volatile("ldp %d0, %d1, [%x2]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(res2, 0x5555'6666'7777'8888ULL);

  // LDP signed immediate offset (8 bytes)
  res1 = 0;
  res2 = 0;
  asm volatile("ldp %d0, %d1, [%x2, #8]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(res2, 0x9999'aaaa'bbbb'ccccULL);

  // LDP pre-indexed
  res1 = 0;
  res2 = 0;
  uint64_t* ptr = buffer;
  asm volatile("ldp %d0, %d1, [%x2, #8]!" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(res2, 0x9999'aaaa'bbbb'ccccULL);
  EXPECT_EQ(ptr, buffer + 1);

  // LDP post-indexed
  res1 = 0;
  res2 = 0;
  ptr = buffer;
  asm volatile("ldp %d0, %d1, [%x2], #16" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(res2, 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(ptr, buffer + 2);
}

TEST(Arm64InsnTest, LdpS) {
  alignas(4) uint32_t buffer[6] = {
      0x1111'2222U, 0x3333'4444U, 0x5555'6666U, 0x7777'8888U, 0xaaaa'bbbbU, 0xcccc'ddddU};
  uint32_t res1 = 0;
  uint32_t res2 = 0;

  // LDP standard offset
  asm volatile("ldp %s0, %s1, [%x2]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, 0x1111'2222U);
  EXPECT_EQ(res2, 0x3333'4444U);

  // LDP signed immediate offset (4 bytes)
  res1 = 0;
  res2 = 0;
  asm volatile("ldp %s0, %s1, [%x2, #4]" : "=w"(res1), "=w"(res2) : "r"(buffer) : "memory");
  EXPECT_EQ(res1, 0x3333'4444U);
  EXPECT_EQ(res2, 0x5555'6666U);

  // LDP pre-indexed
  res1 = 0;
  res2 = 0;
  uint32_t* ptr = buffer;
  asm volatile("ldp %s0, %s1, [%x2, #4]!" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, 0x3333'4444U);
  EXPECT_EQ(res2, 0x5555'6666U);
  EXPECT_EQ(ptr, buffer + 1);

  // LDP post-indexed
  res1 = 0;
  res2 = 0;
  ptr = buffer;
  asm volatile("ldp %s0, %s1, [%x2], #8" : "=w"(res1), "=w"(res2), "+r"(ptr)::"memory");
  EXPECT_EQ(res1, 0x1111'2222U);
  EXPECT_EQ(res2, 0x3333'4444U);
  EXPECT_EQ(ptr, buffer + 2);
}

// --- LDUR (Load Unscaled Register) Tests ---

TEST(Arm64InsnTest, LdurQ) {
  alignas(16) uint8_t buffer[48];
  for (int i = 0; i < 48; ++i) {
    buffer[i] = i;
  }
  __uint128_t res = 0;

  // Load unscaled 128-bit vector register with an unaligned offset of 1 byte
  asm volatile("ldur %q0, [%x1, #1]" : "=w"(res) : "r"(buffer) : "memory");

  uint64_t expected_low = 0;
  uint64_t expected_high = 0;
  std::memcpy(&expected_low, buffer + 1, 8);
  std::memcpy(&expected_high, buffer + 9, 8);
  EXPECT_EQ(res, MakeUInt128(expected_low, expected_high));
}

TEST(Arm64InsnTest, LdurD) {
  uint8_t buffer[24];
  for (int i = 0; i < 24; ++i) {
    buffer[i] = i;
  }
  uint64_t res = 0;

  // Load unscaled 64-bit vector register with offset 1
  asm volatile("ldur %d0, [%x1, #1]" : "=w"(res) : "r"(buffer) : "memory");

  uint64_t expected = 0;
  std::memcpy(&expected, buffer + 1, 8);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, LdurS) {
  uint8_t buffer[12];
  for (int i = 0; i < 12; ++i) {
    buffer[i] = i;
  }
  uint32_t res = 0;

  // Load unscaled 32-bit vector register with offset 1
  asm volatile("ldur %s0, [%x1, #1]" : "=w"(res) : "r"(buffer) : "memory");

  uint32_t expected = 0;
  std::memcpy(&expected, buffer + 1, 4);
  EXPECT_EQ(res, expected);
}

// --- STP (Store Pair of Registers) Tests ---

TEST(Arm64InsnTest, StpQ) {
  alignas(16) uint8_t buffer[64];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  __uint128_t val2 = MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL);

  // STP signed immediate offset (16 bytes)
  asm volatile("stp %q0, %q1, [%x2, #16]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  __uint128_t read_val1 = 0;
  __uint128_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 16, 16);
  std::memcpy(&read_val2, buffer + 32, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);

  // STP pre-indexed
  std::memset(buffer, 0, sizeof(buffer));
  uint8_t* ptr = buffer;
  asm volatile("stp %q1, %q2, [%x0, #16]!" : "+r"(ptr) : "w"(val1), "w"(val2) : "memory");
  EXPECT_EQ(ptr, buffer + 16);
  std::memcpy(&read_val1, buffer + 16, 16);
  std::memcpy(&read_val2, buffer + 32, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);

  // STP post-indexed
  std::memset(buffer, 0, sizeof(buffer));
  ptr = buffer;
  asm volatile("stp %q1, %q2, [%x0], #32" : "+r"(ptr) : "w"(val1), "w"(val2) : "memory");
  EXPECT_EQ(ptr, buffer + 32);
  std::memcpy(&read_val1, buffer, 16);
  std::memcpy(&read_val2, buffer + 16, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

TEST(Arm64InsnTest, StpD) {
  alignas(8) uint8_t buffer[32];
  std::memset(buffer, 0, sizeof(buffer));
  uint64_t val1 = 0x1111'2222'3333'4444ULL;
  uint64_t val2 = 0x5555'6666'7777'8888ULL;

  // STP signed immediate offset (8 bytes)
  asm volatile("stp %d0, %d1, [%x2, #8]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  uint64_t read_val1 = 0;
  uint64_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 8, 8);
  std::memcpy(&read_val2, buffer + 16, 8);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

TEST(Arm64InsnTest, StpS) {
  alignas(4) uint8_t buffer[16];
  std::memset(buffer, 0, sizeof(buffer));
  uint32_t val1 = 0x1111'2222U;
  uint32_t val2 = 0x3333'4444U;

  // STP signed immediate offset (4 bytes)
  asm volatile("stp %s0, %s1, [%x2, #4]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  uint32_t read_val1 = 0;
  uint32_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 4, 4);
  std::memcpy(&read_val2, buffer + 8, 4);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

// --- STUR (Store Unscaled Register) Tests ---

TEST(Arm64InsnTest, SturQ) {
  alignas(16) uint8_t buffer[48];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);

  // Store unscaled with offset 1
  asm volatile("stur %q0, [%x1, #1]" ::"w"(val), "r"(buffer) : "memory");

  __uint128_t read_val = 0;
  std::memcpy(&read_val, buffer + 1, 16);
  EXPECT_EQ(read_val, val);
}

TEST(Arm64InsnTest, SturD) {
  uint8_t buffer[24];
  std::memset(buffer, 0, sizeof(buffer));
  uint64_t val = 0x1111'2222'3333'4444ULL;

  asm volatile("stur %d0, [%x1, #1]" ::"w"(val), "r"(buffer) : "memory");

  uint64_t read_val = 0;
  std::memcpy(&read_val, buffer + 1, 8);
  EXPECT_EQ(read_val, val);
}

TEST(Arm64InsnTest, SturS) {
  uint8_t buffer[12];
  std::memset(buffer, 0, sizeof(buffer));
  uint32_t val = 0x1111'2222U;

  asm volatile("stur %s0, [%x1, #1]" ::"w"(val), "r"(buffer) : "memory");

  uint32_t read_val = 0;
  std::memcpy(&read_val, buffer + 1, 4);
  EXPECT_EQ(read_val, val);
}

// --- STNP (Store Pair Non-temporal) Tests ---

TEST(Arm64InsnTest, StnpQ) {
  alignas(16) uint8_t buffer[64];
  std::memset(buffer, 0, sizeof(buffer));
  __uint128_t val1 = MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL);
  __uint128_t val2 = MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL);

  // STNP signed immediate offset (16 bytes)
  asm volatile("stnp %q0, %q1, [%x2, #16]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  __uint128_t read_val1 = 0;
  __uint128_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 16, 16);
  std::memcpy(&read_val2, buffer + 32, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

TEST(Arm64InsnTest, StnpD) {
  alignas(8) uint8_t buffer[32];
  std::memset(buffer, 0, sizeof(buffer));
  uint64_t val1 = 0x1111'2222'3333'4444ULL;
  uint64_t val2 = 0x5555'6666'7777'8888ULL;

  asm volatile("stnp %d0, %d1, [%x2, #8]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  uint64_t read_val1 = 0;
  uint64_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 8, 8);
  std::memcpy(&read_val2, buffer + 16, 8);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

TEST(Arm64InsnTest, StnpS) {
  alignas(4) uint8_t buffer[16];
  std::memset(buffer, 0, sizeof(buffer));
  uint32_t val1 = 0x1111'2222U;
  uint32_t val2 = 0x3333'4444U;

  asm volatile("stnp %s0, %s1, [%x2, #4]" ::"w"(val1), "w"(val2), "r"(buffer) : "memory");

  uint32_t read_val1 = 0;
  uint32_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 4, 4);
  std::memcpy(&read_val2, buffer + 8, 4);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

}  // namespace
