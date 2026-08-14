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

#ifndef BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_EMU_H_
#define BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_EMU_H_

#define ASM_INSN_EXPAND(...) __VA_ARGS__

// We turn off clang-format here because it would place ASM like so:
//
//   asm("msr fpsr, xzr\n\t" ASM
//       "\n\t"
//       "mrs %x1, fpsr"
//       : "=w"(res), "=r"(fpsr)
//       : "w"(arg));

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_R_ARG(ASM)                                   \
  [](uint64_t arg) -> uint64_t {                                                            \
    return std::get<0>(                                                                     \
        berberis::InterpretArm<ASM, "=&r:r", "cc", std::tuple<uint64_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_R_RES_RR_ARG(ASM)                                 \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t {                                           \
    return std::get<0>(berberis::InterpretArm<ASM, "=&r:r:r", "cc", std::tuple<uint64_t>>( \
        std::tuple{arg1, arg2}));                                                          \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_F_RES_RF_ARG(ASM)                                                  \
  [](uint64_t arg1, uint64_t nzcv) -> uint64_t {                                              \
    return std::get<0>(berberis::InterpretArm<"msr nzcv, %x0\n\t"                             \
                                              ASM "\n\t"                                      \
                                              "mrs %x0, nzcv\n\t",                            \
                                              "+r:r",                                         \
                                              "cc",                                           \
                                              std::tuple<uint64_t>>(std::tuple{nzcv, arg1})); \
  }

#define ASM_INSN_WRAP_FUNC_F_RES_RRF_ARG(ASM)                                        \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> uint64_t {                      \
    return std::get<0>(                                                              \
        berberis::InterpretArm<"msr nzcv, %x0\n\t"                                   \
                               ASM "\n\t"                                            \
                               "mrs %x0, nzcv\n\t",                                  \
                               "+r:r:r",                                             \
                               "cc",                                                 \
                               std::tuple<uint64_t>>(std::tuple{nzcv, arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_F_RES_WWF_ARG(ASM)                                        \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t nzcv) -> uint64_t {                \
    return std::get<0>(                                                              \
        berberis::InterpretArm<"msr nzcv, %x0\n\t"                                   \
                               ASM "\n\t"                                            \
                               "mrs %x0, nzcv\n\t",                                  \
                               "+r:w:w",                                             \
                               "cc",                                                 \
                               std::tuple<uint64_t>>(std::tuple{nzcv, arg1, arg2})); \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_R_INOUT(ASM)                                                    \
  [](uint64_t initial) -> uint64_t {                                                       \
    return std::get<0>(                                                                    \
        berberis::InterpretArm<ASM, "+r", "", std::tuple<uint64_t>>(std::tuple{initial})); \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_CLOBBER(ASM, CLOBBERS)                        \
  [](uint64_t initial, uint64_t arg1, uint64_t arg2) -> uint64_t {                      \
    return std::get<0>(                                                                 \
        berberis::InterpretArm<ASM,                                                     \
                               "+r:r:r",                                                \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),   \
                               std::tuple<uint64_t>>(std::tuple{initial, arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_W_ARG_CLOBBER(ASM, CLOBBERS)                       \
  [](uint64_t addr_in, __uint128_t arg) -> uint64_t {                                 \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "+r:w",                                                \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<uint64_t>>(std::tuple{addr_in, arg}));      \
  }

#define ASM_INSN_WRAP_FUNC_R_RES(ASM)                                                 \
  []() -> uint64_t {                                                                  \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM, "=r", "", std::tuple<uint64_t>>(std::tuple<>{})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_0_ARG(ASM)                                              \
  [](uint64_t arg) -> uint64_t {                                                         \
    return std::get<0>(                                                                  \
        berberis::InterpretArm<ASM, "=r:0", "", std::tuple<uint64_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_CLOBBER(ASM, CLOBBERS)                                        \
  []() -> uint64_t {                                                                           \
    return std::get<0>(                                                                        \
        berberis::InterpretArm<ASM, "=r", "x30:x9:cc", std::tuple<uint64_t>>(std::tuple<>{})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R_ARG(ASM)                                              \
  [](uint64_t arg) -> uint64_t {                                                         \
    return std::get<0>(                                                                  \
        berberis::InterpretArm<ASM, "=r:r", "", std::tuple<uint64_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R_R_R_ARG(ASM)                                           \
  [](uint64_t arg1, uint64_t arg2, uint64_t arg3) -> uint64_t {                           \
    return std::get<0>(berberis::InterpretArm<ASM, "=r:r:r:r", "", std::tuple<uint64_t>>( \
        std::tuple{arg1, arg2, arg3}));                                                   \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_R0_ARG(ASM)                                                      \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t {                                                  \
    return std::get<0>(                                                                           \
        berberis::InterpretArm<ASM, "=r:r:0", "", std::tuple<uint64_t>>(std::tuple{arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RR_ARG(ASM)                                                      \
  [](uint64_t arg1, uint64_t arg2) -> uint64_t {                                                  \
    return std::get<0>(                                                                           \
        berberis::InterpretArm<ASM, "=r:r:r", "", std::tuple<uint64_t>>(std::tuple{arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_W_ARG(ASM)                                              \
  [](__uint128_t arg) -> uint64_t {                                                      \
    return std::get<0>(                                                                  \
        berberis::InterpretArm<ASM, "=r:w", "", std::tuple<uint64_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_W_ARG_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg) -> uint64_t {                                                            \
    return std::get<0>(                                                                        \
        berberis::InterpretArm<ASM, "=r:w", CLOBBERS, std::tuple<uint64_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_WW_ARG(ASM)                                                      \
  [](__uint128_t arg1, __uint128_t arg2) -> uint64_t {                                            \
    return std::get<0>(                                                                           \
        berberis::InterpretArm<ASM, "=r:w:w", "", std::tuple<uint64_t>>(std::tuple{arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)                                \
  [](__uint128_t arg1, __uint128_t arg2) -> uint64_t {                                        \
    return std::get<0>(berberis::InterpretArm<ASM, "=r:w:w", CLOBBERS, std::tuple<uint64_t>>( \
        std::tuple{arg1, arg2}));                                                             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_FWW_ARG(ASM)                                                     \
  [](uint64_t nzcv, __uint128_t arg1, __uint128_t arg2) -> __uint128_t {                          \
    return std::get<0>(                                                                           \
        berberis::InterpretArm<"msr nzcv, %x1\n\t" ASM,                                           \
                               "=w:+r:w:w",                                                       \
                               "cc",                                                              \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{nzcv, arg1, arg2})); \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_RF_RES_F_ARG(ASM)                                         \
  [](uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> {                              \
    return berberis::InterpretArm<"msr nzcv, %x1\n\t"                                \
                                  ASM "\n\t"                                         \
                                  "mrs %x1, nzcv\n\t",                               \
                                  "=r:+r",                                           \
                                  "cc",                                              \
                                  std::tuple<uint64_t, uint64_t>>(std::tuple{nzcv}); \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RF_ARG(ASM)                                              \
  [](uint64_t arg1, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> {                     \
    return berberis::InterpretArm<"msr nzcv, %x1\n\t"                                      \
                                  ASM "\n\t"                                               \
                                  "mrs %x1, nzcv\n\t",                                     \
                                  "=r:+r:r",                                               \
                                  "cc",                                                    \
                                  std::tuple<uint64_t, uint64_t>>(std::tuple{nzcv, arg1}); \
  }

#define ASM_INSN_WRAP_FUNC_RF_RES_RRF_ARG(ASM)                                                   \
  [](uint64_t arg1, uint64_t arg2, uint64_t nzcv) -> std::tuple<uint64_t, uint64_t> {            \
    return berberis::InterpretArm<"msr nzcv, %x1\n\t"                                            \
                                  ASM "\n\t"                                                     \
                                  "mrs %x1, nzcv\n\t",                                           \
                                  "=r:+r:r:r",                                                   \
                                  "cc",                                                          \
                                  std::tuple<uint64_t, uint64_t>>(std::tuple{nzcv, arg1, arg2}); \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_RR_RES_CLOBBER(ASM, CLOBBERS)                                      \
  []() -> std::tuple<uint64_t, uint64_t> {                                                    \
    return berberis::                                                                         \
        InterpretArm<ASM, "=r:=r", ASM_INSN_EXPAND CLOBBERS, std::tuple<uint64_t, uint64_t>>( \
            std::tuple<>{});                                                                  \
  }

#define ASM_INSN_WRAP_FUNC_RRR_RES_CLOBBER(ASM, CLOBBERS)                                    \
  []() -> std::tuple<uint64_t, uint64_t, uint64_t> {                                         \
    return berberis::InterpretArm<ASM,                                                       \
                                  "=r:=r:=r",                                                \
                                  ASM_INSN_EXPAND CLOBBERS,                                  \
                                  std::tuple<uint64_t, uint64_t, uint64_t>>(std::tuple<>{}); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_R_INOUT_WW_CLOBBER(ASM, CLOBBERS)                       \
  [](uint64_t addr_in, __uint128_t arg1, __uint128_t arg2) -> uint64_t {                \
    return std::get<0>(                                                                 \
        berberis::InterpretArm<ASM,                                                     \
                               "+r:w:w",                                                \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),   \
                               std::tuple<uint64_t>>(std::tuple{addr_in, arg1, arg2})); \
  }

#define ASM_INSN_WRAP_FUNC_VOID_RW_CLOBBER(ASM, CLOBBERS)                         \
  [](uint64_t arg1, __uint128_t arg2) {                                           \
    berberis::InterpretArm<ASM,                                                   \
                           "r:w",                                                 \
                           berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                           std::tuple<>>(std::tuple{arg1, arg2});                 \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WR_CLOBBER(ASM, CLOBBERS)                         \
  [](__uint128_t arg1, uint64_t arg2) {                                           \
    berberis::InterpretArm<ASM,                                                   \
                           "w:r",                                                 \
                           berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                           std::tuple<>>(std::tuple{arg1, arg2});                 \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWR_CLOBBER(ASM, CLOBBERS)                        \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t arg3) {                         \
    berberis::InterpretArm<ASM,                                                   \
                           "w:w:r",                                               \
                           berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                           std::tuple<>>(std::tuple{arg1, arg2, arg3});           \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWWR_CLOBBER(ASM, CLOBBERS)                       \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, uint64_t arg4) {       \
    berberis::InterpretArm<ASM,                                                   \
                           "w:w:w:r",                                             \
                           berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                           std::tuple<>>(std::tuple{arg1, arg2, arg3, arg4});     \
  }

#define ASM_INSN_WRAP_FUNC_VOID_WWWWR_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, uint64_t arg5) { \
    berberis::InterpretArm<ASM,                                                               \
                           "w:w:w:w:r",                                                       \
                           berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),             \
                           std::tuple<>>(std::tuple{arg1, arg2, arg3, arg4, arg5});           \
  }

#define ASM_INSN_WRAP_FUNC_W_RES(ASM)                                                    \
  []() -> __uint128_t {                                                                  \
    return std::get<0>(                                                                  \
        berberis::InterpretArm<ASM, "=w", "", std::tuple<__uint128_t>>(std::tuple<>{})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_CLOBBER(ASM, CLOBBERS)                               \
  []() -> __uint128_t {                                                               \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w",                                                  \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(std::tuple<>{}));             \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_0_ARG(ASM)                                                 \
  [](__uint128_t arg) -> __uint128_t {                                                      \
    return std::get<0>(                                                                     \
        berberis::InterpretArm<ASM, "=w:0", "", std::tuple<__uint128_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_ARG(ASM)                                                 \
  [](uint64_t arg) -> __uint128_t {                                                         \
    return std::get<0>(                                                                     \
        berberis::InterpretArm<ASM, "=w:r", "", std::tuple<__uint128_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                         \
  [](uint64_t arg) -> __uint128_t {                                                   \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w:r",                                                \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(std::tuple{arg}));            \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_INOUT_R_ARG_CLOBBER(ASM, CLOBBERS)                           \
  [](uint64_t addr_in, uint64_t arg) -> std::tuple<__uint128_t, uint64_t> {                     \
    return berberis::InterpretArm<ASM,                                                          \
                                  "=w:+r:r",                                                    \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),        \
                                  std::tuple<__uint128_t, uint64_t>>(std::tuple{addr_in, arg}); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG(ASM)                                             \
  [](uint64_t arg1, __uint128_t arg2) -> __uint128_t {                                     \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:r:0", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2}));                                                          \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_R_W0_ARG_CLOBBER(ASM, CLOBBERS)                      \
  [](uint64_t arg1, __uint128_t arg2) -> __uint128_t {                                \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w:r:0",                                              \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2}));     \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_RR_CLOBBER(ASM, CLOBBERS)                            \
  [](uint64_t arg1, uint64_t arg2) -> __uint128_t {                                   \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w:r:r",                                              \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2}));     \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_RR_WW_ARG(ASM)                                                \
  [](uint64_t arg1, uint64_t arg2, __uint128_t arg3, __uint128_t arg4) -> __uint128_t {        \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:r:r:w:w", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2, arg3, arg4}));                                                  \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_W_ARG(ASM)                                                 \
  [](__uint128_t arg) -> __uint128_t {                                                      \
    return std::get<0>(                                                                     \
        berberis::InterpretArm<ASM, "=w:w", "", std::tuple<__uint128_t>>(std::tuple{arg})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_W0_ARG(ASM)                                               \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:0", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2}));                                                          \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_W_RES_WC_ARG(ASM)                                                    \
  [](__uint128_t arg, uint32_t fpcr) -> __uint128_t {                                           \
    return std::get<0>(berberis::InterpretArm<"msr fpcr, %x2\n\t"                               \
                                              ASM "\n\t"                                        \
                                              "msr fpcr, xzr\n\t",                              \
                                              "=w:w:r",                                         \
                                              "",                                               \
                                              std::tuple<__uint128_t>>(std::tuple{arg, fpcr})); \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_W_RES_WW_ARG(ASM)                                               \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:w", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2}));                                                          \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)                        \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                             \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w:w:w",                                              \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2}));     \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WX_ARG(ASM)                                               \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:x", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2}));                                                          \
  }

#define ASM_INSN_WRAP_FUNC_EARLY_CLOBBER_W_RES_WX_ARG(ASM)                                  \
  [](__uint128_t arg1, __uint128_t arg2) -> __uint128_t {                                   \
    return std::get<0>(berberis::InterpretArm<ASM, "=&w:w:x", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2}));                                                           \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WW0_ARG(ASM)                                                \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t {                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:w:0", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2, arg3}));                                                      \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WX0_ARG(ASM)                                                \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t {                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:x:0", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2, arg3}));                                                      \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_W_RES_WWC_ARG(ASM)                                           \
  [](__uint128_t arg1, __uint128_t arg2, uint32_t fpcr) -> __uint128_t {                \
    return std::get<0>(                                                                 \
        berberis::InterpretArm<"msr fpcr, %x3\n\t"                                      \
                               ASM "\n\t"                                               \
                               "msr fpcr, xzr\n\t",                                     \
                               "=w:w:w:r",                                              \
                               "",                                                      \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2, fpcr})); \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_W_RES_WWW_ARG(ASM)                                                \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t {                  \
    return std::get<0>(berberis::InterpretArm<ASM, "=w:w:w:w", "", std::tuple<__uint128_t>>( \
        std::tuple{arg1, arg2, arg3}));                                                      \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWW_CLOBBER(ASM, CLOBBERS)                             \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> __uint128_t {             \
    return std::get<0>(                                                                 \
        berberis::InterpretArm<ASM,                                                     \
                               "=w:w:w:w",                                              \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),   \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2, arg3})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWW0_CLOBBER(ASM, CLOBBERS)                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t dst_in) -> __uint128_t { \
    return std::get<0>(                                                                         \
        berberis::InterpretArm<ASM,                                                             \
                               "=w:w:w:w:0",                                                    \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),           \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2, arg3, dst_in})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWW_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4) -> __uint128_t { \
    return std::get<0>(                                                                       \
        berberis::InterpretArm<ASM,                                                           \
                               "=w:w:w:w:w",                                                  \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),         \
                               std::tuple<__uint128_t>>(std::tuple{arg1, arg2, arg3, arg4})); \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWW0_CLOBBER(ASM, CLOBBERS)                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, __uint128_t dst_in) \
      -> __uint128_t {                                                                           \
    return std::get<0>(                                                                          \
        berberis::InterpretArm<ASM,                                                              \
                               "=w:w:w:w:w:0",                                                   \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),            \
                               std::tuple<__uint128_t>>(                                         \
            std::tuple{arg1, arg2, arg3, arg4, dst_in}));                                        \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWWW_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3, __uint128_t arg4, __uint128_t arg5) \
      -> __uint128_t {                                                                         \
    return std::get<0>(                                                                        \
        berberis::InterpretArm<ASM,                                                            \
                               "=w:w:w:w:w:w",                                                 \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),          \
                               std::tuple<__uint128_t>>(                                       \
            std::tuple{arg1, arg2, arg3, arg4, arg5}));                                        \
  }

#define ASM_INSN_WRAP_FUNC_W_RES_WWWWW0_CLOBBER(ASM, CLOBBERS)                        \
  [](__uint128_t arg1,                                                                \
     __uint128_t arg2,                                                                \
     __uint128_t arg3,                                                                \
     __uint128_t arg4,                                                                \
     __uint128_t arg5,                                                                \
     __uint128_t dst_in) -> __uint128_t {                                             \
    return std::get<0>(                                                               \
        berberis::InterpretArm<ASM,                                                   \
                               "=w:w:w:w:w:w:0",                                      \
                               berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                               std::tuple<__uint128_t>>(                              \
            std::tuple{arg1, arg2, arg3, arg4, arg5, dst_in}));                       \
  }

// clang-format off
#define ASM_INSN_WRAP_FUNC_WQ_RES_R_WW_ARG(ASM)                                                  \
  [](uint64_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> {   \
    auto [res, fpsr] =                                                                           \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                               \
                               ASM "\n\t"                                                        \
                               "mrs %x1, fpsr\n\t",                                              \
                               "=w:=r:r:w:w",                                                    \
                               "",                                                               \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2, arg3}); \
    return {res, static_cast<uint32_t>(fpsr)};                                                   \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_W_ARG(ASM)                                                       \
  [](__uint128_t arg) -> std::tuple<__uint128_t, uint32_t> {                                       \
    auto [res, fpsr] = berberis::InterpretArm<"msr fpsr, xzr\n\t"                                  \
                                              ASM "\n\t"                                           \
                                              "mrs %x1, fpsr\n\t",                                 \
                                              "=w:=r:w",                                           \
                                              "",                                                  \
                                              std::tuple<__uint128_t, uint64_t>>(std::tuple{arg}); \
    return {res, static_cast<uint32_t>(fpsr)};                                                     \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_W0_ARG(ASM)                                              \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> {            \
    auto [res, fpsr] =                                                                     \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                         \
                               ASM "\n\t"                                                  \
                               "mrs %x1, fpsr\n\t",                                        \
                               "=w:=r:w:0",                                                \
                               "",                                                         \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2}); \
    return {res, static_cast<uint32_t>(fpsr)};                                             \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WW_ARG(ASM)                                              \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> {            \
    auto [res, fpsr] =                                                                     \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                         \
                               ASM "\n\t"                                                  \
                               "mrs %x1, fpsr\n\t",                                        \
                               "=w:=r:w:w",                                                \
                               "",                                                         \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2}); \
    return {res, static_cast<uint32_t>(fpsr)};                                             \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WX_ARG(ASM)                                              \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, uint32_t> {            \
    auto [res, fpsr] =                                                                     \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                         \
                               ASM "\n\t"                                                  \
                               "mrs %x1, fpsr\n\t",                                        \
                               "=w:=r:w:x",                                                \
                               "",                                                         \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2}); \
    return {res, static_cast<uint32_t>(fpsr)};                                             \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WW0_ARG(ASM)                                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    auto [res, fpsr] =                                                                            \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                                \
                               ASM "\n\t"                                                         \
                               "mrs %x1, fpsr\n\t",                                               \
                               "=w:=r:w:w:0",                                                     \
                               "",                                                                \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2, arg3});  \
    return {res, static_cast<uint32_t>(fpsr)};                                                    \
  }

#define ASM_INSN_WRAP_FUNC_WQ_RES_WX0_ARG(ASM)                                                    \
  [](__uint128_t arg1, __uint128_t arg2, __uint128_t arg3) -> std::tuple<__uint128_t, uint32_t> { \
    auto [res, fpsr] =                                                                            \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                                                \
                               ASM "\n\t"                                                         \
                               "mrs %x1, fpsr\n\t",                                               \
                               "=w:=r:w:x:0",                                                     \
                               "",                                                                \
                               std::tuple<__uint128_t, uint64_t>>(std::tuple{arg1, arg2, arg3});  \
    return {res, static_cast<uint32_t>(fpsr)};                                                    \
  }

#define ASM_INSN_WRAP_FUNC_FCMP_WW_ARG(ASM)                                     \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<uint64_t, uint32_t> {    \
    auto [nzcv, fpsr] =                                                         \
        berberis::InterpretArm<"msr fpsr, xzr\n\t"                              \
                               ASM "\n\t"                                       \
                               "mrs %x0, nzcv\n\t"                              \
                               "mrs %x1, fpsr",                                 \
                               "=r:=r:w:w",                                     \
                               "cc",                                            \
                               std::tuple<uint64_t, uint64_t>>(std::tuple{arg1, arg2}); \
    return {nzcv, static_cast<uint32_t>(fpsr)};                                 \
  }

#define ASM_INSN_WRAP_FUNC_FCCMP_WWF_ARG(ASM)                                               \
  [](__uint128_t arg1, __uint128_t arg2, uint64_t nzcv_in) -> std::tuple<uint64_t, uint32_t> { \
    auto [nzcv_out, fpsr] =                                                                 \
        berberis::InterpretArm<"msr nzcv, %x2\n\t"                                          \
                               "msr fpsr, xzr\n\t"                                          \
                               ASM "\n\t"                                                   \
                               "mrs %x0, nzcv\n\t"                                          \
                               "mrs %x1, fpsr",                                             \
                               "=r:=r:r:w:w",                                               \
                               "cc",                                                        \
                               std::tuple<uint64_t, uint64_t>>(std::tuple{nzcv_in, arg1, arg2}); \
    return {nzcv_out, static_cast<uint32_t>(fpsr)};                                         \
  }
// clang-format on

#define ASM_INSN_WRAP_FUNC_WR_INOUT_CLOBBER(ASM, CLOBBERS)                                         \
  [](__uint128_t dst_in, uint64_t addr_in) -> std::tuple<__uint128_t, uint64_t> {                  \
    return berberis::InterpretArm<ASM,                                                             \
                                  "+w:+r",                                                         \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),           \
                                  std::tuple<__uint128_t, uint64_t>>(std::tuple{dst_in, addr_in}); \
  }

#define ASM_INSN_WRAP_FUNC_WR_INOUT_R_ARG_CLOBBER(ASM, CLOBBERS)                                \
  [](__uint128_t dst_in, uint64_t addr_in, uint64_t arg) -> std::tuple<__uint128_t, uint64_t> { \
    return berberis::InterpretArm<ASM,                                                          \
                                  "+w:+r:r",                                                    \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),        \
                                  std::tuple<__uint128_t, uint64_t>>(                           \
        std::tuple{dst_in, addr_in, arg});                                                      \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                            \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t> {                              \
    return berberis::InterpretArm<ASM,                                                    \
                                  "=w:=w:r",                                              \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),  \
                                  std::tuple<__uint128_t, __uint128_t>>(std::tuple{arg}); \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_R_INOUT_CLOBBER(ASM, CLOBBERS)                         \
  [](uint64_t addr_in) -> std::tuple<__uint128_t, __uint128_t, uint64_t> {               \
    return berberis::InterpretArm<ASM,                                                   \
                                  "=w:=w:+r",                                            \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                                  std::tuple<__uint128_t, __uint128_t, uint64_t>>(       \
        std::tuple{addr_in});                                                            \
  }

#define ASM_INSN_WRAP_FUNC_WW_RES_WW_ARG_CLOBBER(ASM, CLOBBERS)                                  \
  [](__uint128_t arg1, __uint128_t arg2) -> std::tuple<__uint128_t, __uint128_t> {               \
    return berberis::InterpretArm<ASM,                                                           \
                                  "=w:=w:w:w",                                                   \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),         \
                                  std::tuple<__uint128_t, __uint128_t>>(std::tuple{arg1, arg2}); \
  }

#define ASM_INSN_WRAP_FUNC_WWW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                          \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t, __uint128_t> {                \
    return berberis::InterpretArm<ASM,                                                   \
                                  "=w:=w:=w:r",                                          \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                                  std::tuple<__uint128_t, __uint128_t, __uint128_t>>(    \
        std::tuple{arg});                                                                \
  }

#define ASM_INSN_WRAP_FUNC_WWWW_RES_R_ARG_CLOBBER(ASM, CLOBBERS)                                   \
  [](uint64_t arg) -> std::tuple<__uint128_t, __uint128_t, __uint128_t, __uint128_t> {             \
    return berberis::InterpretArm<ASM,                                                             \
                                  "=w:=w:=w:=w:r",                                                 \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'),           \
                                  std::tuple<__uint128_t, __uint128_t, __uint128_t, __uint128_t>>( \
        std::tuple{arg});                                                                          \
  }

#define ASM_INSN_WRAP_VOID_RWW_ARG(ASM)                            \
  [](void* addr, __uint128_t val1, __uint128_t val2) {             \
    berberis::InterpretArm<ASM, "r:w:w", "memory", std::tuple<>>(  \
        std::tuple{reinterpret_cast<uint64_t>(addr), val1, val2}); \
  }

#define ASM_INSN_WRAP_VOID_R_INOUT_WW_ARG(ASM)                                               \
  [](auto*& ptr, __uint128_t val1, __uint128_t val2) {                                       \
    uint64_t addr = reinterpret_cast<uint64_t>(ptr);                                         \
    auto [res_addr] = berberis::InterpretArm<ASM, "+r:w:w", "memory", std::tuple<uint64_t>>( \
        std::tuple{addr, val1, val2});                                                       \
    ptr = reinterpret_cast<std::remove_reference_t<std::decay_t<decltype(ptr)>>>(res_addr);  \
  }

#define ASM_INSN_WRAP_FUNC_R_INOUT_RR_ARG_MEMORY(ASM)                                  \
  [](auto initial, auto arg, auto* ptr) {                                              \
    using T = std::decay_t<decltype(initial)>;                                         \
    return std::get<0>(berberis::InterpretArm<ASM, "+r:r:r", "memory", std::tuple<T>>( \
        std::tuple{initial, arg, reinterpret_cast<uint64_t>(ptr)}));                   \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RR_ARG_MEMORY(ASM)                                    \
  [](auto arg, auto* ptr) {                                                            \
    using T = std::remove_pointer_t<std::decay_t<decltype(ptr)>>;                      \
    return std::get<0>(berberis::InterpretArm<ASM, "=r:r:r", "memory", std::tuple<T>>( \
        std::tuple{arg, reinterpret_cast<uint64_t>(ptr)}));                            \
  }

#define ASM_INSN_WRAP_VOID_R_ARG(ASM)                         \
  [](auto arg) {                                              \
    berberis::InterpretArm<ASM, "r", "memory", std::tuple<>>( \
        std::tuple{static_cast<uint64_t>(arg)});              \
  }

#define ASM_INSN_WRAP_VOID_RR_ARG_MEMORY(ASM)                   \
  [](auto arg, auto* ptr) {                                     \
    berberis::InterpretArm<ASM, "r:r", "memory", std::tuple<>>( \
        std::tuple{arg, reinterpret_cast<uint64_t>(ptr)});      \
  }

#define ASM_INSN_WRAP_FUNC_RR_RES_R_ARG_MEMORY(ASM)                            \
  [](auto* ptr) {                                                              \
    using T = std::remove_pointer_t<std::decay_t<decltype(ptr)>>;              \
    return berberis::InterpretArm<ASM, "=r:=r:r", "memory", std::tuple<T, T>>( \
        std::tuple{reinterpret_cast<uint64_t>(ptr)});                          \
  }

#define ASM_INSN_WRAP_FUNC_RR_EARLYCLOBBER_RES_R_ARG_MEMORY(ASM)                 \
  [](auto* ptr) {                                                                \
    using T = std::remove_reference_t<decltype(*ptr)>;                           \
    return berberis::InterpretArm<ASM, "=&r:=&r:r", "memory", std::tuple<T, T>>( \
        std::tuple{reinterpret_cast<uint64_t>(ptr)});                            \
  }

#define ASM_INSN_WRAP_FUNC_XX_RES_R_ARG_MEMORY(ASM)                                          \
  [](auto* ptr) -> std::tuple<uint64_t, uint64_t> {                                          \
    return berberis::InterpretArm<ASM, "=r:=r:r", "memory", std::tuple<uint64_t, uint64_t>>( \
        std::tuple{reinterpret_cast<uint64_t>(ptr)});                                        \
  }

#define ASM_INSN_WRAP_VOID_RRR_ARG_MEMORY(ASM)                    \
  [](auto arg1, auto arg2, auto* ptr) {                           \
    berberis::InterpretArm<ASM, "r:r:r", "memory", std::tuple<>>( \
        std::tuple{arg1, arg2, reinterpret_cast<uint64_t>(ptr)}); \
  }

#define ASM_INSN_WRAP_FUNC_R_RES_RRR_ARG_MEMORY(ASM)                                            \
  [](auto arg1, auto arg2, auto* ptr) {                                                         \
    return std::get<0>(berberis::InterpretArm<ASM, "=r:r:r:r", "memory", std::tuple<uint32_t>>( \
        std::tuple{arg1, arg2, reinterpret_cast<uint64_t>(ptr)}));                              \
  }

#define ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RR_ARG_MEMORY(ASM)                               \
  [](auto arg, auto* ptr) -> uint64_t {                                                        \
    return std::get<0>(berberis::InterpretArm<ASM, "=&r:r:r", "memory", std::tuple<uint64_t>>( \
        std::tuple{arg, reinterpret_cast<uint64_t>(ptr)}));                                    \
  }

#define ASM_INSN_WRAP_FUNC_R_EARLYCLOBBER_RES_RRR_ARG_MEMORY(ASM)                                \
  [](auto arg1, auto arg2, auto* ptr) {                                                          \
    return std::get<0>(berberis::InterpretArm<ASM, "=&r:r:r:r", "memory", std::tuple<uint32_t>>( \
        std::tuple{arg1, arg2, reinterpret_cast<uint64_t>(ptr)}));                               \
  }

#define ASM_INSN_WRAP_FUNC_RR_RES_RRRRR_ARG_CLOBBER(ASM, CLOBBERS)                       \
  [](auto arg1, auto arg2, auto arg3, auto arg4, auto* ptr)                              \
      -> std::tuple<std::decay_t<decltype(arg1)>, std::decay_t<decltype(arg2)>> {        \
    using T1 = std::decay_t<decltype(arg1)>;                                             \
    using T2 = std::decay_t<decltype(arg2)>;                                             \
    return berberis::InterpretArm<ASM,                                                   \
                                  "=r:=r:r:r:r:r:r",                                     \
                                  berberis::JoinLiterals<ASM_INSN_EXPAND CLOBBERS>(':'), \
                                  std::tuple<T1, T2>>(                                   \
        std::tuple{arg1, arg2, arg3, arg4, reinterpret_cast<uint64_t>(ptr)});            \
  }

#endif  // BERBERIS_TESTS_INLINE_ASM_TESTS_UTILITY_AARCH64_H_
