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

#include <print>
#include <string_view>
#include <tuple>

#include "aarch64/decoder-aarch64.h"
#include "aarch64/macro-assembler-aarch64.h"
#include "aarch64/simulator-aarch64.h"

#include "code-generation-scopes-vixl.h"

#include "berberis/base/dependent_false.h"
#include "berberis/base/string_literal.h"
#include "berberis/base/tuple_processing.h"

#include "string_literal_processing.h"

namespace berberis {

// Base template for the VixlInstruction database. This database "forwards" from
// the instruction name in assembler (as a string literal) to the class member
// function in VIXL's MacroAssembler.
template <StringLiteral kInstructionName>
class VixlInstruction {
 public:
  static constexpr bool kSupported = false;
};

template <StringLiteral kInstructionName, typename = void>
constexpr bool kVixlInstructionSupported = true;

template <StringLiteral kInstructionName>
constexpr bool kVixlInstructionSupported<
    kInstructionName,
    std::enable_if_t<
        std::is_same_v<decltype(VixlInstruction<kInstructionName>::kSupported), const bool>>> =
    VixlInstruction<kInstructionName>::kSupported;

#define SUPPORT_INSTRUCTION(AsmName, VixlName)                                \
  template <>                                                                 \
  class VixlInstruction<#AsmName> {                                           \
   public:                                                                    \
    static decltype(auto) operator()(auto&& assembler, auto&&... arguments) { \
      return std::forward<decltype(assembler)>(assembler).VixlName(           \
          std::forward<decltype(arguments)>(arguments)...);                   \
    }                                                                         \
  }

SUPPORT_INSTRUCTION(mrs, Mrs);
SUPPORT_INSTRUCTION(msr, Msr);
SUPPORT_INSTRUCTION(nop, Nop);
SUPPORT_INSTRUCTION(ret, Ret);

#define SUPPORT_ARITH_INSTRUCTION(AsmName, VixlName)                                \
  template <>                                                                       \
  class VixlInstruction<#AsmName> {                                                 \
   public:                                                                          \
    static decltype(auto) operator()(auto&& assembler,                              \
                                     const auto& rd,                                \
                                     const auto& rn,                                \
                                     const auto& rm) {                              \
      return assembler.VixlName(rd, rn, rm);                                        \
    }                                                                               \
    static decltype(auto) operator()(auto&& assembler,                              \
                                     const auto& rd,                                \
                                     const auto& rn,                                \
                                     const auto& rm,                                \
                                     vixl::aarch64::Shift shift,                    \
                                     unsigned amount) {                             \
      return assembler.VixlName(rd, rn, vixl::aarch64::Operand(rm, shift, amount)); \
    }                                                                               \
  }

SUPPORT_ARITH_INSTRUCTION(adc, Adc);
SUPPORT_ARITH_INSTRUCTION(adcs, Adcs);
SUPPORT_ARITH_INSTRUCTION(add, Add);
SUPPORT_ARITH_INSTRUCTION(adds, Adds);
SUPPORT_ARITH_INSTRUCTION(and, And);
SUPPORT_ARITH_INSTRUCTION(ands, Ands);
SUPPORT_ARITH_INSTRUCTION(bics, Bics);
SUPPORT_ARITH_INSTRUCTION(sbc, Sbc);
SUPPORT_ARITH_INSTRUCTION(sbcs, Sbcs);
SUPPORT_ARITH_INSTRUCTION(sub, Sub);
SUPPORT_ARITH_INSTRUCTION(subs, Subs);

class Aarch64Assembler : public vixl::aarch64::MacroAssembler {
 public:
  void EnableAssembler() { SetAllowAssembler(true); }
};

template <StringLiteral kAsm, StringLiteral kOperands, StringLiteral kClobbers>
class InterpretArmGenCode {
 public:
  InterpretArmGenCode(Aarch64Assembler& as) : as_(as), supported_(Generate()) {}
  InterpretArmGenCode(InterpretArmGenCode&&) = delete;
  operator bool() { return std::move(supported_); }

 private:
  static constexpr auto IsColon = [](char ch) { return ch == ':'; };
  static constexpr auto IsComma = [](char ch) { return ch == ','; };
  static constexpr auto IsEndOfLine = [](char ch) { return ch == '\n'; };
  static constexpr auto IsWhiteSpace = [](char ch) { return ch == ' ' || ch == '\t'; };

  static constexpr auto kSplitOperands = SplitLiteral<kOperands>(IsColon);
  static constexpr size_t kNumOperands = std::tuple_size_v<decltype(kSplitOperands)>;

