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

SUPPORT_INSTRUCTION(asr, Asr);
SUPPORT_INSTRUCTION(asrs, Asr);
SUPPORT_INSTRUCTION(asrv, Asr);
SUPPORT_INSTRUCTION(b, B);
SUPPORT_INSTRUCTION(bl, Bl);
SUPPORT_INSTRUCTION(blr, Blr);
SUPPORT_INSTRUCTION(br, Br);
SUPPORT_INSTRUCTION(cbnz, Cbnz);
SUPPORT_INSTRUCTION(cbz, Cbz);
SUPPORT_INSTRUCTION(cneg, Cneg);
SUPPORT_INSTRUCTION(csel, Csel);
SUPPORT_INSTRUCTION(cset, Cset);
SUPPORT_INSTRUCTION(csetm, Csetm);
SUPPORT_INSTRUCTION(csinc, Csinc);
SUPPORT_INSTRUCTION(csinv, Csinv);
SUPPORT_INSTRUCTION(csneg, Csneg);
SUPPORT_INSTRUCTION(mov, Mov);
SUPPORT_INSTRUCTION(mrs, Mrs);
SUPPORT_INSTRUCTION(msr, Msr);
SUPPORT_INSTRUCTION(mvn, Mvn);
SUPPORT_INSTRUCTION(nop, Nop);
SUPPORT_INSTRUCTION(ret, Ret);
SUPPORT_INSTRUCTION(tbnz, Tbnz);
SUPPORT_INSTRUCTION(tbz, Tbz);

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

#define SUPPORT_COMPAR_INSTRUCTION(AsmName, VixlName)                                    \
  template <>                                                                            \
  class VixlInstruction<#AsmName> {                                                      \
   public:                                                                               \
    static decltype(auto) operator()(auto&& assembler, const auto& rd, const auto& rn) { \
      return assembler.VixlName(rd, rn);                                                 \
    }                                                                                    \
    static decltype(auto) operator()(auto&& assembler,                                   \
                                     const auto& rd,                                     \
                                     const auto& rn,                                     \
                                     vixl::aarch64::Shift shift,                         \
                                     unsigned amount) {                                  \
      return assembler.VixlName(rd, vixl::aarch64::Operand(rn, shift, amount));          \
    }                                                                                    \
  }

SUPPORT_COMPAR_INSTRUCTION(cmn, Cmn);
SUPPORT_COMPAR_INSTRUCTION(cmp, Cmp);
SUPPORT_COMPAR_INSTRUCTION(neg, Neg);
SUPPORT_COMPAR_INSTRUCTION(negs, Negs);
SUPPORT_COMPAR_INSTRUCTION(ngc, Ngc);
SUPPORT_COMPAR_INSTRUCTION(ngcs, Ngcs);

#define SUPPORT_COND_BRANCH(CondName, VixlCond)                                       \
  template <>                                                                         \
  class VixlInstruction<"b." #CondName> {                                             \
   public:                                                                            \
    static decltype(auto) operator()(auto&& assembler, vixl::aarch64::Label* label) { \
      return assembler.B(label, vixl::aarch64::VixlCond);                             \
    }                                                                                 \
  }

SUPPORT_COND_BRANCH(eq, eq);
SUPPORT_COND_BRANCH(ge, ge);
SUPPORT_COND_BRANCH(gt, gt);
SUPPORT_COND_BRANCH(hi, hi);
SUPPORT_COND_BRANCH(hs, hs);
SUPPORT_COND_BRANCH(le, le);
SUPPORT_COND_BRANCH(lo, lo);
SUPPORT_COND_BRANCH(ls, ls);
SUPPORT_COND_BRANCH(lt, lt);
SUPPORT_COND_BRANCH(mi, mi);
SUPPORT_COND_BRANCH(ne, ne);
SUPPORT_COND_BRANCH(pl, pl);
SUPPORT_COND_BRANCH(vc, vc);
SUPPORT_COND_BRANCH(vs, vs);

template <>
class VixlInstruction<"adr"> {
 public:
  static decltype(auto) operator()(auto&& assembler, const auto& rd, vixl::aarch64::Label* label) {
    return assembler.Adr(rd, label);
  }
  static decltype(auto) operator()(auto&& assembler, const auto& rd, int64_t imm21) {
    vixl::aarch64::SingleEmissionCheckScope guard(&assembler);
    assembler.adr(rd, imm21);
  }
};

template <>
class VixlInstruction<"adrp"> {
 public:
  static decltype(auto) operator()(auto&& assembler, const auto& rd, vixl::aarch64::Label* label) {
    return assembler.Adrp(rd, label);
  }
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   vixl::aarch64::Label* label,
                                   int64_t offset) {
    if (offset == 0) {
      return assembler.Adrp(rd, label);
    }
    VIXL_ASSERT(label->IsBound());
    uintptr_t label_addr = assembler.template GetLabelAddress<uintptr_t>(label);
    uintptr_t pc_addr = assembler.template GetCursorAddress<uintptr_t>();
    uintptr_t target_addr = label_addr + offset;
    int64_t imm21 = (static_cast<int64_t>(target_addr & ~0xfffULL) -
                     static_cast<int64_t>(pc_addr & ~0xfffULL)) >>
                    12;

    vixl::aarch64::SingleEmissionCheckScope guard(&assembler);
    assembler.adrp(rd, imm21);
  }
};

