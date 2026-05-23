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

// We turn off clang-format here because it would place ASM like so:
//
//   asm("msr fpsr, xzr\n\t" ASM
//       "\n\t"
//       "mrs %1, fpsr"
//       : "=w"(res), "=r"(fpsr)
//       : "w"(arg));

// clang-format off
#define ASM_INSN_WRAP_FUNC_F_RES_RF_ARG(ASM)     \
  [](uint64_t arg1, uint64_t nzcv) -> uint64_t { \
    asm("msr nzcv, %x0\n\t"                      \
        ASM "\n\t"                               \
        "mrs %x0, nzcv\n\t"                      \
        : "+r"(nzcv)                             \
        : "r"(arg1));                            \
    return nzcv;                                 \
  }

#define ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG(ASM)                   \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> uint64_t { \
    asm("msr nzcv, %x0\n\t"                                     \
        ASM "\n\t"                                              \
        "mrs %x0, nzcv\n\t"                                     \
        : "+r"(nzcv)                                            \
        : "r"(arg1), "r"(arg2));                                \
    return nzcv;                                                \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_R_RES_0_ARG(ASM) \
  [](uint64_t arg) -> uint64_t {            \
    uint64_t res;                           \
    asm(ASM : "=r"(res) : "0"(arg));        \
    return res;                             \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R_ARG(ASM) \
  [](uint64_t arg) -> uint64_t {            \
    uint64_t res;                           \
    asm(ASM : "=r"(res) : "r"(arg));        \
    return res;                             \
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

// clang-format off
#define ASM_INSN_WRAP_FUNC_RF_RES_F_ARG(ASM)            \
  [](uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                       \
    asm("msr nzcv, %x1\n\t"                             \
        ASM "\n\t"                                      \
        "mrs %x1, nzcv\n\t"                             \
        : "=r"(res), "+r"(nzcv));                       \
    return {res, nzcv};                                 \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG(ASM)                          \
  [](uint64_t arg1, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                                      \
    asm("msr nzcv, %x1\n\t"                                            \
        ASM "\n\t"                                                     \
        "mrs %x1, nzcv\n\t"                                            \
        : "=r"(res), "+r"(nzcv)                                        \
        : "r"(arg1));                                                  \
    return {res, nzcv};                                                \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG(ASM)                                        \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> { \
    uint64_t res;                                                                     \
    asm("msr nzcv, %x1\n\t"                                                           \
        ASM "\n\t"                                                                    \
        "mrs %x1, nzcv\n\t"                                                           \
        : "=r"(res), "+r"(nzcv)                                                       \
        : "r"(arg1), "r"(arg2));                                                      \
    return {res, nzcv};                                                               \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_W_RES(ASM) \
  []() -> __uint128_t {               \
    __uint128_t res;                  \
    asm(ASM : "=w"(res));             \
    return res;                       \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_ARG(ASM) \
  [](uint64_t arg) -> __uint128_t {         \
    __uint128_t res;                        \
    asm(ASM : "=w"(res) : "r"(arg));        \
    return res;                             \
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

#define ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG(ASM)                               \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t { \
    __uint128_t res;                                                        \
    asm(ASM : "=w"(res) : "w"(arg1), "w"(arg2), "0"(arg3));                 \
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

// clang-format off
#define ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG(ASM)                 \
  [](__uint128_t arg) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                         \
    uint64_t fpsr;                                           \
    asm("msr fpsr, xzr\n\t"                                  \
        ASM "\n\t"                                           \
        "mrs %1, fpsr"                                       \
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
        "mrs %1, fpsr"                                                          \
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
        "mrs %1, fpsr"                                                          \
        : "=w"(res), "=r"(fpsr)                                                 \
        : "w"(arg1), "w"(arg2));                                                \
    return {res, fpsr};                                                         \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG(ASM)                                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    __uint128_t res;                                                                              \
    uint64_t fpsr;                                                                                \
    asm("msr fpsr, xzr\n\t"                                                                       \
        ASM "\n\t"                                                                                \
        "mrs %1, fpsr"                                                                            \
        : "=w"(res), "=r"(fpsr)                                                                   \
        : "w"(arg1), "w"(arg2), "0"(arg3));                                                       \
    return {res, fpsr};                                                                           \
  }
// clang-format on

#endif  // BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_AARCH64_H_
