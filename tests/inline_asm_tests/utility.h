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

#ifndef BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_H_
#define BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_H_

#include <bit>
#include <cstdint>
#include <cstring>
#include <tuple>

union Simd128 {
  uint8_t u8_x16[16];
  int8_t s8_x16[16];
  uint16_t u16_x8[8];
  int16_t s16_x8[8];
  uint32_t u32_x4[4];
  int32_t s32_x4[4];
  uint64_t u64_x2[2];
  int64_t s64_x2[2];
  __uint128_t u128;
};
static_assert(sizeof(Simd128) == 16, "Simd128 size must be 16 bytes");
static_assert(alignof(Simd128) == 16, "Simd128 alignment must be 16 bytes");

extern "C" uint64_t get_fp64_literal();

inline __uint128_t MakeF32x4(float f1, float f2, float f3, float f4) {
  float array[] = {f1, f2, f3, f4};
  return std::bit_cast<__uint128_t>(array);
}

inline __uint128_t MakeF64x2(double d1, double d2) {
  double array[] = {d1, d2};
  return std::bit_cast<__uint128_t>(array);
}

constexpr __uint128_t MakeUInt128(uint64_t low, uint64_t high) {
  return (static_cast<__uint128_t>(high) << 64) | static_cast<__uint128_t>(low);
}

constexpr __uint128_t MakeU32x4(uint32_t u0, uint32_t u1, uint32_t u2, uint32_t u3) {
  return (static_cast<__uint128_t>(u3) << 96) | (static_cast<__uint128_t>(u2) << 64) |
         (static_cast<__uint128_t>(u1) << 32) | static_cast<__uint128_t>(u0);
}

inline uint32_t AsU32(float f) {
  return std::bit_cast<uint32_t>(f);
}

inline uint64_t AsU64(double d) {
  return std::bit_cast<uint64_t>(d);
}

constexpr uint64_t MakeNZCV(uint64_t nzcv) {
  return nzcv << 28;
}

// Floating-point literals
constexpr uint32_t kOneF32AsInteger = 0x3f80'0000U;
constexpr uint64_t kOneF64AsInteger = 0x3ff0'0000'0000'0000ULL;
constexpr uint32_t kDefaultNaN32AsInteger = 0x7fc0'0000U;
constexpr uint64_t kDefaultNaN64AsInteger = 0x7ff8'0000'0000'0000ULL;
constexpr uint32_t kTwoToPow64F32AsInteger = 0x5f80'0000U;
constexpr uint32_t kQuietNaN32AsInteger = kDefaultNaN32AsInteger;
constexpr uint64_t kQuietNaN64AsInteger = kDefaultNaN64AsInteger;
constexpr uint32_t kNegativeQuietNaN32AsInteger = kDefaultNaN32AsInteger ^ 0x8000'0000U;
constexpr uint64_t kNegativeQuietNaN64 = kDefaultNaN64AsInteger ^ 0x8000'0000'0000'0000ULL;
// There are multiple quiet and signaling NaNs. These are the ones that have the LSB "on".
constexpr uint32_t kSignalingNaN32AsInteger_1 = 0x7f80'0001U;
constexpr uint64_t kSignalingNaN64AsInteger_1 = 0x7ff0'0000'0000'0001ULL;
constexpr uint32_t kQuietNaN32AsInteger_1 = kQuietNaN32AsInteger | 1;
constexpr uint64_t kQuietNaN64AsInteger_1 = kQuietNaN64AsInteger | 1;

constexpr uint32_t kFpcrFzBit = 1U << 24;
constexpr uint32_t kFpcrDnBit = 1U << 25;
constexpr uint32_t kFpcrRModeTieEven = 0b00U << 22;
constexpr uint32_t kFpcrRModePosInf = 0b01U << 22;
constexpr uint32_t kFpcrRModeNegInf = 0b10U << 22;
constexpr uint32_t kFpcrRModeZero = 0b11U << 22;
constexpr uint32_t kFpcrIdeBit = 1 << 15;
constexpr uint32_t kFpcrIxeBit = 1 << 12;
constexpr uint32_t kFpcrUfeBit = 1 << 11;
constexpr uint32_t kFpcrOfeBit = 1 << 10;
constexpr uint32_t kFpcrDzeBit = 1 << 9;
constexpr uint32_t kFpcrIoeBit = 1 << 8;

constexpr uint32_t kFpsrQcBit = 1U << 27;
constexpr uint32_t kFpsrIdcBit = 1 << 7;  // Input Denormal cumulative exception flag.
constexpr uint32_t kFpsrIxcBit = 1 << 4;  // Inexact cumulative exception flag.
constexpr uint32_t kFpsrUfcBit = 1 << 3;  // Underflow cumulative exception flag.
constexpr uint32_t kFpsrOfcBit = 1 << 2;  // Overflow cumulative exception flag.
constexpr uint32_t kFpsrDzcBit = 1 << 1;  // Division by Zero cumulative exception flag.
constexpr uint32_t kFpsrIocBit = 1 << 0;  // Invalid Operation cumulative exception flag.

#if defined(BERBERIS_EMULATION_TEST)
#include "utility-emu-impl.h"
#include "utility-emu.h"
#elifdef __aarch64__
#include "utility-aarch64.h"
#else
#error "Unsupported architecture"
#endif

#endif  // BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_H_