template <>
class VixlInstruction<"ccmn"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rn,
                                   const auto& operand,
                                   unsigned nzcv,
                                   vixl::aarch64::Condition cond) {
    return assembler.Ccmn(rn, operand, static_cast<vixl::aarch64::StatusFlags>(nzcv << 28), cond);
  }
};

template <>
class VixlInstruction<"ccmp"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rn,
                                   const auto& operand,
                                   unsigned nzcv,
                                   vixl::aarch64::Condition cond) {
    return assembler.Ccmp(rn, operand, static_cast<vixl::aarch64::StatusFlags>(nzcv << 28), cond);
  }
};

template <>
class VixlInstruction<"cinc"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   const auto& rn,
                                   vixl::aarch64::Condition cond) {
    return assembler.Csinc(rd, rn, rn, vixl::aarch64::InvertCondition(cond));
  }
};

template <>
class VixlInstruction<"cinv"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   const auto& rn,
                                   vixl::aarch64::Condition cond) {
    return assembler.Csinv(rd, rn, rn, vixl::aarch64::InvertCondition(cond));
  }
};

class Aarch64Assembler : public vixl::aarch64::MacroAssembler {
 public:
  Aarch64Assembler() : MacroAssembler(vixl::aarch64::PositionDependentCode) {}
  void EnableAssembler() { SetAllowAssembler(true); }
};

