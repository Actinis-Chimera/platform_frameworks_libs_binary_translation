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

#include "utility.h"

namespace {

// --- CLS (Count Leading Sign bits) Tests ---

constexpr auto Cls8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.8b, %1.8b");
constexpr auto Cls16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.16b, %1.16b");
constexpr auto Cls4h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.4h, %1.4h");
constexpr auto Cls8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.8h, %1.8h");
constexpr auto Cls2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.2s, %1.2s");
constexpr auto Cls4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cls %0.4s, %1.4s");

TEST(Arm64InsnTest, Cls) {
  // CLS 8b
  EXPECT_EQ(Cls8b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0707'0707'0707'0707ULL, 0x0000'0000'0000'0000ULL));
  // CLS 16b
  EXPECT_EQ(Cls16b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0707'0707'0707'0707ULL, 0x0707'0707'0707'0707ULL));
  // CLS 8b
  EXPECT_EQ(Cls8b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0707'0707'0707'0707ULL, 0x0000'0000'0000'0000ULL));
  // CLS 16b
  EXPECT_EQ(Cls16b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0707'0707'0707'0707ULL, 0x0707'0707'0707'0707ULL));
  // CLS 16b
  EXPECT_EQ(Cls16b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0601'0000'0000'0102ULL, 0x0601'0000'0000'0102ULL));
  // CLS 8h
  EXPECT_EQ(Cls8h(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0006'0000'0000'0001ULL, 0x0006'0000'0000'0001ULL));
  // CLS 4s
  EXPECT_EQ(Cls4s(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0000'0006'0000'0000ULL, 0x0000'0006'0000'0000ULL));
  // CLS 8b
  EXPECT_EQ(Cls8b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0601'0000'0000'0102ULL, 0x0000'0000'0000'0000ULL));
  // CLS 4h
  EXPECT_EQ(Cls4h(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0006'0000'0000'0001ULL, 0x0000'0000'0000'0000ULL));
  // CLS 2s
  EXPECT_EQ(Cls2s(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0000'0006'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

// --- CLZ (Count Leading Zeros) Tests ---

constexpr auto Clz8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.8b, %1.8b");
constexpr auto Clz16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.16b, %1.16b");
constexpr auto Clz4h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.4h, %1.4h");
constexpr auto Clz8h = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.8h, %1.8h");
constexpr auto Clz2s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.2s, %1.2s");
constexpr auto Clz4s = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("clz %0.4s, %1.4s");

TEST(Arm64InsnTest, Clz) {
  // CLZ 8b
  EXPECT_EQ(Clz8b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0808'0808'0808'0808ULL, 0x0000'0000'0000'0000ULL));
  // CLZ 16b
  EXPECT_EQ(Clz16b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0808'0808'0808'0808ULL, 0x0808'0808'0808'0808ULL));
  // CLZ 8b
  EXPECT_EQ(Clz8b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CLZ 16b
  EXPECT_EQ(Clz16b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CLZ 16b
  EXPECT_EQ(Clz16b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0702'0101'0000'0000ULL, 0x0000'0000'0101'0203ULL));
  // CLZ 8h
  EXPECT_EQ(Clz8h(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0007'0001'0000'0000ULL, 0x0000'0000'0001'0002ULL));
  // CLZ 4s
  EXPECT_EQ(Clz4s(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0000'0007'0000'0000ULL, 0x0000'0000'0000'0001ULL));
  // CLZ 8b
  EXPECT_EQ(Clz8b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0702'0101'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CLZ 4h
  EXPECT_EQ(Clz4h(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0007'0001'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CLZ 2s
  EXPECT_EQ(Clz2s(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0000'0007'0000'0000ULL, 0x0000'0000'0000'0000ULL));
}

// --- CNT (Population Count) Tests ---

constexpr auto Cnt8b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cnt %0.8b, %1.8b");
constexpr auto Cnt16b = ASM_INSN_WRAP_FUNC_W_RES_W_ARG("cnt %0.16b, %1.16b");

TEST(Arm64InsnTest, Cnt) {
  // CNT 8b
  EXPECT_EQ(Cnt8b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CNT 16b
  EXPECT_EQ(Cnt16b(MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL)),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0000'0000'0000'0000ULL));
  // CNT 8b
  EXPECT_EQ(Cnt8b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0808'0808'0808'0808ULL, 0x0000'0000'0000'0000ULL));
  // CNT 16b
  EXPECT_EQ(Cnt16b(MakeUInt128(0xffff'ffff'ffff'ffffULL, 0xffff'ffff'ffff'ffffULL)),
            MakeUInt128(0x0808'0808'0808'0808ULL, 0x0808'0808'0808'0808ULL));
  // CNT 16b
  EXPECT_EQ(Cnt16b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0103'0305'0305'0507ULL, 0x0705'0503'0503'0301ULL));
  // CNT 8b
  EXPECT_EQ(Cnt8b(MakeUInt128(0x0123'4567'89ab'cdefULL, 0xfedc'ba98'7654'3210ULL)),
            MakeUInt128(0x0103'0305'0305'0507ULL, 0x0000'0000'0000'0000ULL));

  EXPECT_EQ(Cnt16b(MakeUInt128(0x9835'4848'7562'5298ULL, 0x7524'2387'3077'5595ULL)),
            MakeUInt128(0x0304'0202'0503'0303ULL, 0x0502'0304'0206'0404ULL));
}

}  // namespace
