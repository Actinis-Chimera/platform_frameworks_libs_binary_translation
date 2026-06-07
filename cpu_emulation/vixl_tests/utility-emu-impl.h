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

#ifndef BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_
#define BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_

#include <iostream>
#include <string_view>
#include <tuple>

#include "aarch64/decoder-aarch64.h"
#include "aarch64/macro-assembler-aarch64.h"
#include "aarch64/simulator-aarch64.h"

#include "code-generation-scopes-vixl.h"

#include "berberis/base/string_literal.h"

#include "string_literal_processing.h"

namespace berberis {

class Aarch64Assembler : public vixl::aarch64::MacroAssembler {
 public:
  void EnableAssembler() { SetAllowAssembler(true); }
};

template <StringLiteral kAsm,
          StringLiteral kOperands,
          StringLiteral kClobbers,
          typename ResTuple,
          typename ArgTuple>
ResTuple InterpretArm(ArgTuple args) {
  using namespace vixl::aarch64;

  constexpr std::string_view asm_str(kAsm);

  if constexpr (asm_str ==
                    "msr nzcv, %x1\n\t"
                    "adds %x0, %x2, %x3\n\t"
                    "mrs %x1, nzcv\n\t" ||
                asm_str ==
                    "msr nzcv, %x1\n\t"
                    "adds %w0, %w2, %w3\n\t"
                    "mrs %x1, nzcv\n\t") {
    uint64_t nzcv_in = std::get<0>(args);
    uint64_t arg1 = std::get<1>(args);
    uint64_t arg2 = std::get<2>(args);

    Aarch64Assembler as;
    as.EnableAssembler();
    Decoder decoder;
    Simulator simulator(&decoder);

    {
      vixl::EmissionCheckScope scope(
          &as, 3 * vixl::aarch64::kInstructionSize, vixl::CodeBufferCheckScope::kExactSize);
      as.Msr(NZCV, Register(1, 64));
      if (asm_str ==
          "msr nzcv, %x1\n\t"
          "adds %x0, %x2, %x3\n\t"
          "mrs %x1, nzcv\n\t") {
        as.Adds(Register(0, 64), Register(2, 64), Register(3, 64));
      } else {
        as.Adds(Register(0, 32), Register(2, 32), Register(3, 32));
      }
      as.Mrs(Register(1, 64), NZCV);
    }
    as.FinalizeCode();

    simulator.WriteXRegister(2, arg1);
    simulator.WriteXRegister(3, arg2);
    simulator.WriteXRegister(1, nzcv_in);

    simulator.WritePc(as.GetBuffer()->GetStartAddress<Instruction*>());

    // Execute 3 instructions: msr, adds, mrs
    simulator.ExecuteInstruction();
    simulator.ExecuteInstruction();
    simulator.ExecuteInstruction();

    uint64_t res = simulator.ReadXRegister(0);
    uint64_t nzcv_out = simulator.ReadXRegister(1);

    return {res, nzcv_out};
  }

  // Fallback / Unsupported
  std::cerr << "Unsupported instruction in VIXL emulator: " << asm_str << std::endl;
  return {};
}

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_
