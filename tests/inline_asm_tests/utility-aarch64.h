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

#ifndef BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_AARCH64_H_
#define BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_AARCH64_H_

#define ASM_INSN_EXPAND(...) __VA_ARGS__

// We turn off clang-format here because it would place ASM like so:
//
//   asm("msr fpsr, xzr\n\t" ASM
//       "\n\t"
//       "mrs %x1, fpsr"
//       : "=w"(res), "=r"(fpsr)
//       : "w"(arg));

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(ASM) \
  [](uint64_t arg) -> uint64_t {                          \
    uint64_t res;                                         \
    asm(ASM : "=&r"(res) : "r"(arg) : "cc");              \
    return res;                                           \
  }

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(ASM) \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t {           \
    uint64_t res;                                          \
    asm(ASM : "=&r"(res) : "r"(arg1), "r"(arg2) : "cc");   \
    return res;                                            \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_F_RES_RF_ARG(ASM)     \
  [](uint64_t arg1, uint64_t nzcv) -> uint64_t { \
    asm("msr nzcv, %x0\n\t"                      \
        ASM "\n\t"                               \
        "mrs %x0, nzcv\n\t"                      \
        : "+r"(nzcv)                             \
        : "r"(arg1)                              \
        : "cc");                                 \
    return nzcv;                                 \
  }

#define ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG(ASM)                   \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> uint64_t { \
    asm("msr nzcv, %x0\n\t"                                     \
        ASM "\n\t"                                              \
        "mrs %x0, nzcv\n\t"                                     \
        : "+r"(nzcv)                                            \
        : "r"(arg1), "r"(arg2)                                  \
        : "cc");                                                \
    return nzcv;                                                \
  }