  static constexpr auto kAssemblerInstructionLines = SplitLiteral<kAsm>(IsEndOfLine);
  static constexpr auto kInstructionsSplitInfo =
      TypesToValues::FlatMap<ValuesToTypes::MetaValues<&kAssemblerInstructionLines>>(
          []<typename AssemblerInstructionLine>() {
            constexpr auto kNameAndArguments =
                SplitLiteral<AssemblerInstructionLine::kValue, 2>(IsWhiteSpace);
            if constexpr (std::tuple_size_v<decltype(kNameAndArguments)> == 0) {
              return std::tuple{};
            } else {
              constexpr StringLiteral kInstructionName = std::get<0>(kNameAndArguments);
              if constexpr (std::tuple_size_v<decltype(kNameAndArguments)> > 1) {
                constexpr StringLiteral kCleanedArgumentsLine = ValuesToValues::ToArray<char>(
                    TypesToValues::FlatMap<
                        ValuesToTypes::MetaValues<std::get<1>(kNameAndArguments).value>>(
                        []<typename MetaCh>() {
                          if constexpr (MetaCh{} == '\0' || IsWhiteSpace(MetaCh{})) {
                            return std::tuple{};
                          } else {
                            return std::tuple<char>{MetaCh{}};
                          }
                        }));
                constexpr auto KArguments = SplitLiteral<kCleanedArgumentsLine>(IsComma);
                return std::array{std::tuple{kInstructionName, KArguments}};
              } else {
                return std::array{std::tuple{kInstructionName, std::tuple{}}};
              }
            }
          });

  static constexpr auto IsValidInstruction = []<typename MetaIndex>(bool print_error_message =
                                                                        false) {
    constexpr StringLiteral kInstructionName =
        std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
    if (!kVixlInstructionSupported<kInstructionName> && print_error_message) {
      std::println(stderr,
                   "Unsupported instruction in VIXL emulation layer: {}",
                   static_cast<const char*>(kInstructionName));
    }
    return !kVixlInstructionSupported<kInstructionName>;
  };

  Aarch64Assembler& as_;
  bool supported_;

