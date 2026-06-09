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

TEST(Arm64InsnTest, Store1FourI8x8) {
  static constexpr uint64_t arg[4] = {0x8954'7504'4833'9314ULL,
                                      0x6896'3076'3396'6572ULL,
                                      0x2672'7043'3932'1674ULL,
                                      0x5421'8245'5706'2524ULL};
  uint64_t res[4];
  constexpr auto St1_4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "mov v3.16b, %3.16b\n\t"
      "st1 {v0.8b-v3.8b}, [%x4]",
      ("v0", "v1", "v2", "v3", "memory"));
  St1_4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], arg[0]);
  ASSERT_EQ(res[1], arg[1]);
  ASSERT_EQ(res[2], arg[2]);
  ASSERT_EQ(res[3], arg[3]);
}

TEST(Arm64InsnTest, Store1OneI8x16) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x7642'2915'8342'5006ULL, 0x7361'2453'8491'6067ULL);
  __uint128_t res;
  constexpr auto St1 = ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER("st1 {%0.16b}, [%x1]", ("memory"));
  St1(arg, reinterpret_cast<uintptr_t>(&res));
  ASSERT_EQ(res, arg);
}

TEST(Arm64InsnTest, Store1ThreeI8x8) {
  static constexpr uint64_t arg[3] = {
      0x3086'4361'1138'9069ULL, 0x4202'7908'8143'1194ULL, 0x4879'9417'1540'4210ULL};
  uint64_t res[3];
  constexpr auto St1_3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st1 {v0.8b-v2.8b}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St1_3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], arg[0]);
  ASSERT_EQ(res[1], arg[1]);
  ASSERT_EQ(res[2], arg[2]);
}

TEST(Arm64InsnTest, Store3MultipleInt16x4) {
  static constexpr uint64_t arg[3] = {
      0x8697'2752'9644'2069ULL, 0x4759'2499'3225'6535ULL, 0x8823'6059'3883'3863ULL};
  uint64_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.4h-v2.4h}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x9644'3863'6535'2069ULL);
  ASSERT_EQ(res[1], 0x2499'2752'3883'3225ULL);
  ASSERT_EQ(res[2], 0x8823'4759'8697'6059ULL);
}

TEST(Arm64InsnTest, Store3MultipleInt16x8) {
  static constexpr __uint128_t arg[3] = {
      MakeUInt128(0x8697'2752'9644'2069ULL, 0x2899'5533'7332'2991ULL),
      MakeUInt128(0x4759'2499'3225'6535ULL, 0x581'4377'4445'6263ULL),
      MakeUInt128(0x8823'6059'3883'3863ULL, 0x1757'4929'1637'5459ULL)};
  __uint128_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.8h-v2.8h}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
}

TEST(Arm64InsnTest, Store3MultipleInt32x2) {
  static constexpr uint64_t arg[3] = {
      0x2499'2752'6535'2069ULL, 0x8697'6059'9644'3863ULL, 0x8823'4759'3883'3225ULL};
  uint64_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.2s-v2.2s}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x9644'3863'6535'2069ULL);
  ASSERT_EQ(res[1], 0x2499'2752'3883'3225ULL);
  ASSERT_EQ(res[2], 0x8823'4759'8697'6059ULL);
}

TEST(Arm64InsnTest, Store3MultipleInt32x4) {
  static constexpr __uint128_t arg[3] = {
      MakeUInt128(0x2499'2752'6535'2069ULL, 0x4377'5533'6263'2991ULL),
      MakeUInt128(0x8697'6059'9644'3863ULL, 0x2899'4929'7332'5459ULL),
      MakeUInt128(0x8823'4759'3883'3225ULL, 0x1757'0581'1637'4445ULL)};
  __uint128_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.4s-v2.4s}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
}

TEST(Arm64InsnTest, Store3MultipleInt64x2) {
  static constexpr __uint128_t arg[3] = {
      MakeUInt128(0x9644'3863'6535'2069ULL, 0x7332'5459'6263'2991ULL),
      MakeUInt128(0x2499'2752'3883'3225ULL, 0x4377'5533'1637'4445ULL),
      MakeUInt128(0x8823'4759'8697'6059ULL, 0x1757'0581'2899'4929ULL)};
  __uint128_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.2d-v2.2d}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
}

TEST(Arm64InsnTest, Store3MultipleInt8x16) {
  static constexpr __uint128_t arg[3] = {
      MakeUInt128(0x4797'2452'3244'6569ULL, 0x599'4333'4432'6291ULL),
      MakeUInt128(0x2386'5927'8396'6320ULL, 0x5728'2955'3773'5929ULL),
      MakeUInt128(0x8859'6099'3825'3835ULL, 0x1781'4977'1645'5463ULL)};
  __uint128_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.16b-v2.16b}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
}

