/*
 * Copyright (C) 2025 The Android Open Source Project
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

#ifndef RISCV64_TO_X86_64_INTRINSICS_VERIFIER_ASSEMBLER_H_
#define RISCV64_TO_X86_64_INTRINSICS_VERIFIER_ASSEMBLER_H_

#include <stdio.h>

#include "berberis/intrinsics/all_to_x86_32_or_x86_64/verifier_assembler_x86_32_or_x86_64.h"

namespace berberis {

template <typename LoggerType = x86_32_or_x86_64::DefaultErrorLogger>
class VerifierAssembler
    : public x86_32_or_x86_64::VerifierAssembler<VerifierAssembler<LoggerType>, LoggerType> {
 public:
  using ErrorLogger = LoggerType;
  using BaseAssembler =
      x86_32_or_x86_64::VerifierAssembler<VerifierAssembler<LoggerType>, LoggerType>;
  using FinalAssembler = VerifierAssembler;

  using typename BaseAssembler::Condition;
  using typename BaseAssembler::Label;
  using typename BaseAssembler::Operand;
  using typename BaseAssembler::Register;
  using typename BaseAssembler::ScaleFactor;
  using typename BaseAssembler::XMMRegister;
  using typename BaseAssembler::YMMRegister;

  using BaseAssembler::EndInstruction;
  using BaseAssembler::HandleConditionalJump;
  using BaseAssembler::HandleDefOrDefEarlyClobberRegisterReset;
  using BaseAssembler::HandleUnconditionalJump;
  using BaseAssembler::HandleUnconditionalJumpRegister;
  using BaseAssembler::kAccumulatorRegister;
  using BaseAssembler::kBaseRegister;
  using BaseAssembler::kCounterRegister;
  using BaseAssembler::kDataRegister;
  using BaseAssembler::kRsp;
  using BaseAssembler::kStackPointerRegister;
  using BaseAssembler::PseudoXMMRegisterDef;
  using BaseAssembler::RegisterDef;
  using BaseAssembler::RegisterUse;
  using BaseAssembler::SetDefinesFLAGS;
  using BaseAssembler::SetRequiredFeatureAES;
  using BaseAssembler::SetRequiredFeatureAESAVX;
  using BaseAssembler::SetRequiredFeatureAVX;
  using BaseAssembler::SetRequiredFeatureAVX2;
  using BaseAssembler::SetRequiredFeatureBMI;
  using BaseAssembler::SetRequiredFeatureBMI2;
  using BaseAssembler::SetRequiredFeatureCLMUL;
  using BaseAssembler::SetRequiredFeatureCLMULAVX;
  using BaseAssembler::SetRequiredFeatureF16C;
  using BaseAssembler::SetRequiredFeatureFMA;
  using BaseAssembler::SetRequiredFeatureFMA4;
  using BaseAssembler::SetRequiredFeatureLZCNT;
  using BaseAssembler::SetRequiredFeaturePOPCNT;
  using BaseAssembler::SetRequiredFeatureSSE3;
  using BaseAssembler::SetRequiredFeatureSSE4_1;
  using BaseAssembler::SetRequiredFeatureSSE4_2;
  using BaseAssembler::SetRequiredFeatureSSEOrSSE2;
  using BaseAssembler::SetRequiredFeatureSSSE3;
  using BaseAssembler::SetRequiredFeatureVAES;
  using BaseAssembler::SetRequiredFeatureVPCLMULQD;

  constexpr VerifierAssembler([[maybe_unused]] int indent,
                              [[maybe_unused]] FILE* out,
                              ErrorLogger logger = ErrorLogger{})
      : BaseAssembler(logger) {}
  constexpr VerifierAssembler(ErrorLogger logger = ErrorLogger{}) : BaseAssembler(logger) {}

// Instructions.
#include "gen_verifier_assembler_x86_64-inl.h"  // NOLINT generated file

  // Unhide Movq(Mem, XMMReg) and Movq(XMMReg, Mem) hidden by Movq(Reg, Imm) and many others.
  using BaseAssembler::Movq;

 protected:
  using RegisterDefaultBit =
      typename BaseAssembler::template RegisterTemplate<BaseAssembler::kRsp, 'q'>;

 private:
  VerifierAssembler(const VerifierAssembler&) = delete;
  VerifierAssembler(VerifierAssembler&&) = delete;
  void operator=(const VerifierAssembler&) = delete;
  void operator=(VerifierAssembler&&) = delete;
  using DerivedAssemblerType = VerifierAssembler;

  friend BaseAssembler;
};

}  // namespace berberis

#endif  // RISCV64_TO_X86_64_INTRINSICS_VERIFIER_ASSEMBLER_H_
