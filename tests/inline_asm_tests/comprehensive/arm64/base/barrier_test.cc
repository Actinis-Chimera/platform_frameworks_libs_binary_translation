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

// --- BARRIER Instructions ---

TEST(Arm64InsnTest, Dmb_Sy) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb sy\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(42ULL), 42ULL);
}

TEST(Arm64InsnTest, Dmb_St) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb st\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(43ULL), 43ULL);
}

TEST(Arm64InsnTest, Dmb_Ld) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb ld\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(44ULL), 44ULL);
}

TEST(Arm64InsnTest, Dmb_Ish) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb ish\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(45ULL), 45ULL);
}

TEST(Arm64InsnTest, Dmb_Ishst) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb ishst\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(46ULL), 46ULL);
}

TEST(Arm64InsnTest, Dmb_Ishld) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb ishld\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(47ULL), 47ULL);
}

TEST(Arm64InsnTest, Dmb_Nsh) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb nsh\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(48ULL), 48ULL);
}

TEST(Arm64InsnTest, Dmb_Nshst) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb nshst\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(49ULL), 49ULL);
}

TEST(Arm64InsnTest, Dmb_Nshld) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb nshld\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(50ULL), 50ULL);
}

TEST(Arm64InsnTest, Dmb_Osh) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb osh\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(51ULL), 51ULL);
}

TEST(Arm64InsnTest, Dmb_Oshst) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb oshst\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(52ULL), 52ULL);
}

TEST(Arm64InsnTest, Dmb_Oshld) {
  constexpr auto kDmb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb oshld\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDmb(53ULL), 53ULL);
}

TEST(Arm64InsnTest, Dsb_Sy) {
  constexpr auto kDsb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dsb sy\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDsb(60ULL), 60ULL);
}

TEST(Arm64InsnTest, Dsb_Ish) {
  constexpr auto kDsb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dsb ish\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDsb(61ULL), 61ULL);
}

TEST(Arm64InsnTest, Dsb_Ishst) {
  constexpr auto kDsb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dsb ishst\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDsb(62ULL), 62ULL);
}

TEST(Arm64InsnTest, Dsb_Ishld) {
  constexpr auto kDsb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dsb ishld\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kDsb(63ULL), 63ULL);
}

TEST(Arm64InsnTest, Isb) {
  constexpr auto kIsb = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "isb\n\t"
      "mov %x0, %x1");
  EXPECT_EQ(kIsb(70ULL), 70ULL);
}

TEST(Arm64InsnTest, Dmb_ZeroImmediateSpecialCase) {
  constexpr auto kDmbZero = ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(
      "dmb #0\n\t"  // Special case in decoder.h.
      "mov %x0, %x1");
  EXPECT_EQ(kDmbZero(80ULL), 80ULL);
}

}  // namespace
