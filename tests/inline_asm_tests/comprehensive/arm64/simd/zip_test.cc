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

TEST(Arm64InsnTest, Trn1Int8x8) {
  __uint128_t arg1 = MakeUInt128(0x2075'9167'2970'0785ULL, 0x0580'7171'8638'1054ULL);
  __uint128_t arg2 = MakeUInt128(0x2786'0990'5569'0013ULL, 0x4137'1823'6837'0991ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("trn1 %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8675'9067'6970'1385ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, Trn2Int16x8) {
  __uint128_t arg1 = MakeUInt128(0x6685'5923'3565'4639ULL, 0x1383'6318'5745'6981ULL);
  __uint128_t arg2 = MakeUInt128(0x7494'0784'8844'2377ULL, 0x2175'1543'3426'0306ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("trn2 %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x7494'6685'8844'3565ULL, 0x2175'1383'3426'5745ULL));
}

TEST(Arm64InsnTest, Uzp1Int8x8) {
  __uint128_t arg1 = MakeUInt128(0x4954'8931'3939'4489ULL, 0x9216'1255'2559'7701ULL);
  __uint128_t arg2 = MakeUInt128(0x2783'4679'2610'1995ULL, 0x5852'2471'7220'1777ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp1 %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8379'1095'5431'3989ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, Uzp2Int16x8) {
  __uint128_t arg1 = MakeUInt128(0x6745'6423'9058'5850ULL, 0x2167'1903'1395'2629ULL);
  __uint128_t arg2 = MakeUInt128(0x3620'1294'7691'8749ULL, 0x7519'1011'4723'1528ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp2 %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x2167'1395'6745'9058ULL, 0x7519'4723'3620'7691ULL));
}

TEST(Arm64InsnTest, Zip1Int64x2) {
  __uint128_t arg1 = MakeUInt128(0x9243'5301'3677'6310ULL, 0x8491'3516'1564'2269ULL);
  __uint128_t arg2 = MakeUInt128(0x0551'1995'8183'1963ULL, 0x7637'0761'7991'9192ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("zip1 %0.2d, %1.2d, %2.2d")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x9243'5301'3677'6310ULL, 0x0551'1995'8183'1963ULL));
}

TEST(Arm64InsnTest, Zip1Int8x8) {
  __uint128_t arg1 = MakeUInt128(0x7499'2356'3025'4947ULL, 0x8024'9011'4195'2123ULL);
  __uint128_t arg2 = MakeUInt128(0x3331'2394'8049'4707ULL, 0x9119'1532'6734'3028ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("zip1 %0.8b, %1.8b, %2.8b")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x8030'4925'4749'0747ULL, 0x0000'0000'0000'0000ULL));
}

TEST(Arm64InsnTest, Zip2Int16x8) {
  __uint128_t arg1 = MakeUInt128(0x5831'8327'1314'2517ULL, 0x0296'9234'8896'2766ULL);
  __uint128_t arg2 = MakeUInt128(0x2934'5958'8970'6953ULL, 0x6534'9406'0340'2166ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("zip2 %0.8h, %1.8h, %2.8h")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x0340'8896'2166'2766ULL, 0x6534'0296'9406'9234ULL));
}

TEST(Arm64InsnTest, Zip2Int64x2) {
  __uint128_t arg1 = MakeUInt128(0x1494'2714'1009'3913ULL, 0x6913'8107'2581'3781ULL);
  __uint128_t arg2 = MakeUInt128(0x3578'9400'5599'5001ULL, 0x8354'2511'8417'2136ULL);
  __uint128_t res = ASM_INSN_WRAP_FUNC_W_RES_WW_ARG("uzp2 %0.2d, %1.2d, %2.2d")(arg1, arg2);
  ASSERT_EQ(res, MakeUInt128(0x6913'8107'2581'3781ULL, 0x8354'2511'8417'2136ULL));
}

}  // namespace