#define ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG(ASM)                         \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t nzcv) -> uint64_t { \
    asm("msr nzcv, %x0\n\t"                                           \
        ASM "\n\t"                                                    \
        "mrs %x0, nzcv"                                               \
        : "+r"(nzcv)                                                  \
        : "w"(arg1), "w"(arg2)                                        \
        : "cc");                                                      \
    return nzcv;                                                      \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_R_INOUT(ASM) \
  [](uint64_t initial) -> uint64_t {    \
    uint64_t res = initial;             \
    asm(ASM : "+r"(res));               \
    return res;                         \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_CLOBBER(ASM, CLOBBERS)            \
  [](uint64_t initial, uint64_t arg1, uint64_t arg2) -> uint64_t {          \
    uint64_t res = initial;                                                 \
    asm(ASM : "+r"(res) : "r"(arg1), "r"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_W_ARG_CLOBBER(ASM, CLOBBERS)  \
  [](uint64_t addr_in, __uint128_t arg) -> uint64_t {            \
    uint64_t addr = addr_in;                                     \
    asm(ASM : "+r"(addr) : "w"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return addr;                                                 \
  }

#define ASM_INSN_WRAP_FUNC_R_RES(ASM) \
  []() -> uint64_t {                  \
    uint64_t res;                     \
    asm(ASM : "=r"(res));             \
    return res;                       \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_0_ARG(ASM) \
  [](uint64_t arg) -> uint64_t {            \
    uint64_t res;                           \
    asm(ASM : "=r"(res) : "0"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(ASM, CLOBBERS) \
  []() -> uint64_t {                                    \
    uint64_t res;                                       \
    asm(ASM : "=r"(res) : : ASM_INSN_EXPAND CLOBBERS);  \
    return res;                                         \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R_ARG(ASM) \
  [](uint64_t arg) -> uint64_t {            \
    uint64_t res;                           \
    asm(ASM : "=r"(res) : "r"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG(ASM)                 \
  [](uint64_t arg1, uint64_t arg2, uint64_t arg3) -> uint64_t { \
    uint64_t res;                                               \
    asm(ASM : "=r"(res) : "r"(arg1), "r"(arg2), "r"(arg3));     \
    return res;                                                 \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R0_ARG(ASM)     \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t { \
    uint64_t res;                                \
    asm(ASM : "=r"(res) : "r"(arg1), "0"(arg2)); \
    return res;                                  \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RR_ARG(ASM)     \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t { \
    uint64_t res;                                \
    asm(ASM : "=r"(res) : "r"(arg1), "r"(arg2)); \
    return res;                                  \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_W_ARG(ASM) \
  [](__uint128_t arg) -> uint64_t {         \
    uint64_t res;                           \
    asm(ASM : "=r"(res) : "w"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_W_ARG_CLOBBER(ASM, CLOBBERS)   \
  [](__uint128_t arg) -> uint64_t {                             \
    uint64_t res;                                               \
    asm(ASM : "=r"(res) : "w"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                 \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_WW_ARG(ASM)           \
  [](__uint128_t arg1, __uint128_t arg2) -> uint64_t { \
    uint64_t res;                                      \
    asm(ASM : "=r"(res) : "w"(arg1), "w"(arg2));       \
    return res;                                        \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)              \
  [](__uint128_t arg1, __uint128_t arg2) -> uint64_t {                      \
    uint64_t res;                                                           \
    asm(ASM : "=r"(res) : "w"(arg1), "w"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_FWW_ARG(ASM)                                           \
  [](uint64_t nzcv, __uint128_t arg1, __uint128_t arg2) -> __uint128_t {                \
    __uint128_t res;                                                                    \
    asm("msr nzcv, %x1\n\t" ASM : "=w"(res), "+r"(nzcv) : "w"(arg1), "w"(arg2) : "cc"); \
    return res;                                                                         \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_RF_RES_F_ARG(ASM)            \
  [](uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                       \
    asm("msr nzcv, %x1\n\t"                             \
        ASM "\n\t"                                      \
        "mrs %x1, nzcv\n\t"                             \
        : "=r"(res), "+r"(nzcv)                         \
        :                                               \
        : "cc");                                        \
    return {res, nzcv};                                 \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG(ASM)                          \
  [](uint64_t arg1, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                                      \
    asm("msr nzcv, %x1\n\t"                                            \
        ASM "\n\t"                                                     \
        "mrs %x1, nzcv\n\t"                                            \
        : "=r"(res), "+r"(nzcv)                                        \
        : "r"(arg1)                                                    \
        : "cc");                                                       \
    return {res, nzcv};                                                \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG(ASM)                                        \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                                                     \
    asm("msr nzcv, %x1\n\t"                                                           \
        ASM "\n\t"                                                                    \
        "mrs %x1, nzcv\n\t"                                                           \
        : "=r"(res), "+r"(nzcv)                                                       \
        : "r"(arg1), "r"(arg2)                                                        \
        : "cc");                                                                      \
    return {res, nzcv};                                                               \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(ASM, CLOBBERS)            \
  []() -> std::tuple<uint64_t, uint64_t> {                          \
    uint64_t res1, res2;                                            \
    asm(ASM : "=r"(res1), "=r"(res2) : : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2};                                            \
  }

#define ASM_INSN_WRAP_FUNC_RRR_RES_CLOBBER(ASM, CLOBBERS)                       \
  []() -> std::tuple<uint64_t, uint64_t, uint64_t> {                            \
    uint64_t res1, res2, res3;                                                  \
    asm(ASM : "=r"(res1), "=r"(res2), "=r"(res3) : : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2, res3};                                                  \
  }

#define ASM_INSN_WRAP_FUNC_VOID_R_INOUT_WW_CLOBBER(ASM, CLOBBERS)                     \
  [](uint64_t addr_in, __uint128_t arg1, __uint128_t arg2) -> uint64_t {              \
    uint64_t addr = addr_in;                                                          \
    asm volatile(ASM : "+r"(addr) : "w"(arg1), "w"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return addr;                                                                      \
  }

#define ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER(ASM, CLOBBERS)         \
  [](uint64_t arg1, __uint128_t arg2) {                           \
    asm(ASM : : "r"(arg1), "w"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER(ASM, CLOBBERS)         \
  [](__uint128_t arg1, uint64_t arg2) {                           \
    asm(ASM : : "w"(arg1), "r"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWR_CLOBBER(ASM, CLOBBERS)                            \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t arg3) {                             \
    asm volatile(ASM : : "w"(arg1), "w"(arg2), "r"(arg3) : ASM_INSN_EXPAND CLOBBERS); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(ASM, CLOBBERS)                             \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, uint64_t arg4) {             \
    asm(ASM : : "w"(arg1), "w"(arg2), "w"(arg3), "r"(arg4) : ASM_INSN_EXPAND CLOBBERS); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(ASM, CLOBBERS)                                       \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, uint64_t arg5) {      \
    asm(ASM : : "w"(arg1), "w"(arg2), "w"(arg3), "w"(arg4), "r"(arg5) : ASM_INSN_EXPAND CLOBBERS); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES(ASM) \
  []() -> __uint128_t {               \
    __uint128_t res;                  \
    asm(ASM : "=w"(res));             \
    return res;                       \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(ASM, CLOBBERS) \
  []() -> __uint128_t {                                 \
    __uint128_t res;                                    \
    asm(ASM : "=w"(res) : : ASM_INSN_EXPAND CLOBBERS);  \
    return res;                                         \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_0_ARG(ASM) \
  [](__uint128_t arg) -> __uint128_t {      \
    __uint128_t res;                        \
    asm(ASM : "=w"(res) : "0"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_ARG(ASM) \
  [](uint64_t arg) -> __uint128_t {         \
    __uint128_t res;                        \
    asm(ASM : "=w"(res) : "r"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER(ASM, CLOBBERS)   \
  [](uint64_t arg) -> __uint128_t {                             \
    __uint128_t res;                                            \
    asm(ASM : "=w"(res) : "r"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                 \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_INOUT_R_ARG_CLOBBER(ASM, CLOBBERS)       \
  [](uint64_t addr_in, uint64_t arg) -> std::tuple<__uint128_t, uint64_t> { \
    __uint128_t res;                                                        \
    uint64_t addr = addr_in;                                                \
    asm(ASM : "=w"(res), "+r"(addr) : "r"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return {res, addr};                                                     \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG(ASM)         \
  [](uint64_t arg1, __uint128_t arg2) -> __uint128_t { \
    __uint128_t res;                                   \
    asm(ASM : "=w"(res) : "r"(arg1), "0"(arg2));       \
    return res;                                        \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER(ASM, CLOBBERS)            \
  [](uint64_t arg1, __uint128_t arg2) -> __uint128_t {                      \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "r"(arg1), "0"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_RR_CLOBBER(ASM, CLOBBERS)                  \
  [](uint64_t arg1, uint64_t arg2) -> __uint128_t {                         \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "r"(arg1), "r"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(ASM)                                         \
  [](uint64_t arg1, uint64_t arg2, __uint128_t arg3, __uint128_t arg4) -> __uint128_t { \
    __uint128_t res;                                                                    \
    asm(ASM : "=w"(res) : "r"(arg1), "r"(arg2), "w"(arg3), "w"(arg4));                  \
    return res;                                                                         \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_W_ARG(ASM) \
  [](__uint128_t arg) -> __uint128_t {      \
    __uint128_t res;                        \
    asm(ASM : "=w"(res) : "w"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_W0_ARG(ASM)              \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t { \
    __uint128_t res;                                      \
    asm(ASM : "=w"(res) : "w"(arg1), "0"(arg2));          \
    return res;                                           \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_W_RES_WC_ARG(ASM)          \
  [](__uint128_t arg, uint32_t fpcr) -> __uint128_t { \
    __uint128_t res;                                  \
    asm("msr fpcr, %x2\n\t"                           \
        ASM "\n\t"                                    \
        "msr fpcr, xzr"                               \
        : "=w"(res)                                   \
        : "w"(arg), "r"(fpcr));                       \
    return res;                                       \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_W_RES_WW_ARG(ASM)              \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t { \
    __uint128_t res;                                      \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2));          \
    return res;                                           \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)              \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                   \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WX_ARG(ASM)              \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t { \
    __uint128_t res;                                      \
    asm(ASM : "=w"(res) : "w"(arg1), "x"(arg2));          \
    return res;                                           \
  }

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG(ASM) \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {  \
    __uint128_t res;                                       \
    asm(ASM : "=&w"(res) : "w"(arg1), "x"(arg2));          \
    return res;                                            \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG(ASM)                               \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t { \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "0"(arg3));                 \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG(ASM)                               \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t { \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "w"(arg1), "x"(arg2), "0"(arg3));                 \
    return res;                                                             \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_W_RES_WWC_ARG(ASM)                            \
  [](__uint128_t arg1, __uint128_t arg2, uint32_t fpcr) -> __uint128_t { \
    __uint128_t res;                                                     \
    asm("msr fpcr, %x3\n\t"                                              \
        ASM "\n\t"                                                       \
        "msr fpcr, xzr"                                                  \
        : "=w"(res)                                                      \
        : "w"(arg1), "w"(arg2), "r"(fpcr));                              \
    return res;                                                          \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_W_RES_WWW_ARG(ASM)                               \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t { \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "w"(arg3));                 \
    return res;                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWW_CLOBBER(ASM, CLOBBERS)                            \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t {            \
    __uint128_t res;                                                                   \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "w"(arg3) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                                        \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWW0_CLOBBER(ASM, CLOBBERS)                                     \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t dst_in) -> __uint128_t {  \
    __uint128_t res = dst_in;                                                                    \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "w"(arg3), "0"(res) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                                                  \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWW_CLOBBER(ASM, CLOBBERS)                                      \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4) -> __uint128_t {     \
    __uint128_t res;                                                                              \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "w"(arg3), "w"(arg4) : ASM_INSN_EXPAND CLOBBERS); \
    return res;                                                                                   \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWW0_CLOBBER(ASM, CLOBBERS)                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, __uint128_t dst_in) \
      -> __uint128_t {                                                                           \
    __uint128_t res = dst_in;                                                                    \
    asm(ASM                                                                                      \
        : "=w"(res)                                                                              \
        : "w"(arg1), "w"(arg2), "w"(arg3), "w"(arg4), "0"(res)                                   \
        : ASM_INSN_EXPAND CLOBBERS);                                                             \
    return res;                                                                                  \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWWW_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, __uint128_t arg5) \
      -> __uint128_t {                                                                         \
    __uint128_t res;                                                                           \
    asm(ASM                                                                                    \
        : "=w"(res)                                                                            \
        : "w"(arg1), "w"(arg2), "w"(arg3), "w"(arg4), "w"(arg5)                                \
        : ASM_INSN_EXPAND CLOBBERS);                                                           \
    return res;                                                                                \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWWW0_CLOBBER(ASM, CLOBBERS)            \
  [](__uint128_t arg1,                                                    \
     __uint128_t arg2,                                                    \
     __uint128_t arg3,                                                    \
     __uint128_t arg4,                                                    \
     __uint128_t arg5,                                                    \
     __uint128_t dst_in) -> __uint128_t {                                 \
    __uint128_t res = dst_in;                                             \
    asm(ASM                                                               \
        : "=w"(res)                                                       \
        : "w"(arg1), "w"(arg2), "w"(arg3), "w"(arg4), "w"(arg5), "0"(res) \
        : ASM_INSN_EXPAND CLOBBERS);                                      \
    return res;                                                           \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_WQ_RES_R_WW_ARG(ASM)                                                \
  [](uint64_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                                           \
    uint64_t fpsr;                                                                             \
    asm("msr fpsr, xzr\n\t"                                                                    \
        ASM "\n\t"                                                                             \
        "mrs %x1, fpsr"                                                                        \
        : "=w"(res), "=r"(fpsr)                                                                \
        : "r"(arg1), "w"(arg2), "w"(arg3));                                                    \
    return {res, fpsr};                                                                        \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG(ASM)                 \
  [](__uint128_t arg) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                         \
    uint64_t fpsr;                                           \
    asm("msr fpsr, xzr\n\t"                                  \
        ASM "\n\t"                                           \
        "mrs %x1, fpsr"                                      \
        : "=w"(res), "=r"(fpsr)                              \
        : "w"(arg));                                         \
    return {res, fpsr};                                      \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG(ASM)                                   \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                            \
    uint64_t fpsr;                                                              \
    asm("msr fpsr, xzr\n\t"                                                     \
        ASM "\n\t"                                                              \
        "mrs %x1, fpsr"                                                         \
        : "=w"(res), "=r"(fpsr)                                                 \
        : "w"(arg1), "0"(arg2));                                                \
    return {res, fpsr};                                                         \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG(ASM)                                   \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                            \
    uint64_t fpsr;                                                              \
    asm("msr fpsr, xzr\n\t"                                                     \
        ASM "\n\t"                                                              \
        "mrs %x1, fpsr"                                                         \
        : "=w"(res), "=r"(fpsr)                                                 \
        : "w"(arg1), "w"(arg2));                                                \
    return {res, fpsr};                                                         \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG(ASM)                                   \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                            \
    uint64_t fpsr;                                                              \
    asm("msr fpsr, xzr\n\t"                                                     \
        ASM "\n\t"                                                              \
        "mrs %x1, fpsr"                                                         \
        : "=w"(res), "=r"(fpsr)                                                 \
        : "w"(arg1), "x"(arg2));                                                \
    return {res, fpsr};                                                         \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG(ASM)                                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                                              \
    uint64_t fpsr;                                                                                \
    asm("msr fpsr, xzr\n\t"                                                                       \
        ASM "\n\t"                                                                                \
        "mrs %x1, fpsr"                                                                           \
        : "=w"(res), "=r"(fpsr)                                                                   \
        : "w"(arg1), "w"(arg2), "0"(arg3));                                                       \
    return {res, fpsr};                                                                           \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG(ASM)                                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                                              \
    uint64_t fpsr;                                                                                \
    asm("msr fpsr, xzr\n\t"                                                                       \
        ASM "\n\t"                                                                                \
        "mrs %x1, fpsr"                                                                           \
        : "=w"(res), "=r"(fpsr)                                                                   \
        : "w"(arg1), "x"(arg2), "0"(arg3));                                                       \
    return {res, fpsr};                                                                           \
  }

#define ASM_INSN_WRAP_FUNC_FCMP_WW_ARG(ASM)                                     \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<uint64_t, uint32_t> {    \
    uint64_t nzcv;                                                              \
    uint64_t fpsr;                                                              \
    asm("msr fpsr, xzr\n\t"                                                     \
        ASM "\n\t"                                                              \
        "mrs %x0, nzcv\n\t"                                                     \
        "mrs %x1, fpsr"                                                         \
        : "=r"(nzcv), "=r"(fpsr)                                                \
        : "w"(arg1), "w"(arg2)                                                  \
        : "cc");                                                                \
    return {nzcv, static_cast<uint32_t>(fpsr)};                                 \
  }

#define ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG(ASM)                                               \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t nzcv_in) -> std::tuple<uint64_t, uint32_t> { \
    uint64_t nzcv_out;                                                                      \
    uint64_t fpsr;                                                                          \
    asm("msr nzcv, %x2\n\t"                                                                 \
        "msr fpsr, xzr\n\t"                                                                 \
        ASM "\n\t"                                                                          \
        "mrs %x0, nzcv\n\t"                                                                 \
        "mrs %x1, fpsr"                                                                     \
        : "=r"(nzcv_out), "=r"(fpsr)                                                        \
        : "r"(nzcv_in), "w"(arg1), "w"(arg2)                                                \
        : "cc");                                                                            \
    return {nzcv_out, static_cast<uint32_t>(fpsr)};                                         \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_WR_INOUT_CLOBBER(ASM, CLOBBERS)                        \
  [](__uint128_t dst_in, uint64_t addr_in) -> std::tuple<__uint128_t, uint64_t> { \
    __uint128_t res = dst_in;                                                     \
    uint64_t addr = addr_in;                                                      \
    asm(ASM : "+w"(res), "+r"(addr) : : ASM_INSN_EXPAND CLOBBERS);                \
    return {res, addr};                                                           \
  }

#define ASM_INSN_WRAP_FUNC_WR_INOUT_R_ARG_CLOBBER(ASM, CLOBBERS)                                \
  [](__uint128_t dst_in, uint64_t addr_in, uint64_t arg) -> std::tuple<__uint128_t, uint64_t> { \
    __uint128_t res = dst_in;                                                                   \
    uint64_t addr = addr_in;                                                                    \
    asm(ASM : "+w"(res), "+r"(addr) : "r"(arg) : ASM_INSN_EXPAND CLOBBERS);                     \
    return {res, addr};                                                                         \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)               \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t> {                 \
    __uint128_t res1, res2;                                                  \
    asm(ASM : "=w"(res1), "=w"(res2) : "r"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2};                                                     \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER(ASM, CLOBBERS)                \
  [](uint64_t addr_in) -> std::tuple<__uint128_t, __uint128_t, uint64_t> {      \
    __uint128_t res1, res2;                                                     \
    uint64_t addr = addr_in;                                                    \
    asm(ASM : "=w"(res1), "=w"(res2), "+r"(addr) : : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2, addr};                                                  \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)                          \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, __uint128_t> {       \
    __uint128_t res1, res2;                                                              \
    asm(ASM : "=w"(res1), "=w"(res2) : "w"(arg1), "w"(arg2) : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2};                                                                 \
  }

#define ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                          \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t, __uint128_t> {                \
    __uint128_t res1, res2, res3;                                                        \
    asm(ASM : "=w"(res1), "=w"(res2), "=w"(res3) : "r"(arg) : ASM_INSN_EXPAND CLOBBERS); \
    return {res1, res2, res3};                                                           \
  }

#define ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                       \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t, __uint128_t, __uint128_t> { \
    __uint128_t res1, res2, res3, res4;                                                \
    asm(ASM                                                                            \
        : "=w"(res1), "=w"(res2), "=w"(res3), "=w"(res4)                               \
        : "r"(arg)                                                                     \
        : ASM_INSN_EXPAND CLOBBERS);                                                   \
    return {res1, res2, res3, res4};                                                   \
  }

#define ASM_INSN_WRAP_VOID_RWW_ARG(ASM)                               \
  [](void* addr, __uint128_t val1, __uint128_t val2) {                \
    asm volatile(ASM : : "r"(addr), "w"(val1), "w"(val2) : "memory"); \
  }

#define ASM_INSN_WRAP_VOID_R_INOUT_WW_ARG(ASM)                       \
  [](auto*& ptr, __uint128_t val1, __uint128_t val2) {               \
    asm volatile(ASM : "+r"(ptr) : "w"(val1), "w"(val2) : "memory"); \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY(ASM)              \
  [](auto initial, auto arg, auto* ptr) {                          \
    using T = std::decay_t<decltype(initial)>;                     \
    T res = initial;                                               \
    asm volatile(ASM : "+r"(res) : "r"(arg), "r"(ptr) : "memory"); \
    return res;                                                    \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY(ASM)                    \
  [](auto arg, auto* ptr) {                                            \
    using T = std::remove_pointer_t<std::decay_t<decltype(ptr)>>;      \
    T old_val;                                                         \
    asm volatile(ASM : "=r"(old_val) : "r"(arg), "r"(ptr) : "memory"); \
    return old_val;                                                    \
  }

#define ASM_INSN_WRAP_VOID_R_ARG(ASM) [](auto arg) { asm volatile(ASM : : "r"(arg) : "memory"); }

#define ASM_INSN_WRAP_VOID_RR_ARG_MEMORY(ASM) \
  [](auto arg, auto* ptr) { asm volatile(ASM : : "r"(arg), "r"(ptr) : "memory"); }

#define ASM_INSN_WRAP_FUNC_RR_RES_R_ARG_MEMORY(ASM)                   \
  [](auto* ptr) {                                                     \
    using T = std::remove_pointer_t<std::decay_t<decltype(ptr)>>;     \
    T res1;                                                           \
    T res2;                                                           \
    asm volatile(ASM : "=r"(res1), "=r"(res2) : "r"(ptr) : "memory"); \
    return std::tuple{res1, res2};                                    \
  }

#define ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY(ASM)        \
  [](auto* ptr) -> std::tuple<uint64_t, uint64_t> {                     \
    uint64_t res1;                                                      \
    uint64_t res2;                                                      \
    asm volatile(ASM : "=&r"(res1), "=&r"(res2) : "r"(ptr) : "memory"); \
    return {res1, res2};                                                \
  }

#define ASM_INSN_WRAP_FUNC_XX_RES_R_ARG_MEMORY(ASM)                   \
  [](auto* ptr) -> std::tuple<uint64_t, uint64_t> {                   \
    uint64_t res1;                                                    \
    uint64_t res2;                                                    \
    asm volatile(ASM : "=r"(res1), "=r"(res2) : "r"(ptr) : "memory"); \
    return {res1, res2};                                              \
  }

#define ASM_INSN_WRAP_VOID_RRR_ARG_MEMORY(ASM)                       \
  [](auto arg1, auto arg2, auto* ptr) {                              \
    asm volatile(ASM : : "r"(arg1), "r"(arg2), "r"(ptr) : "memory"); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RRR_ARG_MEMORY(ASM)                              \
  [](auto arg1, auto arg2, auto* ptr) {                                           \
    uint32_t status;                                                              \
    asm volatile(ASM : "=r"(status) : "r"(arg1), "r"(arg2), "r"(ptr) : "memory"); \
    return status;                                                                \
  }

#define ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY(ASM)        \
  [](auto arg, auto* ptr) -> uint64_t {                                 \
    uint64_t old_val;                                                   \
    asm volatile(ASM : "=&r"(old_val) : "r"(arg), "r"(ptr) : "memory"); \
    return old_val;                                                     \
  }

#define ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY(ASM)                  \
  [](auto arg1, auto arg2, auto* ptr) {                                            \
    uint32_t status;                                                               \
    asm volatile(ASM : "=&r"(status) : "r"(arg1), "r"(arg2), "r"(ptr) : "memory"); \
    return status;                                                                 \
  }

#define ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(ASM, CLOBBERS)                \
  [](auto arg1, auto arg2, auto arg3, auto arg4, auto* ptr)                       \
      -> std::tuple<std::decay_t<decltype(arg1)>, std::decay_t<decltype(arg2)>> { \
    using T1 = std::decay_t<decltype(arg1)>;                                      \
    using T2 = std::decay_t<decltype(arg2)>;                                      \
    T1 res1;                                                                      \
    T2 res2;                                                                      \
    asm volatile(ASM                                                              \
                 : "=r"(res1), "=r"(res2)                                         \
                 : "r"(arg1), "r"(arg2), "r"(arg3), "r"(arg4), "r"(ptr)           \
                 : ASM_INSN_EXPAND CLOBBERS);                                     \
    return {res1, res2};                                                          \
  }

// Some emulators may not support the FPSR.QC (Q) bit.
// We define IsQcBitSet and these macros in utility-aarch64.h so that they
// can be overridden in emulator-specific utility headers (e.g., utility-emu.h)
// to support running tests on emulators without Q bit support (like VIXL).
inline bool IsQcBitSet(uint32_t fpsr) {
  return (fpsr & kFpsrQcBit) != 0;
}

#define ASSERT_NO_Q_BIT(fpsr) ASSERT_FALSE(IsQcBitSet(fpsr))
#define ASSERT_Q_BIT(fpsr) ASSERT_TRUE(IsQcBitSet(fpsr))

#define FPSR_BITS_TO_TEST \
  kFpsrIocBit, kFpsrDzcBit, kFpsrOfcBit, kFpsrUfcBit, kFpsrIxcBit, kFpsrIdcBit, kFpsrQcBit

#endif  // BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_AARCH64_H_
