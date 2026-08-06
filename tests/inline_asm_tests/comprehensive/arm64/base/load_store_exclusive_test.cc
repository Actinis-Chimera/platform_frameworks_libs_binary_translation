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
#include <tuple>

#include "gtest/gtest.h"
#include "utility.h"

#if !defined(BERBERIS_EMULATION_TEST)
#include <arm_acle.h>
#endif

namespace {

#if defined(VIXL_INCLUDE_SIMULATOR_AARCH64)
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#else
#define VIXL_TEST_DISABLE(name) name
#endif

// --- LDXR and STXR (Load/Store Exclusive Register) ---

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxr_Stxr_64)) {
  constexpr auto kLdxr64 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxr %x0, [%x2]");
  constexpr auto kStxr64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxr %w0, %x1, [%x2]");
  uint64_t val = 0x1122'3344'5566'7788ULL;

  EXPECT_EQ(kLdxr64(0ULL, &val), 0x1122'3344'5566'7788ULL);
  EXPECT_EQ(kStxr64(0xaabb'ccdd'1234'5678ULL, &val), 0U);
  EXPECT_EQ(val, 0xaabb'ccdd'1234'5678ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxr_Stxr_32)) {
  constexpr auto kLdxr32 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxr %w0, [%x2]");
  constexpr auto kStxr32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxr %w0, %w1, [%x2]");
  uint32_t val = 0x1234'5678U;

  EXPECT_EQ(kLdxr32(0U, &val), 0x1234'5678ULL);
  EXPECT_EQ(kStxr32(0xdead'beefU, &val), 0U);
  EXPECT_EQ(val, 0xdead'beefU);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxrb_Stxrb)) {
  constexpr auto kLdxrb = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxrb %w0, [%x2]");
  constexpr auto kStxrb =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxrb %w0, %w1, [%x2]");
  uint8_t val = 0x55U;

  EXPECT_EQ(kLdxrb(0U, &val), 0x55ULL);
  EXPECT_EQ(kStxrb(0xaaU, &val), 0U);
  EXPECT_EQ(val, 0xaaU);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxrh_Stxrh)) {
  constexpr auto kLdxrh = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxrh %w0, [%x2]");
  constexpr auto kStxrh =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxrh %w0, %w1, [%x2]");
  uint16_t val = 0x1234U;

  EXPECT_EQ(kLdxrh(0U, &val), 0x1234ULL);
  EXPECT_EQ(kStxrh(0x5678U, &val), 0U);
  EXPECT_EQ(val, 0x5678U);
}

// --- CLREX (Clear Exclusive) ---

TEST(Arm64InsnTest, Ldxr_Clrex_Stxr_64) {
  constexpr auto kLdxr64 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxr %x0, [%x2]");
  constexpr auto kClrex = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "clrex\n\t"
      "mov %x0, %x1");
  constexpr auto kStxr64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxr %w0, %x1, [%x2]");
  uint64_t val = 0x1122'3344'5566'7788ULL;

  EXPECT_EQ(kLdxr64(0ULL, &val), 0x1122'3344'5566'7788ULL);
  EXPECT_EQ(kClrex(42ULL), 42ULL);
  EXPECT_EQ(kStxr64(0xaabb'ccdd'1234'5678ULL, &val), 1U);
  EXPECT_EQ(val, 0x1122'3344'5566'7788ULL);
}

TEST(Arm64InsnTest, Ldxr_Clrex_Stxr_32) {
  constexpr auto kLdxr32 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldxr %w0, [%x2]");
  constexpr auto kClrex = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "clrex\n\t"
      "mov %x0, %x1");
  constexpr auto kStxr32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stxr %w0, %w1, [%x2]");
  uint32_t val = 0x1234'5678U;

  EXPECT_EQ(kLdxr32(0U, &val), 0x1234'5678ULL);
  EXPECT_EQ(kClrex(42ULL), 42ULL);
  EXPECT_EQ(kStxr32(0xdead'beefU, &val), 1U);
  EXPECT_EQ(val, 0x1234'5678U);
}

// --- LDAXR and STLXR (Load-Acquire / Store-Release Exclusive Register) ---

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxr_Stlxr_64)) {
  constexpr auto kLdaxr64 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldaxr %x0, [%x2]");
  constexpr auto kStlxr64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stlxr %w0, %x1, [%x2]");
  uint64_t val = 0x9988'7766'5544'3322ULL;

  EXPECT_EQ(kLdaxr64(0ULL, &val), 0x9988'7766'5544'3322ULL);
  EXPECT_EQ(kStlxr64(0x1122'3344'5566'7788ULL, &val), 0U);
  EXPECT_EQ(val, 0x1122'3344'5566'7788ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxr_Stlxr_32)) {
  constexpr auto kLdaxr32 = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldaxr %w0, [%x2]");
  constexpr auto kStlxr32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stlxr %w0, %w1, [%x2]");
  uint32_t val = 0xaabb'ccddU;

  EXPECT_EQ(kLdaxr32(0U, &val), 0xaabb'ccddULL);
  EXPECT_EQ(kStlxr32(0x8765'4321U, &val), 0U);
  EXPECT_EQ(val, 0x8765'4321U);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxrb_Stlxrb)) {
  constexpr auto kLdaxrb = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldaxrb %w0, [%x2]");
  constexpr auto kStlxrb =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stlxrb %w0, %w1, [%x2]");
  uint8_t val = 0x33U;

  EXPECT_EQ(kLdaxrb(0U, &val), 0x33ULL);
  EXPECT_EQ(kStlxrb(0xccU, &val), 0U);
  EXPECT_EQ(val, 0xccU);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxrh_Stlxrh)) {
  constexpr auto kLdaxrh = ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("ldaxrh %w0, [%x2]");
  constexpr auto kStlxrh =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY("stlxrh %w0, %w1, [%x2]");
  uint16_t val = 0x4321U;

  EXPECT_EQ(kLdaxrh(0U, &val), 0x4321ULL);
  EXPECT_EQ(kStlxrh(0x8899U, &val), 0U);
  EXPECT_EQ(val, 0x8899U);
}

// --- LDXP and STXP (Load/Store Exclusive Pair) ---

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxp_Stxp_64)) {
  constexpr auto kLdxp64 =
      ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY("ldxp %x0, %x1, [%x2]");
  constexpr auto kStxp64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY("stxp %w0, %x1, %x2, [%x3]");
  uint64_t buf[2] = {0x1111'1111'1111'1111ULL, 0x2222'2222'2222'2222ULL};

  EXPECT_EQ(kLdxp64(buf),
            (std::tuple<uint64_t, uint64_t>{0x1111'1111'1111'1111ULL, 0x2222'2222'2222'2222ULL}));
  EXPECT_EQ(kStxp64(0x3333'3333'3333'3333ULL, 0x4444'4444'4444'4444ULL, buf), 0U);
  EXPECT_EQ(buf[0], 0x3333'3333'3333'3333ULL);
  EXPECT_EQ(buf[1], 0x4444'4444'4444'4444ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldxp_Stxp_32)) {
  constexpr auto kLdxp32 =
      ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY("ldxp %w0, %w1, [%x2]");
  constexpr auto kStxp32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY("stxp %w0, %w1, %w2, [%x3]");
  uint32_t buf[2] = {0x1234'5678U, 0x8765'4321U};

  EXPECT_EQ(kLdxp32(buf), (std::tuple<uint64_t, uint64_t>{0x1234'5678ULL, 0x8765'4321ULL}));
  EXPECT_EQ(kStxp32(0xaaaa'bbbbU, 0xcccc'ddddU, buf), 0U);
  EXPECT_EQ(buf[0], 0xaaaa'bbbbU);
  EXPECT_EQ(buf[1], 0xcccc'ddddU);
}

// --- LDAXP and STLXP (Load-Acquire / Store-Release Exclusive Pair) ---

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxp_Stlxp_64)) {
  constexpr auto kLdaxp64 =
      ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY("ldaxp %x0, %x1, [%x2]");
  constexpr auto kStlxp64 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY("stlxp %w0, %x1, %x2, [%x3]");
  uint64_t buf[2] = {0xfeed'beef'1111'1111ULL, 0xfeed'beef'2222'2222ULL};

  EXPECT_EQ(kLdaxp64(buf),
            (std::tuple<uint64_t, uint64_t>{0xfeed'beef'1111'1111ULL, 0xfeed'beef'2222'2222ULL}));
  EXPECT_EQ(kStlxp64(0x9999'8888'7777'6666ULL, 0x5555'4444'3333'2222ULL, buf), 0U);
  EXPECT_EQ(buf[0], 0x9999'8888'7777'6666ULL);
  EXPECT_EQ(buf[1], 0x5555'4444'3333'2222ULL);
}

TEST(Arm64InsnTest, VIXL_TEST_DISABLE(Ldaxp_Stlxp_32)) {
  constexpr auto kLdaxp32 =
      ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY("ldaxp %w0, %w1, [%x2]");
  constexpr auto kStlxp32 =
      ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY("stlxp %w0, %w1, %w2, [%x3]");
  uint32_t buf[2] = {0x1111'2222U, 0x3333'4444U};

  EXPECT_EQ(kLdaxp32(buf), (std::tuple<uint64_t, uint64_t>{0x1111'2222ULL, 0x3333'4444ULL}));
  EXPECT_EQ(kStlxp32(0x5555'6666U, 0x7777'8888U, buf), 0U);
  EXPECT_EQ(buf[0], 0x5555'6666U);
  EXPECT_EQ(buf[1], 0x7777'8888U);
}

}  // namespace