TEST(Arm64InsnTest, Store3MultipleInt8x8) {
  static constexpr uint64_t arg[3] = {
      0x7427'3704'0752'0332ULL, 0x8468'5906'5716'8087ULL, 0x5056'6312'1279'9267ULL};
  uint64_t res[3];
  constexpr auto St3 = ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(
      "mov v0.16b, %0.16b\n\t"
      "mov v1.16b, %1.16b\n\t"
      "mov v2.16b, %2.16b\n\t"
      "st3 {v0.8b-v2.8b}, [%x3]",
      ("v0", "v1", "v2", "memory"));
  St3(arg[0], arg[1], arg[2], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x1652'9280'0367'8732ULL);
  ASSERT_EQ(res[1], 0x3712'0604'1257'0779ULL);
  ASSERT_EQ(res[2], 0x5084'7456'6827'6359ULL);
}

TEST(Arm64InsnTest, Store4MultipleInt16x4) {
  static constexpr uint64_t arg[4] = {0x2991'6059'3225'2069ULL,
                                      0x6263'8697'3883'6535ULL,
                                      0x5459'4759'2752'3863ULL,
                                      0x7332'8823'2499'9644ULL};
  uint64_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "mov v1.16b, %3.16b\n\t"
      "st4 {v30.4h-v1.4h}, [%x4]",
      ("v30", "v31", "v0", "v1", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x9644'3863'6535'2069ULL);
  ASSERT_EQ(res[1], 0x2499'2752'3883'3225ULL);
  ASSERT_EQ(res[2], 0x8823'4759'8697'6059ULL);
  ASSERT_EQ(res[3], 0x7332'5459'6263'2991ULL);
}

TEST(Arm64InsnTest, Store4MultipleInt16x8) {
  static constexpr __uint128_t arg[4] = {
      MakeUInt128(0x2991'6059'3225'2069ULL, 0x1332'9881'4929'4445ULL),
      MakeUInt128(0x6263'8697'3883'6535ULL, 0x5247'5078'2899'1637ULL),
      MakeUInt128(0x5459'4759'2752'3863ULL, 0x3837'1468'0581'5533ULL),
      MakeUInt128(0x7332'8823'2499'9644ULL, 0x6511'5262'1757'4377ULL)};
  __uint128_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "mov v1.16b, %3.16b\n\t"
      "st4 {v30.8h-v1.8h}, [%x4]",
      ("v30", "v31", "v0", "v1", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x5262'1468'5078'9881ULL, 0x6511'3837'5247'1332ULL));
}

TEST(Arm64InsnTest, Store4MultipleInt32x2) {
  static constexpr uint64_t arg[4] = {0x8697'6059'6535'2069ULL,
                                      0x8823'4759'9644'3863ULL,
                                      0x6263'2991'3883'3225ULL,
                                      0x7332'5459'2499'2752ULL};
  uint64_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "mov v1.16b, %3.16b\n\t"
      "st4 {v30.2s-v1.2s}, [%x4]",
      ("v30", "v31", "v0", "v1", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x9644'3863'6535'2069ULL);
  ASSERT_EQ(res[1], 0x2499'2752'3883'3225ULL);
  ASSERT_EQ(res[2], 0x8823'4759'8697'6059ULL);
  ASSERT_EQ(res[3], 0x7332'5459'6263'2991ULL);
}

TEST(Arm64InsnTest, Store4MultipleInt32x4) {
  static constexpr __uint128_t arg[4] = {
      MakeUInt128(0x8697'6059'6535'2069ULL, 0x5078'9881'1637'4445ULL),
      MakeUInt128(0x8823'4759'9644'3863ULL, 0x5262'1468'4377'5533ULL),
      MakeUInt128(0x6263'2991'3883'3225ULL, 0x5247'1332'2899'4929ULL),
      MakeUInt128(0x7332'5459'2499'2752ULL, 0x6511'3837'1757'0581ULL)};
  __uint128_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "mov v1.16b, %3.16b\n\t"
      "st4 {v30.4s-v1.4s}, [%x4]",
      ("v30", "v31", "v0", "v1", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x5262'1468'5078'9881ULL, 0x6511'3837'5247'1332ULL));
}

TEST(Arm64InsnTest, Store4MultipleInt64x2) {
  static constexpr __uint128_t arg[4] = {
      MakeUInt128(0x9644'3863'6535'2069ULL, 0x4377'5533'1637'4445ULL),
      MakeUInt128(0x2499'2752'3883'3225ULL, 0x1757'0581'2899'4929ULL),
      MakeUInt128(0x8823'4759'8697'6059ULL, 0x5262'1468'5078'9881ULL),
      MakeUInt128(0x7332'5459'6263'2991ULL, 0x6511'3837'5247'1332ULL)};
  __uint128_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v30.16b, %0.16b\n\t"
      "mov v31.16b, %1.16b\n\t"
      "mov v0.16b, %2.16b\n\t"
      "mov v1.16b, %3.16b\n\t"
      "st4 {v30.2d-v1.2d}, [%x4]",
      ("v30", "v31", "v0", "v1", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x5262'1468'5078'9881ULL, 0x6511'3837'5247'1332ULL));
}

TEST(Arm64InsnTest, Store4MultipleInt8x16) {
  static constexpr __uint128_t arg[4] = {
      MakeUInt128(0x5991'5959'5225'6369ULL, 0x3732'6881'8129'3345ULL),
      MakeUInt128(0x5429'4760'2732'3820ULL, 0x3813'1498'0549'5544ULL),
      MakeUInt128(0x3263'2397'9983'4435ULL, 0x1147'6278'5799'7737ULL),
      MakeUInt128(0x7362'8886'2438'9665ULL, 0x6552'5250'1728'4316ULL)};
  __uint128_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v7.16b, %0.16b\n\t"
      "mov v8.16b, %1.16b\n\t"
      "mov v9.16b, %2.16b\n\t"
      "mov v10.16b, %3.16b\n\t"
      "st4 {v7.16b-v10.16b}, [%x4]",
      ("v7", "v8", "v9", "v10", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], MakeUInt128(0x9644'3863'6535'2069ULL, 0x2499'2752'3883'3225ULL));
  ASSERT_EQ(res[1], MakeUInt128(0x8823'4759'8697'6059ULL, 0x7332'5459'6263'2991ULL));
  ASSERT_EQ(res[2], MakeUInt128(0x4377'5533'1637'4445ULL, 0x1757'0581'2899'4929ULL));
  ASSERT_EQ(res[3], MakeUInt128(0x5262'1468'5078'9881ULL, 0x6511'3837'5247'1332ULL));
}

TEST(Arm64InsnTest, Store4MultipleInt8x8) {
  static constexpr uint64_t arg[4] = {0x5991'5959'5225'6369ULL,
                                      0x5429'4760'2732'3820ULL,
                                      0x3263'2397'9983'4435ULL,
                                      0x7362'8886'2438'9665ULL};
  uint64_t res[4];
  constexpr auto St4 = ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(
      "mov v7.16b, %0.16b\n\t"
      "mov v8.16b, %1.16b\n\t"
      "mov v9.16b, %2.16b\n\t"
      "mov v10.16b, %3.16b\n\t"
      "st4 {v7.8b-v10.8b}, [%x4]",
      ("v7", "v8", "v9", "v10", "memory"));
  St4(arg[0], arg[1], arg[2], arg[3], reinterpret_cast<uintptr_t>(res));
  ASSERT_EQ(res[0], 0x9644'3863'6535'2069ULL);
  ASSERT_EQ(res[1], 0x2499'2752'3883'3225ULL);
  ASSERT_EQ(res[2], 0x8823'4759'8697'6059ULL);
  ASSERT_EQ(res[3], 0x7332'5459'6263'2991ULL);
}

TEST(Arm64InsnTest, StoreSimdPostIndex) {
  __uint128_t old_val = MakeUInt128(0x4939'9651'4314'2980ULL, 0x9190'6592'5093'7221ULL);
  __uint128_t new_val = MakeUInt128(0x5985'2613'6554'9781ULL, 0x8931'2978'4821'6829ULL);
  constexpr auto Str = ASM_INSN_WRAP_FUNC_R_INOUT_W_ARG_CLOBBER("str %q1, [%x0], #8", ("memory"));
  uint64_t next_addr = Str(reinterpret_cast<uintptr_t>(&old_val), new_val);
  __uint128_t* addr = reinterpret_cast<__uint128_t*>(next_addr);

  ASSERT_EQ(old_val, MakeUInt128(0x5985'2613'6554'9781ULL, 0x8931'2978'4821'6829ULL));
  ASSERT_EQ(reinterpret_cast<uintptr_t>(addr), reinterpret_cast<uintptr_t>(&old_val) + 8);
}

TEST(Arm64InsnTest, StoreSingleInt16) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  __uint128_t mem_dest = MakeUInt128(0x0000'1111'2222'3333ULL, 0x4444'5555'6666'7777ULL);
  constexpr auto St1 = ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER("st1 {%1.h}[5], [%x0]", ("memory"));
  St1(reinterpret_cast<uintptr_t>(&mem_dest), arg);
  ASSERT_EQ(mem_dest, MakeUInt128(0x0000'1111'2222'0d0eULL, 0x4444'5555'6666'7777ULL));
}

TEST(Arm64InsnTest, StoreSingleInt32) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  __uint128_t mem_dest = MakeUInt128(0x0000'0000'1111'1111ULL, 0x2222'2222'3333'3333ULL);
  constexpr auto St1 = ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER("st1 {%1.s}[2], [%x0]", ("memory"));
  St1(reinterpret_cast<uintptr_t>(&mem_dest), arg);
  ASSERT_EQ(mem_dest, MakeUInt128(0x0000'0000'0d0e'0f10ULL, 0x2222'2222'3333'3333ULL));
}

TEST(Arm64InsnTest, StoreSingleInt64) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  __uint128_t mem_dest = MakeUInt128(0x0000'0000'0000'0000ULL, 0x1111'1111'1111'1111ULL);
  constexpr auto St1 = ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER("st1 {%1.d}[1], [%x0]", ("memory"));
  St1(reinterpret_cast<uintptr_t>(&mem_dest), arg);
  ASSERT_EQ(mem_dest, MakeUInt128(0x090a'0b0c'0d0e'0f10ULL, 0x1111'1111'1111'1111ULL));
}

TEST(Arm64InsnTest, StoreSingleInt8) {
  static constexpr __uint128_t arg =
      MakeUInt128(0x0102'0304'0506'0708ULL, 0x090a'0b0c'0d0e'0f10ULL);
  __uint128_t mem_dest = MakeUInt128(0x0011'2233'4455'6677ULL, 0x8899'aabb'ccdd'eeffULL);
  constexpr auto St1 = ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER("st1 {%1.b}[3], [%x0]", ("memory"));
  St1(reinterpret_cast<uintptr_t>(&mem_dest), arg);
  ASSERT_EQ(mem_dest, MakeUInt128(0x0011'2233'4455'6605ULL, 0x8899'aabb'ccdd'eeffULL));
}

TEST(Arm64InsnTest, StoreZeroPostIndex1) {
  constexpr auto StoreZero = ASM_INSN_WRAP_FUNC_R_RES(
      "str xzr, [sp, #-16]!\n\t"
      "ldr %x0, [sp, #0]\n\t"
      "add sp, sp, #16");
  ASSERT_EQ(StoreZero(), 0U);
}

TEST(Arm64InsnTest, StoreZeroPostIndex2) {
  __uint128_t arg1 = MakeUInt128(0x9415'5732'9382'0485ULL, 0x4212'3508'1739'1254ULL);
  __uint128_t arg2 = MakeUInt128(0x9749'8193'0871'4396ULL, 0x6151'3294'2045'9193ULL);
  constexpr auto StpLdr = ASM_INSN_WRAP_FUNC_WW_RES_WW_ARG_CLOBBER(
      "mov v30.16b, %2.16b\n\t"
      "mov v31.16b, %3.16b\n\t"
      "stp q30, q31, [sp, #-32]!\n\t"
      "ldr %q0, [sp, #0]\n\t"
      "ldr %q1, [sp, #16]\n\t"
      "add sp, sp, #32",
      ("v30", "v31"));
  auto [res1, res2] = StpLdr(arg1, arg2);

  ASSERT_EQ(res1, arg1);
  ASSERT_EQ(res2, arg2);
}

}  // namespace