template <StringLiteral kAsm, StringLiteral kOperands, StringLiteral kClobbers>
class InterpretArmGenCode {
 public:
  InterpretArmGenCode(Aarch64Assembler& as, std::array<vixl::aarch64::Label, 10>& labels)
      : as_(as), labels_(labels), supported_(Generate()) {}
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
    if constexpr (constexpr auto kLabel = NumberAfterPrefix<kInstructionName, unsigned>();
                  kLabel.has_value()) {
      // Label recognized as number and colon after said number. Only 10 labels are supported.
      static_assert(kLabel->value < 10U);
      static_assert(std::string_view{kLabel->suffix} == ":");
      return false;
    }
    if (!kVixlInstructionSupported<kInstructionName> && print_error_message) {
      std::println(stderr,
                   "Unsupported instruction in VIXL emulation layer: {}",
                   static_cast<const char*>(kInstructionName));
    }
    return !kVixlInstructionSupported<kInstructionName>;
  };

  Aarch64Assembler& as_;
  std::array<vixl::aarch64::Label, 10>& labels_;
  bool supported_;

  bool Generate() {
    if constexpr (TypesToValues::Any<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
                      IsValidInstruction)) {
      TypesToValues::ForEach<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
          IsValidInstruction, true);
      return false;
    } else {
      constexpr size_t kMachineInstructionCount =
          TypesToValues::Produce<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
              size_t{0}, []<typename MetaIndex>(size_t& counter) {
                constexpr StringLiteral kInstructionName =
                    std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
                if constexpr (constexpr auto kLabel =
                                  NumberAfterPrefix<kInstructionName, unsigned>();
                              kLabel.has_value()) {
                  // Label recognized as number and colon after said number. Only 10 labels
                  // supported.
                  static_assert(kLabel->value < 10U);
                  static_assert(std::string_view{kLabel->suffix} == ":");
                  return;
                }
                counter++;
              });

      // Generate the AArch64 machine instructions into the MacroAssembler buffer.
      as_.EnableAssembler();
      {
        vixl::EmissionCheckScope scope(&as_,
                                       kMachineInstructionCount * vixl::aarch64::kInstructionSize,
                                       vixl::CodeBufferCheckScope::kExactSize);
        TypesToValues::ForEach<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
            [this]<typename MetaIndex>() {
              static constexpr StringLiteral kInstructionName =
                  std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
              if constexpr (constexpr auto kLabel = NumberAfterPrefix<kInstructionName, unsigned>();
                            kLabel.has_value()) {
                // Label recognized as number and colon after said number. Only 10 labels supported.
                static_assert(kLabel->value < 10U);
                static_assert(std::string_view{kLabel->suffix} == ":");
                as_.Bind(&labels_[kLabel->value]);
              } else {
                static constexpr auto KArguments =
                    std::get<1>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
                std::apply(
                    VixlInstruction<kInstructionName>{},
                    std::tuple_cat(
                        std::tuple<Aarch64Assembler&>{as_},
                        TypesToValues::FlatMap<
                            ValuesToTypes::MetaValues<&KArguments>>([this]<typename Operand>() {
                          (void)this;
                          constexpr StringLiteral kOperand = Operand::kValue;
                          if constexpr (auto result = TryGetFixedArgument<kOperand>();
                                        !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetRegister<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetImmediate<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetShift<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetLabel<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else {
                            static_assert(kDependentValueFalse<kOperand>);
                          }
                        })));
              }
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
    } else if constexpr (std::string_view(kOperand) == "al") {
      return std::tuple{vixl::aarch64::al};
    } else if constexpr (std::string_view(kOperand) == "eq") {
      return std::tuple{vixl::aarch64::eq};
    } else if constexpr (std::string_view(kOperand) == "ge") {
      return std::tuple{vixl::aarch64::ge};
    } else if constexpr (std::string_view(kOperand) == "gt") {
      return std::tuple{vixl::aarch64::gt};
    } else if constexpr (std::string_view(kOperand) == "hi") {
      return std::tuple{vixl::aarch64::hi};
    } else if constexpr (std::string_view(kOperand) == "hs") {
      return std::tuple{vixl::aarch64::hs};
    } else if constexpr (std::string_view(kOperand) == "le") {
      return std::tuple{vixl::aarch64::le};
    } else if constexpr (std::string_view(kOperand) == "lo") {
      return std::tuple{vixl::aarch64::lo};
    } else if constexpr (std::string_view(kOperand) == "ls") {
      return std::tuple{vixl::aarch64::ls};
    } else if constexpr (std::string_view(kOperand) == "lt") {
      return std::tuple{vixl::aarch64::lt};
    } else if constexpr (std::string_view(kOperand) == "mi") {
      return std::tuple{vixl::aarch64::mi};
    } else if constexpr (std::string_view(kOperand) == "ne") {
      return std::tuple{vixl::aarch64::ne};
    } else if constexpr (std::string_view(kOperand) == "nv") {
      return std::tuple{vixl::aarch64::nv};
    } else if constexpr (std::string_view(kOperand) == "pl") {
      return std::tuple{vixl::aarch64::pl};
    } else if constexpr (std::string_view(kOperand) == "vc") {
      return std::tuple{vixl::aarch64::vc};
    } else if constexpr (std::string_view(kOperand) == "vs") {
      return std::tuple{vixl::aarch64::vs};
    } else if constexpr (std::string_view(kOperand) == ".") {  // 0 immediate - used to signify PC
      return std::tuple{0};
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  static auto TryGetRegister() {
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

  template <StringLiteral kOperand>
  static constexpr auto TryGetImmediate() {
    if constexpr (constexpr auto kValue = NumberAfterPrefix<kOperand, uint64_t, "#">();
                  kValue.has_value()) {
      static_assert(std::string_view{kValue->suffix} == "");
      return std::tuple{kValue->value};
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  static constexpr auto TryGetShift() {
    if constexpr (constexpr auto kShiftAmount = NumberAfterPrefix<kOperand,
                                                                  unsigned,
                                                                  "ASR#",
                                                                  "LSL#",
                                                                  "LSR#",
                                                                  "ROR#",
                                                                  "MSL#",
                                                                  "asr#",
                                                                  "lsl#",
                                                                  "lsr#",
                                                                  "ror#",
                                                                  "msl#">();
                  kShiftAmount.has_value()) {
      static_assert(std::string_view{kShiftAmount->suffix} == "");
      static constexpr std::array<vixl::aarch64::Shift, 5> kShifts = {vixl::aarch64::ASR,
                                                                      vixl::aarch64::LSL,
                                                                      vixl::aarch64::LSR,
                                                                      vixl::aarch64::ROR,
                                                                      vixl::aarch64::MSL};
      return std::tuple{kShifts[kShiftAmount->prefix_counter % 5], kShiftAmount->value};
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  auto TryGetLabel() {
    if constexpr (constexpr auto kLabel = NumberAfterPrefix<kOperand, unsigned>();
                  kLabel.has_value()) {
      static_assert(kLabel->value < 10U);
      constexpr int64_t offset = ParseLabelSuffix<kLabel->suffix>();
      if constexpr (offset == 0) {
        return std::tuple{&labels_[kLabel->value]};
      } else {
        return std::tuple{&labels_[kLabel->value], offset};
      }
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kSuffix>
  static constexpr int64_t ParseLabelSuffix() {
    static_assert(kSuffix.value[0] == 'b' || kSuffix.value[0] == 'f',
                  "Label direction must be 'b' or 'f'");
    constexpr char direction = kSuffix.value[0];
    if constexpr (std::size(kSuffix.value) <= 2) {  // just "b" or "f" (length 2 including '\0')
      return 0;
    } else if constexpr (constexpr auto kOffset =
                             NumberAfterPrefix<kSuffix, uint64_t, "b+", "b-", "f+", "f-">();
                         kOffset.has_value()) {
      CHECK(kOffset->value <= 0x1'0000'0000);
      if (kOffset->prefix_counter & 1) {
        return -kOffset->value;
      } else {
        return kOffset->value;
      }
    } else {
      static_assert(kDependentValueFalse<kSuffix>);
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

// InterpretArm is a pure replacement for `asm`. It does NOT include clever logic.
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
  std::array<vixl::aarch64::Label, 10> labels;
  vixl::aarch64::Decoder decoder;
  vixl::aarch64::Simulator simulator(&decoder);

  if (InterpretArmGenCode<kAsm, kOperands, kClobbers>(as, labels)) {
    return InterpretArmExecute<kOperands, ResTuple, ArgTuple>(as, simulator, std::move(args));
  } else {
    return {};
  }
}

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_
