/*
 * Copyright (C) 2019 The Android Open Source Project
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
#include <initializer_list>
#include <limits>

#include "utility.h"

namespace {

TEST(Arm64InsnTest, Load1FourI8x8) {
  static constexpr uint64_t arg[4] = {
      0x9523'6884'8309'9930ULL,
      0x2757'4199'1646'3841ULL,
      0x4270'7798'8708'8742ULL,
      0x2927'7053'8912'2717ULL,
  };
  constexpr auto Ld1_4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld1 {v0.8b-v3.8b}, [%x4]\n\t"
      "mov %0.16b, v0.16b\n\t"
      "mov %1.16b, v1.16b\n\t"
      "mov %2.16b, v2.16b\n\t"
      "mov %3.16b, v3.16b",
      ("v0", "v1", "v2", "v3", "memory"));
  auto [res0, res1, res2, res3] = Ld1_4(reinterpret_cast<uintptr_t>(arg));
  ASSERT_EQ(res0, static_cast<__uint128_t>(arg[0]));
  ASSERT_EQ(res1, static_cast<__uint128_t>(arg[1]));
  ASSERT_EQ(res2, static_cast<__uint128_t>(arg[2]));
  ASSERT_EQ(res3, static_cast<__uint128_t>(arg[3]));
}

TEST(Arm64InsnTest, Load1OneI8x8) {
  static constexpr uint64_t arg = 0x8867'9158'9690'4956ULL;
  constexpr auto Ld1 = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ld1 {%0.8b}, [%x1]", ("memory"));
  ASSERT_EQ(Ld1(reinterpret_cast<uintptr_t>(&arg)), arg);
}

TEST(Arm64InsnTest, Load1OnePostIndexReg) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x4884'7610'0556'4018ULL, 0x2423'9219'2695'0620ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_INOUT_R_ARG_CLOBBER("ld1 {%0.16b}, [%x1], %x2", ("memory"));
  auto [res_val, res_addr] = Ld1(reinterpret_cast<uintptr_t>(&arg), static_cast<uint64_t>(32U));
  ASSERT_EQ(res_val, arg);
  ASSERT_EQ(res_addr, reinterpret_cast<uint64_t>(&arg) + 32);
}

TEST(Arm64InsnTest, Load1ReplicateInt8x8) {
  static constexpr uint8_t mem = 0x81U;
  constexpr auto Ld1r = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ld1r {%0.8b}, [%x1]", ("memory"));
  __uint128_t res = Ld1r(reinterpret_cast<uintptr_t>(&mem));
  ASSERT_EQ(res, MakeUInt128(0x8181'8181'8181'8181ULL, 0U));
}

TEST(Arm64InsnTest, Load1ThreeI8x8) {
  static constexpr uint64_t arg[3] = {
      0x3415'3545'8428'3376ULL, 0x4378'1119'8855'6318ULL, 0x7777'9253'7201'1667ULL};
  constexpr auto Ld1_3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld1 {v0.8b-v2.8b}, [%x3]\n\t"
      "mov %0.16b, v0.16b\n\t"
      "mov %1.16b, v1.16b\n\t"
      "mov %2.16b, v2.16b",
      ("v0", "v1", "v2", "memory"));
  auto [res0, res1, res2] = Ld1_3(reinterpret_cast<uintptr_t>(arg));
  ASSERT_EQ(res0, static_cast<__uint128_t>(arg[0]));
  ASSERT_EQ(res1, static_cast<__uint128_t>(arg[1]));
  ASSERT_EQ(res2, static_cast<__uint128_t>(arg[2]));
}

TEST(Arm64InsnTest, Load1TwoPostIndex) {
  __uint128_t op0 = MakeUInt128(0x5499'1198'8183'4797ULL, 0x0507'9227'9689'2589ULL);
  __uint128_t op1 = MakeUInt128(0x0511'8548'0744'6237ULL, 0x6691'3686'7228'7489ULL);
  __uint128_t array[] = {
      op0,
      op1,
  };
  __uint128_t* addr_ptr = &array[0];
  // The "memory" below ensures that the array contents are up to date.  Without it, the
  // compiler might decide to initialize the array after the asm statement.
  //
  // We hardcode SIMD registers v0 and v1 below because there is no other way to express
  // consecutive registers, which in turn requires the mov instructions to retrieve the
  // loaded values into res0 and res1.
  constexpr auto Ld1 = ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER(
      "ld1 {v0.16b, v1.16b}, [%x2], #32\n\t"
      "mov %0.16b, v0.16b\n\t"
      "mov %1.16b, v1.16b",
      ("v0", "v1", "memory"));
  auto [res0, res1, next_addr] = Ld1(reinterpret_cast<uintptr_t>(addr_ptr));
  __uint128_t* addr = reinterpret_cast<__uint128_t*>(next_addr);

  ASSERT_EQ(res0, op0);
  ASSERT_EQ(res1, op1);
  ASSERT_EQ(addr, &array[2]);
}

TEST(Arm64InsnTest, Load2MultipleInt8x8) {
  static constexpr uint8_t mem[] = {0x02,
                                    0x16,
                                    0x91,
                                    0x83,
                                    0x37,
                                    0x23,
                                    0x68,
                                    0x03,
                                    0x99,
                                    0x02,
                                    0x79,
                                    0x31,
                                    0x60,
                                    0x64,
                                    0x20,
                                    0x43};
  constexpr auto Ld2 = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(
      "ld2 {v0.8b, v1.8b}, [%x2]\n\t"
      "mov %0.16b, v0.16b\n\t"
      "mov %1.16b, v1.16b",
      ("v0", "v1", "memory"));
  auto [res0, res1] = Ld2(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[2] = {res0, res1};
  ASSERT_EQ(res[0], MakeUInt128(0x2060'7999'6837'9102ULL, 0U));
  ASSERT_EQ(res[1], MakeUInt128(0x4364'3102'0323'8316ULL, 0U));
}

TEST(Arm64InsnTest, Load2ReplicateInt16x8) {
  static constexpr uint16_t mem[] = {0x7904, 0x8715};
  constexpr auto Ld2r = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(
      "ld2r {v6.8h, v7.8h}, [%x2]\n\t"
      "mov %0.16b, v6.16b\n\t"
      "mov %1.16b, v7.16b",
      ("v6", "v7", "memory"));
  auto [res0, res1] = Ld2r(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[2] = {res0, res1};
  ASSERT_EQ(res[0], MakeUInt128(0x7904'7904'7904'7904ULL, 0x7904'7904'7904'7904ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8715'8715'8715'8715ULL, 0x8715'8715'8715'8715ULL));
}

TEST(Arm64InsnTest, Load3MultipleInt16x4) {
  static constexpr uint16_t mem[3 * 4] = {0x2069,
                                          0x6535,
                                          0x3863,
                                          0x9644,
                                          0x3225,
                                          0x3883,
                                          0x2752,
                                          0x2499,
                                          0x6059,
                                          0x8697,
                                          0x4759,
                                          0x8823};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v30.4h-v0.4h}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x8697'2752'9644'2069ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x4759'2499'3225'6535ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'6059'3883'3863ULL, 0));
}

TEST(Arm64InsnTest, Load3MultipleInt16x8) {
  static constexpr uint16_t mem[3 * 8] = {0x2069, 0x6535, 0x3863, 0x9644, 0x3225, 0x3883,
                                          0x2752, 0x2499, 0x6059, 0x8697, 0x4759, 0x8823,
                                          0x2991, 0x6263, 0x5459, 0x7332, 0x4445, 0x1637,
                                          0x5533, 0x4377, 0x4929, 0x2899, 0x0581, 0x1757};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v30.8h-v0.8h}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x8697'2752'9644'2069ULL, 0x2899'5533'7332'2991ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x4759'2499'3225'6535ULL, 0x581'4377'4445'6263ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'6059'3883'3863ULL, 0x1757'4929'1637'5459ULL));
}

TEST(Arm64InsnTest, Load3MultipleInt32x2) {
  static constexpr uint32_t mem[3 * 2] = {
      0x6535'2069, 0x9644'3863, 0x3883'3225, 0x2499'2752, 0x8697'6059, 0x8823'4759};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v30.2s-v0.2s}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x2499'2752'6535'2069ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x8697'6059'9644'3863ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'4759'3883'3225ULL, 0));
}

TEST(Arm64InsnTest, Load3MultipleInt32x4) {
  static constexpr uint32_t mem[3 * 4] = {0x6535'2069,
                                          0x9644'3863,
                                          0x3883'3225,
                                          0x2499'2752,
                                          0x8697'6059,
                                          0x8823'4759,
                                          0x6263'2991,
                                          0x7332'5459,
                                          0x1637'4445,
                                          0x4377'5533,
                                          0x2899'4929,
                                          0x1757'0581};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v30.4s-v0.4s}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x2499'2752'6535'2069ULL, 0x4377'5533'6263'2991ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8697'6059'9644'3863ULL, 0x2899'4929'7332'5459ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'4759'3883'3225ULL, 0x1757'0581'1637'4445ULL));
}

TEST(Arm64InsnTest, Load3MultipleInt64x2) {
  static constexpr uint64_t mem[3 * 2] = {0x9644'3863'6535'2069,
                                          0x2499'2752'3883'3225,
                                          0x8823'4759'8697'6059,
                                          0x7332'5459'6263'2991,
                                          0x4377'5533'1637'4445,
                                          0x1757'0581'2899'4929};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v30.2d-v0.2d}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x2499'2752'3883'3225ULL, 0x4377'5533'1637'4445ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'4759'8697'6059ULL, 0x1757'0581'2899'4929ULL));
}

TEST(Arm64InsnTest, Load3MultipleInt8x16) {
  static constexpr uint8_t mem[3 * 16] = {
      0x69, 0x20, 0x35, 0x65, 0x63, 0x38, 0x44, 0x96, 0x25, 0x32, 0x83, 0x38,
      0x52, 0x27, 0x99, 0x24, 0x59, 0x60, 0x97, 0x86, 0x59, 0x47, 0x23, 0x88,
      0x91, 0x29, 0x63, 0x62, 0x59, 0x54, 0x32, 0x73, 0x45, 0x44, 0x37, 0x16,
      0x33, 0x55, 0x77, 0x43, 0x29, 0x49, 0x99, 0x28, 0x81, 0x05, 0x57, 0x17};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v7.16b-v9.16b}, [%x3]\n\t"
      "mov %0.16b, v7.16b\n\t"
      "mov %1.16b, v8.16b\n\t"
      "mov %2.16b, v9.16b",
      ("v7", "v8", "v9", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  ASSERT_EQ(res0, MakeUInt128(0x4797'2452'3244'6569ULL, 0x599'4333'4432'6291ULL));
  ASSERT_EQ(res1, MakeUInt128(0x2386'5927'8396'6320ULL, 0x5728'2955'3773'5929ULL));
  ASSERT_EQ(res2, MakeUInt128(0x8859'6099'3825'3835ULL, 0x1781'4977'1645'5463ULL));
}

TEST(Arm64InsnTest, Load3MultipleInt8x8) {
  static constexpr uint8_t mem[3 * 8] = {0x32, 0x87, 0x67, 0x03, 0x80, 0x92, 0x52, 0x16,
                                         0x79, 0x07, 0x57, 0x12, 0x04, 0x06, 0x12, 0x37,
                                         0x59, 0x63, 0x27, 0x68, 0x56, 0x74, 0x84, 0x50};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v7.8b-v9.8b}, [%x3]\n\t"
      "mov %0.16b, v7.16b\n\t"
      "mov %1.16b, v8.16b\n\t"
      "mov %2.16b, v9.16b",
      ("v7", "v8", "v9", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  ASSERT_EQ(res0, MakeUInt128(0x7427'3704'0752'0332ULL, 0U));
  ASSERT_EQ(res1, MakeUInt128(0x8468'5906'5716'8087ULL, 0U));
  ASSERT_EQ(res2, MakeUInt128(0x5056'6312'1279'9267ULL, 0U));
}

TEST(Arm64InsnTest, Load3ReplicateInt32x4) {
  static constexpr uint32_t mem[] = {0x7871'3710U, 0x6051'0637U, 0x9555'8588U};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3r {v30.4s-v0.4s}, [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x7871'3710'7871'3710ULL, 0x7871'3710'7871'3710ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x6051'0637'6051'0637ULL, 0x6051'0637'6051'0637ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x9555'8588'9555'8588ULL, 0x9555'8588'9555'8588ULL));
}

TEST(Arm64InsnTest, Load4MultipleInt16x4) {
  static constexpr uint16_t mem[4 * 4] = {0x2069,
                                          0x6535,
                                          0x3863,
                                          0x9644,
                                          0x3225,
                                          0x3883,
                                          0x2752,
                                          0x2499,
                                          0x6059,
                                          0x8697,
                                          0x4759,
                                          0x8823,
                                          0x2991,
                                          0x6263,
                                          0x5459,
                                          0x7332};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v30.4h-v1.4h}, [%x4]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b\n\t"
      "mov %3.16b, v1.16b",
      ("v30", "v31", "v0", "v1", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x2991'6059'3225'2069ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x6263'8697'3883'6535ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x5459'4759'2752'3863ULL, 0));
  ASSERT_EQ(res[3], MakeUInt128(0x7332'8823'2499'9644ULL, 0));
}

TEST(Arm64InsnTest, Load4MultipleInt16x8) {
  static constexpr uint16_t mem[4 * 8] = {
      0x2069, 0x6535, 0x3863, 0x9644, 0x3225, 0x3883, 0x2752, 0x2499, 0x6059, 0x8697, 0x4759,
      0x8823, 0x2991, 0x6263, 0x5459, 0x7332, 0x4445, 0x1637, 0x5533, 0x4377, 0x4929, 0x2899,
      0x0581, 0x1757, 0x9881, 0x5078, 0x1468, 0x5262, 0x1332, 0x5247, 0x3837, 0x6511};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v30.8h-v1.8h}, [%x4]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b\n\t"
      "mov %3.16b, v1.16b",
      ("v30", "v31", "v0", "v1", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x2991'6059'3225'2069ULL, 0x1332'9881'4929'4445ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x6263'8697'3883'6535ULL, 0x5247'5078'2899'1637ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x5459'4759'2752'3863ULL, 0x3837'1468'0581'5533ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x7332'8823'2499'9644ULL, 0x6511'5262'1757'4377ULL));
}

TEST(Arm64InsnTest, Load4MultipleInt32x2) {
  static constexpr uint32_t mem[4 * 2] = {0x6535'2069,
                                          0x9644'3863,
                                          0x3883'3225,
                                          0x2499'2752,
                                          0x8697'6059,
                                          0x8823'4759,
                                          0x6263'2991,
                                          0x7332'5459};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v30.2s-v1.2s}, [%x4]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b\n\t"
      "mov %3.16b, v1.16b",
      ("v30", "v31", "v0", "v1", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x8697'6059'6535'2069ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'9644'3863ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x6263'2991'3883'3225ULL, 0));
  ASSERT_EQ(res[3], MakeUInt128(0x7332'5459'2499'2752ULL, 0));
}

TEST(Arm64InsnTest, Load4MultipleInt32x4) {
  static constexpr uint32_t mem[4 * 4] = {0x6535'2069,
                                          0x9644'3863,
                                          0x3883'3225,
                                          0x2499'2752,
                                          0x8697'6059,
                                          0x8823'4759,
                                          0x6263'2991,
                                          0x7332'5459,
                                          0x1637'4445,
                                          0x4377'5533,
                                          0x2899'4929,
                                          0x1757'0581,
                                          0x5078'9881,
                                          0x5262'1468,
                                          0x5247'1332,
                                          0x6511'3837};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v30.4s-v1.4s}, [%x4]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b\n\t"
      "mov %3.16b, v1.16b",
      ("v30", "v31", "v0", "v1", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x8697'6059'6535'2069ULL, 0x5078'9881'1637'4445ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'9644'3863ULL, 0x5262'1468'4377'5533ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x6263'2991'3883'3225ULL, 0x5247'1332'2899'4929ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x7332'5459'2499'2752ULL, 0x6511'3837'1757'0581ULL));
}

TEST(Arm64InsnTest, Load4MultipleInt64x2) {
  static constexpr uint64_t mem[4 * 2] = {0x9644'3863'6535'2069,
                                          0x2499'2752'3883'3225,
                                          0x8823'4759'8697'6059,
                                          0x7332'5459'6263'2991,
                                          0x4377'5533'1637'4445,
                                          0x1757'0581'2899'4929,
                                          0x5262'1468'5078'9881,
                                          0x6511'3837'5247'1332};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v30.2d-v1.2d}, [%x4]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b\n\t"
      "mov %3.16b, v1.16b",
      ("v30", "v31", "v0", "v1", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x4377'5533'1637'4445ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x2499'2752'3883'3225ULL, 0x1757'0581'2899'4929ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x8823'4759'8697'6059ULL, 0x5262'1468'5078'9881ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x7332'5459'6263'2991ULL, 0x6511'3837'5247'1332ULL));
}

TEST(Arm64InsnTest, Load4MultipleInt8x16) {
  static constexpr uint8_t mem[4 * 16] = {
      0x69, 0x20, 0x35, 0x65, 0x63, 0x38, 0x44, 0x96, 0x25, 0x32, 0x83, 0x38, 0x52,
      0x27, 0x99, 0x24, 0x59, 0x60, 0x97, 0x86, 0x59, 0x47, 0x23, 0x88, 0x91, 0x29,
      0x63, 0x62, 0x59, 0x54, 0x32, 0x73, 0x45, 0x44, 0x37, 0x16, 0x33, 0x55, 0x77,
      0x43, 0x29, 0x49, 0x99, 0x28, 0x81, 0x05, 0x57, 0x17, 0x81, 0x98, 0x78, 0x50,
      0x68, 0x14, 0x62, 0x52, 0x32, 0x13, 0x47, 0x52, 0x37, 0x38, 0x11, 0x65};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v7.16b-v10.16b}, [%x4]\n\t"
      "mov %0.16b, v7.16b\n\t"
      "mov %1.16b, v8.16b\n\t"
      "mov %2.16b, v9.16b\n\t"
      "mov %3.16b, v10.16b",
      ("v7", "v8", "v9", "v10", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x5991'5959'5225'6369ULL, 0x3732'6881'8129'3345ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x5429'4760'2732'3820ULL, 0x3813'1498'0549'5544ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x3263'2397'9983'4435ULL, 0x1147'6278'5799'7737ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x7362'8886'2438'9665ULL, 0x6552'5250'1728'4316ULL));
}

TEST(Arm64InsnTest, Load4MultipleInt8x8) {
  static constexpr uint8_t mem[4 * 8] = {0x69, 0x20, 0x35, 0x65, 0x63, 0x38, 0x44, 0x96,
                                         0x25, 0x32, 0x83, 0x38, 0x52, 0x27, 0x99, 0x24,
                                         0x59, 0x60, 0x97, 0x86, 0x59, 0x47, 0x23, 0x88,
                                         0x91, 0x29, 0x63, 0x62, 0x59, 0x54, 0x32, 0x73};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v7.8b-v10.8b}, [%x4]\n\t"
      "mov %0.16b, v7.16b\n\t"
      "mov %1.16b, v8.16b\n\t"
      "mov %2.16b, v9.16b\n\t"
      "mov %3.16b, v10.16b",
      ("v7", "v8", "v9", "v10", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x5991'5959'5225'6369ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x5429'4760'2732'3820ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x3263'2397'9983'4435ULL, 0));
  ASSERT_EQ(res[3], MakeUInt128(0x7362'8886'2438'9665ULL, 0));
}

TEST(Arm64InsnTest, Load4ReplicateInt64x2) {
  static constexpr uint64_t mem[] = {0x8150'7814'6852'6213ULL,
                                     0x3252'4738'3765'1192ULL,
                                     0x9901'5610'9189'7779ULL,
                                     0x2200'8705'7933'9646ULL};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4r {v29.2d-v0.2d}, [%x4]\n\t"
      "mov %0.16b, v29.16b\n\t"
      "mov %1.16b, v30.16b\n\t"
      "mov %2.16b, v31.16b\n\t"
      "mov %3.16b, v0.16b",
      ("v29", "v30", "v31", "v0", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(mem[0], mem[0]));
  ASSERT_EQ(res[1], MakeUInt128(mem[1], mem[1]));
  ASSERT_EQ(res[2], MakeUInt128(mem[2], mem[2]));
  ASSERT_EQ(res[3], MakeUInt128(mem[3], mem[3]));
}

TEST(Arm64InsnTest, LoadLiteralSimd) {
  // We call an external assembly function to perform LDR literal because we
  // need to place the literal in .rodata.  The literal placed in .text would
  // trigger a segfault.
  ASSERT_EQ(get_fp64_literal(), 0x0123'4567'89ab'cdefULL);
}

TEST(Arm64InsnTest, LoadPairNonTemporarlInt64) {
  static constexpr uint64_t mem[] = {0x3843'6017'3747'4215ULL, 0x2476'0851'5209'9016ULL};
  constexpr auto Ldnp = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER("ldnp %d0, %d1, [%x2]", ("memory"));
  auto [res0, res1] = Ldnp(reinterpret_cast<uintptr_t>(mem));
  ASSERT_EQ(res0, MakeUInt128(0x3843'6017'3747'4215ULL, 0U));
  ASSERT_EQ(res1, MakeUInt128(0x2476'0851'5209'9016ULL, 0U));
}

TEST(Arm64InsnTest, LoadSimdRegPlusReg) {
  __uint128_t array[] = {
      MakeUInt128(0x6517'9806'9411'3528ULL, 0x0131'4701'3047'8164ULL),
      MakeUInt128(0x8672'4229'2465'4366ULL, 0x8009'8067'6928'2382ULL),
  };
  uint64_t offset = 16;
  constexpr auto Ldr = ASM_INSN_WRAP_FUNC_W_RES_RR_CLOBBER("ldr %q0, [%x1, %x2]", ("memory"));
  ASSERT_EQ(Ldr(reinterpret_cast<uintptr_t>(array), offset),
            MakeUInt128(0x8672'4229'2465'4366ULL, 0x8009'8067'6928'2382ULL));
}

TEST(Arm64InsnTest, LoadSingleInt16) {
  static constexpr __uint128_t reg_before =
      MakeUInt128(0x0000'1111'2222'3333ULL, 0x4444'5555'6666'7777ULL);
  static constexpr __uint128_t mem_src =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.h}[2], [%x1]", ("memory"));
  ASSERT_EQ(Ld1(reinterpret_cast<uintptr_t>(&mem_src), reg_before),
            MakeUInt128(0x0000'0708'2222'3333ULL, 0x4444'5555'6666'7777ULL));
}

TEST(Arm64InsnTest, LoadSingleInt32) {
  static constexpr __uint128_t reg_before =
      MakeUInt128(0x0000'0000'1111'1111ULL, 0x2222'2222'3333'3333ULL);
  static constexpr __uint128_t mem_src =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.s}[1], [%x1]", ("memory"));
  ASSERT_EQ(Ld1(reinterpret_cast<uintptr_t>(&mem_src), reg_before),
            MakeUInt128(0x0506'0708'1111'1111ULL, 0x2222'2222'3333'3333ULL));
}

TEST(Arm64InsnTest, LoadSingleInt64) {
  static constexpr __uint128_t reg_before =
      MakeUInt128(0x0000'0000'0000'0000ULL, 0x1111'1111'1111'1111ULL);
  static constexpr __uint128_t mem_src =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.d}[1], [%x1]", ("memory"));
  ASSERT_EQ(Ld1(reinterpret_cast<uintptr_t>(&mem_src), reg_before),
            MakeUInt128(0x0000'0000'0000'0000ULL, 0x0102'0304'0506'0708ULL));
}

TEST(Arm64InsnTest, LoadSingleInt8) {
  static constexpr __uint128_t reg_before =
      MakeUInt128(0x0011'2233'4455'6677ULL, 0x8899'aabb'ccdd'eeffULL);
  static constexpr __uint128_t mem_src =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER("ld1 {%0.b}[3], [%x1]", ("memory"));
  ASSERT_EQ(Ld1(reinterpret_cast<uintptr_t>(&mem_src), reg_before),
            MakeUInt128(0x0011'2233'0855'6677ULL, 0x8899'aabb'ccdd'eeffULL));
}

TEST(Arm64InsnTest, LoadSinglePostIndexImmInt8) {
  static constexpr __uint128_t arg1 =
      MakeUInt128(0x5494'1675'9460'5487ULL, 0x1172'3594'6429'1058ULL);
  static constexpr __uint128_t arg2 =
      MakeUInt128(0x5090'9950'2149'5879ULL, 0x3112'1961'3590'8315ULL);
  constexpr auto Ld1 = ASM_INSN_WRAP_FUNC_WR_INOUT_CLOBBER("ld1 {%0.b}[3], [%x1], #1", ("memory"));
  auto [res, next_addr] = Ld1(arg1, reinterpret_cast<uintptr_t>(&arg2));
  const uint8_t* addr = reinterpret_cast<const uint8_t*>(next_addr);
  ASSERT_EQ(res, MakeUInt128(0x5494'1675'7960'5487ULL, 0x1172'3594'6429'1058ULL));
  ASSERT_EQ(addr, reinterpret_cast<const uint8_t*>(&arg2) + 1);
}

TEST(Arm64InsnTest, LoadSinglePostIndexRegInt16) {
  static constexpr __uint128_t arg1 =
      MakeUInt128(0x0080'5878'2410'7493ULL, 0x5751'4889'9789'1173ULL);
  static constexpr __uint128_t arg2 =
      MakeUInt128(0x9746'1293'2035'1081ULL, 0x4327'0325'1409'0304ULL);
  constexpr auto Ld1 =
      ASM_INSN_WRAP_FUNC_WR_INOUT_R_ARG_CLOBBER("ld1 {%0.h}[7], [%x1], %x2", ("memory"));
  auto [res, next_addr] = Ld1(arg1, reinterpret_cast<uintptr_t>(&arg2), static_cast<uint64_t>(17U));
  const uint8_t* addr = reinterpret_cast<const uint8_t*>(next_addr);
  ASSERT_EQ(res, MakeUInt128(0x0080'5878'2410'7493ULL, 0x1081'4889'9789'1173ULL));
  ASSERT_EQ(addr, reinterpret_cast<const uint8_t*>(&arg2) + 17);
}

TEST(Arm64InsnTest, Load2SingleInt32) {
  static constexpr uint32_t mem[2] = {0x11112222, 0x33334444};
  constexpr auto Ld2 = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(
      "movi v0.2d, #0\n\t"
      "movi v1.2d, #0\n\t"
      "ld2 {v0.s, v1.s}[1], [%x2]\n\t"
      "mov %0.16b, v0.16b\n\t"
      "mov %1.16b, v1.16b",
      ("v0", "v1", "memory"));
  auto [res0, res1] = Ld2(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[2] = {res0, res1};
  ASSERT_EQ(res[0], MakeUInt128(0x1111'2222'0000'0000ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x3333'4444'0000'0000ULL, 0));
}

TEST(Arm64InsnTest, Load3SingleInt16) {
  static constexpr uint16_t mem[3] = {0x1234, 0x5678, 0x9abc};
  constexpr auto Ld3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "movi v30.2d, #0\n\t"
      "movi v31.2d, #0\n\t"
      "movi v0.2d, #0\n\t"
      "ld3 {v30.h, v31.h, v0.h}[2], [%x3]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b\n\t"
      "mov %2.16b, v0.16b",
      ("v30", "v31", "v0", "memory"));
  auto [res0, res1, res2] = Ld3(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[3] = {res0, res1, res2};
  ASSERT_EQ(res[0], MakeUInt128(0x0000'1234'0000'0000ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x0000'5678'0000'0000ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x0000'9abc'0000'0000ULL, 0));
}

TEST(Arm64InsnTest, Load4SingleInt8) {
  static constexpr uint8_t mem[4] = {0x11, 0x22, 0x33, 0x44};
  constexpr auto Ld4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "movi v28.2d, #0\n\t"
      "movi v29.2d, #0\n\t"
      "movi v30.2d, #0\n\t"
      "movi v31.2d, #0\n\t"
      "ld4 {v28.b, v29.b, v30.b, v31.b}[3], [%x4]\n\t"
      "mov %0.16b, v28.16b\n\t"
      "mov %1.16b, v29.16b\n\t"
      "mov %2.16b, v30.16b\n\t"
      "mov %3.16b, v31.16b",
      ("v28", "v29", "v30", "v31", "memory"));
  auto [res0, res1, res2, res3] = Ld4(reinterpret_cast<uintptr_t>(mem));
  __uint128_t res[4] = {res0, res1, res2, res3};
  ASSERT_EQ(res[0], MakeUInt128(0x0000'0000'1100'0000ULL, 0));
  ASSERT_EQ(res[1], MakeUInt128(0x0000'0000'2200'0000ULL, 0));
  ASSERT_EQ(res[2], MakeUInt128(0x0000'0000'3300'0000ULL, 0));
  ASSERT_EQ(res[3], MakeUInt128(0x0000'0000'4400'0000ULL, 0));
}

TEST(Arm64InsnTest, Ld4MultipleStructures8b) {
  alignas(16) uint8_t mem[32] = {0x01, 0x11, 0x21, 0x31, 0x02, 0x12, 0x22, 0x32, 0x03, 0x13, 0x23,
                                 0x33, 0x04, 0x14, 0x24, 0x34, 0x05, 0x15, 0x25, 0x35, 0x06, 0x16,
                                 0x26, 0x36, 0x07, 0x17, 0x27, 0x37, 0x08, 0x18, 0x28, 0x38};
  constexpr auto kLd4 = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4 {v28.8b, v29.8b, v30.8b, v31.8b}, [%x4]\n\t"
      "mov %0.16b, v28.16b\n\t"
      "mov %1.16b, v29.16b\n\t"
      "mov %2.16b, v30.16b\n\t"
      "mov %3.16b, v31.16b",
      ("v28", "v29", "v30", "v31", "memory"));
  auto [v0, v1, v2, v3] = kLd4(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, static_cast<__uint128_t>(0x0807'0605'0403'0201ULL));
  EXPECT_EQ(v1, static_cast<__uint128_t>(0x1817'1615'1413'1211ULL));
  EXPECT_EQ(v2, static_cast<__uint128_t>(0x2827'2625'2423'2221ULL));
  EXPECT_EQ(v3, static_cast<__uint128_t>(0x3837'3635'3433'3231ULL));
}

TEST(Arm64InsnTest, Ld4rMultipleElements4s) {
  alignas(16) uint32_t mem[4] = {0x1111'1111U, 0x2222'2222U, 0x3333'3333U, 0x4444'4444U};
  constexpr auto kLd4r = ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(
      "ld4r {v28.4s, v29.4s, v30.4s, v31.4s}, [%x4]\n\t"
      "mov %0.16b, v28.16b\n\t"
      "mov %1.16b, v29.16b\n\t"
      "mov %2.16b, v30.16b\n\t"
      "mov %3.16b, v31.16b",
      ("v28", "v29", "v30", "v31", "memory"));
  auto [v0, v1, v2, v3] = kLd4r(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, MakeUInt128(0x1111'1111'1111'1111ULL, 0x1111'1111'1111'1111ULL));
  EXPECT_EQ(v1, MakeUInt128(0x2222'2222'2222'2222ULL, 0x2222'2222'2222'2222ULL));
  EXPECT_EQ(v2, MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL));
  EXPECT_EQ(v3, MakeUInt128(0x4444'4444'4444'4444ULL, 0x4444'4444'4444'4444ULL));
}

TEST(Arm64InsnTest, Ld3MultipleStructures8b) {
  alignas(16)
      uint8_t mem[24] = {0x01, 0x11, 0x21, 0x02, 0x12, 0x22, 0x03, 0x13, 0x23, 0x04, 0x14, 0x24,
                         0x05, 0x15, 0x25, 0x06, 0x16, 0x26, 0x07, 0x17, 0x27, 0x08, 0x18, 0x28};
  constexpr auto kLd3 = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3 {v29.8b, v30.8b, v31.8b}, [%x3]\n\t"
      "mov %0.16b, v29.16b\n\t"
      "mov %1.16b, v30.16b\n\t"
      "mov %2.16b, v31.16b",
      ("v29", "v30", "v31", "memory"));
  auto [v0, v1, v2] = kLd3(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, static_cast<__uint128_t>(0x0807'0605'0403'0201ULL));
  EXPECT_EQ(v1, static_cast<__uint128_t>(0x1817'1615'1413'1211ULL));
  EXPECT_EQ(v2, static_cast<__uint128_t>(0x2827'2625'2423'2221ULL));
}

TEST(Arm64InsnTest, Ld3rMultipleElements4s) {
  alignas(16) uint32_t mem[3] = {0x1111'1111U, 0x2222'2222U, 0x3333'3333U};
  constexpr auto kLd3r = ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(
      "ld3r {v29.4s, v30.4s, v31.4s}, [%x3]\n\t"
      "mov %0.16b, v29.16b\n\t"
      "mov %1.16b, v30.16b\n\t"
      "mov %2.16b, v31.16b",
      ("v29", "v30", "v31", "memory"));
  auto [v0, v1, v2] = kLd3r(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, MakeUInt128(0x1111'1111'1111'1111ULL, 0x1111'1111'1111'1111ULL));
  EXPECT_EQ(v1, MakeUInt128(0x2222'2222'2222'2222ULL, 0x2222'2222'2222'2222ULL));
  EXPECT_EQ(v2, MakeUInt128(0x3333'3333'3333'3333ULL, 0x3333'3333'3333'3333ULL));
}

TEST(Arm64InsnTest, Ld1rMultipleElements4s) {
  alignas(16) uint32_t mem = 0x5555'5555U;
  constexpr auto kLd1r = ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER("ld1r {%0.4s}, [%x1]", ("memory"));
  __uint128_t v0 = kLd1r(reinterpret_cast<uintptr_t>(&mem));
  EXPECT_EQ(v0, MakeUInt128(0x5555'5555'5555'5555ULL, 0x5555'5555'5555'5555ULL));
}

TEST(Arm64InsnTest, Ld2MultipleStructures8b) {
  alignas(16) uint8_t mem[16] = {0x01,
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
  constexpr auto kLd2 = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(
      "ld2 {v30.8b, v31.8b}, [%x2]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b",
      ("v30", "v31", "memory"));
  auto [v0, v1] = kLd2(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, static_cast<__uint128_t>(0x0807'0605'0403'0201ULL));
  EXPECT_EQ(v1, static_cast<__uint128_t>(0x1817'1615'1413'1211ULL));
}

TEST(Arm64InsnTest, Ld2rMultipleElements4s) {
  alignas(16) uint32_t mem[2] = {0x1111'1111U, 0x2222'2222U};
  constexpr auto kLd2r = ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(
      "ld2r {v30.4s, v31.4s}, [%x2]\n\t"
      "mov %0.16b, v30.16b\n\t"
      "mov %1.16b, v31.16b",
      ("v30", "v31", "memory"));
  auto [v0, v1] = kLd2r(reinterpret_cast<uintptr_t>(mem));
  EXPECT_EQ(v0, MakeUInt128(0x1111'1111'1111'1111ULL, 0x1111'1111'1111'1111ULL));
  EXPECT_EQ(v1, MakeUInt128(0x2222'2222'2222'2222ULL, 0x2222'2222'2222'2222ULL));
}

}  // namespace
