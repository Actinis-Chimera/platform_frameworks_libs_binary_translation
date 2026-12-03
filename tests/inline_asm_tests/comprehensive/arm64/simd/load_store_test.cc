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

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

// --- LDP (Load Pair of Registers) Tests ---

TEST(Arm64InsnTest, LdpQ) {
  alignas(16) uint64_t buffer[] = {0x1111'2222'3333'4444ULL,
                                   0x5555'6666'7777'8888ULL,
                                   0x9999'aaaa'bbbb'ccccULL,
                                   0xdddd'eeee'ffff'0000ULL,
                                   0xaaaa'bbbb'cccc'ddddULL,
                                   0x1234'5678'9abc'def0ULL};

  // LDP standard offset (0 bytes)
  constexpr auto LdpQ = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %q0, %q1, [%x2]", ("memory"));
  auto [res1, res2] = LdpQ(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(res1, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
  EXPECT_EQ(res2, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));

  // LDP signed immediate offset (16 bytes)
  constexpr auto LdpQOffset16 =
      ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %q0, %q1, [%x2, #16]", ("memory"));
  auto [res1_off, res2_off] = LdpQOffset16(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(res1_off, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(res2_off, MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0x1234'5678'9abc'def0ULL));

  // LDP pre-indexed
  constexpr auto LdpQPreIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %q0, %q1, [%x2, #16]!", ("memory"));
  auto [res1_pre, res2_pre, ptr_pre] = LdpQPreIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(res1_pre, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(res2_pre, MakeUInt128(0xaaaa'bbbb'cccc'ddddULL, 0x1234'5678'9abc'def0ULL));
  EXPECT_EQ(reinterpret_cast<uint64_t*>(ptr_pre), buffer + 2);

  // LDP post-indexed
  constexpr auto LdpQPostIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %q0, %q1, [%x2], #32", ("memory"));
  auto [res1_post, res2_post, ptr_post] = LdpQPostIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(res1_post, MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
  EXPECT_EQ(res2_post, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
  EXPECT_EQ(reinterpret_cast<uint64_t*>(ptr_post), buffer + 4);
}

TEST(Arm64InsnTest, LdpD) {
  alignas(8) uint64_t buffer[6] = {0x1111'2222'3333'4444ULL,
                                   0x5555'6666'7777'8888ULL,
                                   0x9999'aaaa'bbbb'ccccULL,
                                   0xdddd'eeee'ffff'0000ULL,
                                   0xaaaa'bbbb'cccc'ddddULL,
                                   0x1234'5678'9abc'def0ULL};

  // LDP standard offset
  constexpr auto LdpD = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %d0, %d1, [%x2]", ("memory"));
  auto [res1, res2] = LdpD(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint64_t>(res1), 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(static_cast<uint64_t>(res2), 0x5555'6666'7777'8888ULL);

  // LDP signed immediate offset (8 bytes)
  constexpr auto LdpDOffset8 =
      ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %d0, %d1, [%x2, #8]", ("memory"));
  auto [res1_off, res2_off] = LdpDOffset8(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint64_t>(res1_off), 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(static_cast<uint64_t>(res2_off), 0x9999'aaaa'bbbb'ccccULL);

  // LDP pre-indexed
  constexpr auto LdpDPreIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %d0, %d1, [%x2, #8]!", ("memory"));
  auto [res1_pre, res2_pre, ptr_pre] = LdpDPreIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint64_t>(res1_pre), 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(static_cast<uint64_t>(res2_pre), 0x9999'aaaa'bbbb'ccccULL);
  EXPECT_EQ(reinterpret_cast<uint64_t*>(ptr_pre), buffer + 1);

  // LDP post-indexed
  constexpr auto LdpDPostIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %d0, %d1, [%x2], #16", ("memory"));
  auto [res1_post, res2_post, ptr_post] = LdpDPostIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint64_t>(res1_post), 0x1111'2222'3333'4444ULL);
  EXPECT_EQ(static_cast<uint64_t>(res2_post), 0x5555'6666'7777'8888ULL);
  EXPECT_EQ(reinterpret_cast<uint64_t*>(ptr_post), buffer + 2);
}

TEST(Arm64InsnTest, LdpS) {
  alignas(4) uint32_t buffer[6] = {
      0x1111'2222U, 0x3333'4444U, 0x5555'6666U, 0x7777'8888U, 0xaaaa'bbbbU, 0xcccc'ddddU};

  // LDP standard offset
  constexpr auto LdpS = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %s0, %s1, [%x2]", ("memory"));
  auto [res1, res2] = LdpS(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint32_t>(res1), 0x1111'2222U);
  EXPECT_EQ(static_cast<uint32_t>(res2), 0x3333'4444U);

  // LDP signed immediate offset (4 bytes)
  constexpr auto LdpSOffset4 =
      ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldp %s0, %s1, [%x2, #4]", ("memory"));
  auto [res1_off, res2_off] = LdpSOffset4(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint32_t>(res1_off), 0x3333'4444U);
  EXPECT_EQ(static_cast<uint32_t>(res2_off), 0x5555'6666U);

  // LDP pre-indexed
  constexpr auto LdpSPreIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %s0, %s1, [%x2, #4]!", ("memory"));
  auto [res1_pre, res2_pre, ptr_pre] = LdpSPreIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint32_t>(res1_pre), 0x3333'4444U);
  EXPECT_EQ(static_cast<uint32_t>(res2_pre), 0x5555'6666U);
  EXPECT_EQ(reinterpret_cast<uint32_t*>(ptr_pre), buffer + 1);

  // LDP post-indexed
  constexpr auto LdpSPostIndex =
      ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER("ldp %s0, %s1, [%x2], #8", ("memory"));
  auto [res1_post, res2_post, ptr_post] = LdpSPostIndex(reinterpret_cast<uint64_t>(buffer));
  EXPECT_EQ(static_cast<uint32_t>(res1_post), 0x1111'2222U);
  EXPECT_EQ(static_cast<uint32_t>(res2_post), 0x3333'4444U);
  EXPECT_EQ(reinterpret_cast<uint32_t*>(ptr_post), buffer + 2);
}

// --- LDUR (Load Unscaled Register) Tests ---

TEST(Arm64InsnTest, LdurQ) {
  alignas(16) uint8_t buffer[48];
  for (int i = 0; i < 48; ++i) {
    buffer[i] = i;
  }

  // Load unscaled 128-bit vector register with an unaligned offset of 1 byte
  constexpr auto LdurQ = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ldur %q0, [%x1, #1]", ("memory"));
  __uint128_t res = LdurQ(reinterpret_cast<uint64_t>(buffer));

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

  // Load unscaled 64-bit vector register with offset 1
  constexpr auto LdurD = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ldur %d0, [%x1, #1]", ("memory"));
  uint64_t res = static_cast<uint64_t>(LdurD(reinterpret_cast<uint64_t>(buffer)));

  uint64_t expected = 0;
  std::memcpy(&expected, buffer + 1, 8);
  EXPECT_EQ(res, expected);
}

TEST(Arm64InsnTest, LdurS) {
  uint8_t buffer[12];
  for (int i = 0; i < 12; ++i) {
    buffer[i] = i;
  }

  // Load unscaled 32-bit vector register with offset 1
  constexpr auto LdurS = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ldur %s0, [%x1, #1]", ("memory"));
  uint32_t res = static_cast<uint32_t>(LdurS(reinterpret_cast<uint64_t>(buffer)));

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
  constexpr auto StpQOffset16 = ASM_INSN_WRAP_VOID_RWW_ARG("stp %q1, %q2, [%x0, #16]");
  StpQOffset16(buffer, val1, val2);

  __uint128_t read_val1 = 0;
  __uint128_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 16, 16);
  std::memcpy(&read_val2, buffer + 32, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);

  // STP pre-indexed
  std::memset(buffer, 0, sizeof(buffer));
  uint8_t* ptr = buffer;
  constexpr auto StpQPreIndex = ASM_INSN_WRAP_VOID_R_INOUT_WW_ARG("stp %q1, %q2, [%x0, #16]!");
  StpQPreIndex(ptr, val1, val2);
  EXPECT_EQ(ptr, buffer + 16);
  std::memcpy(&read_val1, buffer + 16, 16);
  std::memcpy(&read_val2, buffer + 32, 16);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);

  // STP post-indexed
  std::memset(buffer, 0, sizeof(buffer));
  ptr = buffer;
  constexpr auto StpQPostIndex = ASM_INSN_WRAP_VOID_R_INOUT_WW_ARG("stp %q1, %q2, [%x0], #32");
  StpQPostIndex(ptr, val1, val2);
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
  constexpr auto StpDOffset8 = ASM_INSN_WRAP_VOID_RWW_ARG("stp %d1, %d2, [%x0, #8]");
  StpDOffset8(buffer, val1, val2);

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
  constexpr auto StpSOffset4 = ASM_INSN_WRAP_VOID_RWW_ARG("stp %s1, %s2, [%x0, #4]");
  StpSOffset4(buffer, val1, val2);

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
  constexpr auto SturQ = ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER("stur %q0, [%x1, #1]", ("memory"));
  SturQ(val, reinterpret_cast<uint64_t>(buffer));

  __uint128_t read_val = 0;
  std::memcpy(&read_val, buffer + 1, 16);
  EXPECT_EQ(read_val, val);
}

TEST(Arm64InsnTest, SturD) {
  uint8_t buffer[24];
  std::memset(buffer, 0, sizeof(buffer));
  uint64_t val = 0x1111'2222'3333'4444ULL;

  constexpr auto SturD = ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER("stur %d0, [%x1, #1]", ("memory"));
  SturD(val, reinterpret_cast<uint64_t>(buffer));

  uint64_t read_val = 0;
  std::memcpy(&read_val, buffer + 1, 8);
  EXPECT_EQ(read_val, val);
}

TEST(Arm64InsnTest, SturS) {
  uint8_t buffer[12];
  std::memset(buffer, 0, sizeof(buffer));
  uint32_t val = 0x1111'2222U;

  constexpr auto SturS = ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER("stur %s0, [%x1, #1]", ("memory"));
  SturS(val, reinterpret_cast<uint64_t>(buffer));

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
  constexpr auto StnpQOffset16 = ASM_INSN_WRAP_VOID_RWW_ARG("stnp %q1, %q2, [%x0, #16]");
  StnpQOffset16(buffer, val1, val2);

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

  constexpr auto StnpDOffset8 = ASM_INSN_WRAP_VOID_RWW_ARG("stnp %d1, %d2, [%x0, #8]");
  StnpDOffset8(buffer, val1, val2);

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

  constexpr auto StnpSOffset4 = ASM_INSN_WRAP_VOID_RWW_ARG("stnp %s1, %s2, [%x0, #4]");
  StnpSOffset4(buffer, val1, val2);

  uint32_t read_val1 = 0;
  uint32_t read_val2 = 0;
  std::memcpy(&read_val1, buffer + 4, 4);
  std::memcpy(&read_val2, buffer + 8, 4);
  EXPECT_EQ(read_val1, val1);
  EXPECT_EQ(read_val2, val2);
}

TEST(Arm64InsnTest, LdrQRegisterOffset) {
  alignas(16) uint64_t buffer[] = {
      0x1111'2222'3333'4444ULL,
      0x5555'6666'7777'8888ULL,
      0x9999'aaaa'bbbb'ccccULL,
      0xdddd'eeee'ffff'0000ULL,
  };

  constexpr auto kLdrQRegOffset =
      ASM_INSN_WRAP_FUNC_W_RES_RR_CLOBBER("ldr %q0, [%x1, %x2]", ("memory"));

  // Load from buffer with offset 16 (0x10) -> vector register q0 loaded with second half of buffer
  __uint128_t res = kLdrQRegOffset(reinterpret_cast<uint64_t>(buffer), 16);
  EXPECT_EQ(res, MakeUInt128(0x9999'aaaa'bbbb'ccccULL, 0xdddd'eeee'ffff'0000ULL));
}

TEST(Arm64InsnTest, Ld1SingleStructureLane0B) {
  uint8_t val = 0xabU;
  constexpr auto kLd1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.b}[0], [%x1]", ("memory"));
  __uint128_t res = kLd1(reinterpret_cast<uint64_t>(&val), 0ULL);
  EXPECT_EQ(static_cast<uint8_t>(res & 0xffU), 0xabU);
}

TEST(Arm64InsnTest, Ld1SingleStructureLane1H) {
  uint16_t val = 0x1234U;
  constexpr auto kLd1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.h}[1], [%x1]", ("memory"));
  __uint128_t res = kLd1(reinterpret_cast<uint64_t>(&val), 0ULL);
  EXPECT_EQ(static_cast<uint16_t>((static_cast<uint64_t>(res) >> 16) & 0xffffU), 0x1234U);
}

TEST(Arm64InsnTest, Ld1SingleStructureLane2S) {
  uint32_t val = 0x8765'4321U;
  constexpr auto kLd1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.s}[2], [%x1]", ("memory"));
  __uint128_t res = kLd1(reinterpret_cast<uint64_t>(&val), 0ULL);
  // v0.s[2] corresponds to bits [95:64] (lower 32 bits of res >> 64)
  EXPECT_EQ(static_cast<uint32_t>(res >> 64), 0x8765'4321U);
}

TEST(Arm64InsnTest, Ld1SingleStructureLane1D) {
  uint64_t val = 0xdead'beef'0123'4567ULL;
  constexpr auto kLd1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.d}[1], [%x1]", ("memory"));
  __uint128_t res = kLd1(reinterpret_cast<uint64_t>(&val), 0ULL);
  EXPECT_EQ(static_cast<uint64_t>(res >> 64), 0xdead'beef'0123'4567ULL);
}

TEST(Arm64InsnTest, Ld1rReplicate4S) {
  uint32_t val = 0x1234'5678U;
  constexpr auto kLd1r = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ld1r {%0.4s}, [%x1]", ("memory"));
  __uint128_t res = kLd1r(reinterpret_cast<uint64_t>(&val));
  EXPECT_EQ(res, MakeUInt128(0x1234'5678'1234'5678ULL, 0x1234'5678'1234'5678ULL));
}

TEST(Arm64InsnTest, St1SingleStructureLane1S) {
  alignas(16) uint32_t buffer[4] = {0};
  static constexpr __uint128_t arg = MakeUInt128(0x9999'8888'0000'0000ULL, 0x0ULL);
  constexpr auto kSt1 = ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER("st1 {%1.s}[1], [%x0]", ("memory"));
  kSt1(reinterpret_cast<uintptr_t>(buffer), arg);
  // Lane 1 of arg (0x9999'8888U) is written to memory address at buffer[0]
  EXPECT_EQ(buffer[0], 0x9999'8888U);
}

// --- SIMD/FP LDR (literal) Tests ---
// Disabled for VIXL simulator mode because VIXL's MacroAssembler interpreter
// (utility-emu-impl.h) parses assembly strings by mapping instruction tokens to
// MacroAssembler C++ methods, and does not support GNU assembler directives
// (.word, .quad, .align) inside instruction wrapper macros.

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdrLiteralS)) {
  constexpr auto kLdrS = ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(
      "ldr %s0, 1f\n\t"
      "b 2f\n\t"
      ".align 4\n\t"
      "1: .word 0x12345678\n\t"
      "2:\n\t",
      ("memory"));
  EXPECT_EQ(static_cast<uint32_t>(kLdrS()), 0x1234'5678U);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdrLiteralD)) {
  constexpr auto kLdrD = ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(
      "ldr %d0, 1f\n\t"
      "b 2f\n\t"
      ".align 4\n\t"
      "1: .quad 0x123456789abcdef0\n\t"
      "2:\n\t",
      ("memory"));
  EXPECT_EQ(static_cast<uint64_t>(kLdrD()), 0x1234'5678'9abc'def0ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(LdrLiteralQ)) {
  constexpr auto kLdrQ = ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(
      "ldr %q0, 1f\n\t"
      "b 2f\n\t"
      ".align 4\n\t"
      "1: .quad 0x1111222233334444, 0x5555666677778888\n\t"
      "2:\n\t",
      ("memory"));
  EXPECT_EQ(kLdrQ(), MakeUInt128(0x1111'2222'3333'4444ULL, 0x5555'6666'7777'8888ULL));
}

}  // namespace