  bool Generate() {
    if constexpr (TypesToValues::Any<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
                      IsValidInstruction)) {
      TypesToValues::ForEach<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
          IsValidInstruction, true);
      return false;
    } else {
      // Generate the AArch64 machine instructions into the MacroAssembler buffer.
      as_.EnableAssembler();
      {
        vixl::EmissionCheckScope scope(
            &as_,
            std::tuple_size_v<decltype(kInstructionsSplitInfo)> * vixl::aarch64::kInstructionSize,
            vixl::CodeBufferCheckScope::kExactSize);
        TypesToValues::ForEach<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
            [this]<typename MetaIndex>() {
              static constexpr StringLiteral kInstructionName =
                  std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
              static constexpr auto KArguments =
                  std::get<1>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
              std::apply(
                  VixlInstruction<kInstructionName>{},
                  std::tuple_cat(
                      std::tuple<Aarch64Assembler&>{as_},
                      TypesToValues::FlatMap<ValuesToTypes::MetaValues<&KArguments>>(
                          [this]<typename Operand>() {
                            (void)this;
                            constexpr StringLiteral kOperand = Operand::kValue;
                            if constexpr (auto result = TryGetFixedArgument<kOperand>();
                                          !std::is_same_v<std::monostate, decltype(result)>) {
                              return result;
                            } else if constexpr (auto result = TryGetRegister<kOperand>();
                                                 !std::is_same_v<std::monostate,
                                                                 decltype(result)>) {
                              return result;
                            } else {
                              static_assert(kDependentValueFalse<kOperand>);
                            }
                          })));
            });
      }
      as_.FinalizeCode();
      return true;
    }
  }

  template <StringLiteral kOperand>
  static constexpr auto TryGetFixedArgument() {
    if constexpr (std::string_view(kOperand) == "nzcv") {
      return std::tuple{vixl::aarch64::NZCV};
    } else if constexpr (std::string_view(kOperand) == ".") {  // 0 immediate - used to signify PC
      return std::tuple{0};
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  auto TryGetRegister() {
    if constexpr (constexpr auto kRegIdx = NumberAfterPrefix<kOperand, unsigned, "%w", "%x">();
                  kRegIdx.has_value()) {
      static_assert(kRegIdx->value < std::tuple_size_v<decltype(kSplitOperands)>);
      static_assert(std::string_view(kRegIdx->suffix) == "");
      return std::tuple{vixl::aarch64::Register(kRegIdx->value, 32 << kRegIdx->prefix_counter)};
    } else if constexpr (constexpr auto kRegIdx = NumberAfterPrefix<kOperand, unsigned, "w", "x">();
                         kRegIdx.has_value()) {
      static_assert(kRegIdx->value <= 30);
      static_assert(std::string_view{kRegIdx->suffix} == "");
      return std::tuple{vixl::aarch64::Register(kRegIdx->value, 32 << kRegIdx->prefix_counter)};
    } else {
      return std::monostate{};
    }
  }
};

template <StringLiteral kOperands, typename ResTuple, typename ArgTuple>
class InterpretArmExecute {
 public:
  InterpretArmExecute(Aarch64Assembler& as, vixl::aarch64::Simulator& simulator, ArgTuple&& args)
      : as_(as), simulator_(simulator), result_(Execute(std::move(args))) {}
  InterpretArmExecute(InterpretArmExecute&&) = delete;
  operator ResTuple() { return std::move(result_); }

 private:
  static constexpr auto IsColon = [](char ch) { return ch == ':'; };

  static constexpr auto kSplitOperands = SplitLiteral<kOperands>(IsColon);
  static constexpr size_t kNumOperands = std::tuple_size_v<decltype(kSplitOperands)>;

  Aarch64Assembler& as_;
  vixl::aarch64::Simulator& simulator_;

  ResTuple result_;

  ResTuple Execute(ArgTuple&& args) {
    PrepareInputRegisters(std::move(args));
    RunSimulation();
    return RetrieveResults();
  }

  void PrepareInputRegisters(ArgTuple&& args) {
    // Identify indices in the input `ArgTuple` for operands that are inputs (start with '+' or
    // neither '=' nor '+').
    auto kArgRegisterInfo = ValuesToValues::ToArray<size_t>(
        TypesToValues::FlatMapWithTemporary<ValuesToTypes::MetaValues<&kSplitOperands>,
                                            size_t /* arg_counter = 0 */>(
            []<typename Operand>(size_t& counter) {
              constexpr StringLiteral kOperand = Operand::kValue;
              if constexpr (kOperand.value[0] != '=') {
                return std::tuple{counter++};
              } else {
                counter++;
                return std::tuple{};
              }
            }));

    // Read input data from the `args` tuple and store it into the corresponding VIXL registers.
    ValuesToValues::ForEach(ValuesToValues::Zip(kArgRegisterInfo, args),
                            [this](auto&& argument_info) {
                              auto& [index, arg] = argument_info;
                              simulator_.WriteXRegister(index, arg);
                            });
  }

  void RunSimulation() {
    // Execute the generated instructions using the VIXL simulator.
    simulator_.WritePc(as_.GetBuffer()->GetStartAddress<vixl::aarch64::Instruction*>());

    while (simulator_.ReadPc() != as_.GetBuffer()->GetEndAddress<vixl::aarch64::Instruction*>()) {
      simulator_.ExecuteInstruction();
    }
  }

  ResTuple RetrieveResults() {
    // Read result data back from the VIXL emulated registers into the `ResTuple`.
    return TypesToValues::Map<TypesToTypes::Enumerate<ResTuple>>([this]<typename ResInfo>() {
      constexpr size_t kRegIdx = std::tuple_element_t<0, ResInfo>{};
      using ResType = std::tuple_element_t<1, ResInfo>;
      return static_cast<ResType>(simulator_.ReadXRegister(kRegIdx));
    });
  }
};

// IterpretArm is a pure replacement for `asm`. It does NOT include clever logic.
// It parses the `kAsm` string at compile time, matching instruction names against
// the `VixlInstruction` database. It uses `kInputs` and `kOutputs` to determine
// the register mapping order, maintaining the same order as the original `asm` call:
// first in-out arguments, then input arguments.
template <StringLiteral kAsm,
          StringLiteral kOperands,
          StringLiteral kClobbers,
          typename ResTuple,
          typename ArgTuple>
ResTuple InterpretArm(ArgTuple&& args) {
  Aarch64Assembler as;
  vixl::aarch64::Decoder decoder;
  vixl::aarch64::Simulator simulator(&decoder);

  if (InterpretArmGenCode<kAsm, kOperands, kClobbers>(as)) {
    return InterpretArmExecute<kOperands, ResTuple, ArgTuple>(as, simulator, std::move(args));
  } else {
    return {};
  }
}

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_
