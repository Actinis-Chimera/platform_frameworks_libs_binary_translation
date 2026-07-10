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

// --- LDUR / STUR (Unscaled Offset Load/Store) ---

TEST(Arm64InsnTest, Ldur32) {
  constexpr auto kLdur32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldur %w0, [%x2, #-4]");
  uint32_t buf[2] = {0x1234'5678U, 0};
  EXPECT_EQ(kLdur32(0U, &buf[1]), 0x1234'5678U);
}

TEST(Arm64InsnTest, Ldur64) {
  constexpr auto kLdur64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldur %x0, [%x2, #-8]");
  uint64_t buf[2] = {0x1234'5678'9abc'def0ULL, 0};
  EXPECT_EQ(kLdur64(0ULL, &buf[1]), 0x1234'5678'9abc'def0ULL);
}

TEST(Arm64InsnTest, Ldurb) {
  constexpr auto kLdurb = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldurb %w0, [%x2, #-1]");
  uint8_t buf[4] = {0, 0, 0xab, 0};
  EXPECT_EQ(kLdurb(0U, &buf[3]), 0x0000'00abU);
}

TEST(Arm64InsnTest, Ldurh) {
  constexpr auto kLdurh = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldurh %w0, [%x2, #-2]");
  uint16_t buf[2] = {0xabcd, 0};
  EXPECT_EQ(kLdurh(0U, &buf[1]), 0x0000'abcdU);
}

TEST(Arm64InsnTest, Ldursb32) {
  constexpr auto kLdursb32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldursb %w0, [%x2, #-1]");
  int8_t buf[2] = {-10, 0};
  EXPECT_EQ(kLdursb32(0U, &buf[1]), static_cast<int8_t>(-10));
}

TEST(Arm64InsnTest, Ldursb64) {
  constexpr auto kLdursb64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldursb %x0, [%x2, #-1]");
  int8_t buf[2] = {-10, 0};
  EXPECT_EQ(kLdursb64(0ULL, &buf[1]), static_cast<int8_t>(-10));
}

TEST(Arm64InsnTest, Ldursh32) {
  constexpr auto kLdursh32 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldursh %w0, [%x2, #-2]");
  int16_t buf[2] = {-500, 0};
  EXPECT_EQ(kLdursh32(0U, &buf[1]), static_cast<int16_t>(-500));
}

TEST(Arm64InsnTest, Ldursh64) {
  constexpr auto kLdursh64 = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldursh %x0, [%x2, #-2]");
  int16_t buf[2] = {-500, 0};
  EXPECT_EQ(kLdursh64(0ULL, &buf[1]), static_cast<int16_t>(-500));
}

TEST(Arm64InsnTest, Ldursw) {
  constexpr auto kLdursw = ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY("ldursw %x0, [%x2, #-4]");
  int32_t buf[2] = {-123456, 0};
  EXPECT_EQ(kLdursw(0ULL, &buf[1]), static_cast<int32_t>(-123456));
}

TEST(Arm64InsnTest, Stur32) {
  constexpr auto kStur32 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stur %w0, [%x1, #-4]");
  uint32_t buf[2] = {0, 0};
  kStur32(0x1234'5678U, &buf[1]);
  EXPECT_EQ(buf[0], 0x1234'5678U);
}

TEST(Arm64InsnTest, Stur64) {
  constexpr auto kStur64 = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("stur %x0, [%x1, #-8]");
  uint64_t buf[2] = {0, 0};
  kStur64(0x1234'5678'9abc'def0ULL, &buf[1]);
  EXPECT_EQ(buf[0], 0x1234'5678'9abc'def0ULL);
}

TEST(Arm64InsnTest, Sturb) {
  constexpr auto kSturb = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("sturb %w0, [%x1, #-1]");
  uint8_t buf[2] = {0, 0};
  kSturb(0xabU, &buf[1]);
  EXPECT_EQ(buf[0], 0xabU);
}

TEST(Arm64InsnTest, Sturh) {
  constexpr auto kSturh = ASM_INSN_WRAP_VOID_RR_ARG_MEMORY("sturh %w0, [%x1, #-2]");
  uint16_t buf[2] = {0, 0};
  kSturh(0xabcdU, &buf[1]);
  EXPECT_EQ(buf[0], 0xabcdU);
}

}  // namespace
