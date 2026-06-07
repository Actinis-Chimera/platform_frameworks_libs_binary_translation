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

#include "berberis/base/checks.h"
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

SUPPORT_INSTRUCTION(addp, Addp);
SUPPORT_INSTRUCTION(aese, Aese);
SUPPORT_INSTRUCTION(asr, Asr);
SUPPORT_INSTRUCTION(asrs, Asr);
SUPPORT_INSTRUCTION(asrv, Asr);
SUPPORT_INSTRUCTION(b, B);
SUPPORT_INSTRUCTION(bfc, Bfc);
SUPPORT_INSTRUCTION(bfi, Bfi);
SUPPORT_INSTRUCTION(bfxil, Bfxil);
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
SUPPORT_INSTRUCTION(dup, Dup);
SUPPORT_INSTRUCTION(ext, Ext);
SUPPORT_INSTRUCTION(fabd, Fabd);
SUPPORT_INSTRUCTION(fadd, Fadd);
SUPPORT_INSTRUCTION(fcmp, Fcmp);
SUPPORT_INSTRUCTION(fcsel, Fcsel);
SUPPORT_INSTRUCTION(fcvtns, Fcvtns);
SUPPORT_INSTRUCTION(fdiv, Fdiv);
SUPPORT_INSTRUCTION(fmadd, Fmadd);
SUPPORT_INSTRUCTION(fmax, Fmax);
SUPPORT_INSTRUCTION(fmaxnm, Fmaxnm);
SUPPORT_INSTRUCTION(fmaxnmp, Fmaxnmp);
SUPPORT_INSTRUCTION(fmaxnmv, Fmaxnmv);
SUPPORT_INSTRUCTION(fmin, Fmin);
SUPPORT_INSTRUCTION(fminnm, Fminnm);
SUPPORT_INSTRUCTION(fminnmp, Fminnmp);
SUPPORT_INSTRUCTION(fminnmv, Fminnmv);
SUPPORT_INSTRUCTION(fmov, Fmov);
SUPPORT_INSTRUCTION(fmul, Fmul);
SUPPORT_INSTRUCTION(frintn, Frintn);
SUPPORT_INSTRUCTION(fsub, Fsub);
SUPPORT_INSTRUCTION(ins, Mov);
SUPPORT_INSTRUCTION(ldp, Ldp);
SUPPORT_INSTRUCTION(ldur, ldur);
SUPPORT_INSTRUCTION(mov, Mov);
SUPPORT_INSTRUCTION(mvn, Mvn);
SUPPORT_INSTRUCTION(nop, Nop);
SUPPORT_INSTRUCTION(raddhn2, Raddhn2);
SUPPORT_INSTRUCTION(ret, Ret);
SUPPORT_INSTRUCTION(rev64, Rev64);
SUPPORT_INSTRUCTION(rsubhn2, Rsubhn2);
SUPPORT_INSTRUCTION(saddl, Saddl);
SUPPORT_INSTRUCTION(saddl2, Saddl2);
SUPPORT_INSTRUCTION(saddlv, Saddlv);
SUPPORT_INSTRUCTION(scvtf, Scvtf);
SUPPORT_INSTRUCTION(shadd, Shadd);
SUPPORT_INSTRUCTION(smlal, Smlal);
SUPPORT_INSTRUCTION(smlal2, Smlal2);
SUPPORT_INSTRUCTION(smov, Smov);
SUPPORT_INSTRUCTION(sqadd, Sqadd);
SUPPORT_INSTRUCTION(sqdmlal, Sqdmlal);
SUPPORT_INSTRUCTION(sqdmlal2, Sqdmlal2);
SUPPORT_INSTRUCTION(sshr, Sshr);
SUPPORT_INSTRUCTION(ssra, Ssra);
SUPPORT_INSTRUCTION(st2, St2);
SUPPORT_INSTRUCTION(stnp, Stnp);
SUPPORT_INSTRUCTION(stp, Stp);
SUPPORT_INSTRUCTION(stur, stur);
SUPPORT_INSTRUCTION(suqadd, Suqadd);
SUPPORT_INSTRUCTION(sxtl2, Sxtl2);
SUPPORT_INSTRUCTION(tbl, Tbl);
SUPPORT_INSTRUCTION(tbnz, Tbnz);
SUPPORT_INSTRUCTION(tbz, Tbz);
SUPPORT_INSTRUCTION(uxtl2, Uxtl2);
SUPPORT_INSTRUCTION(uzp1, Uzp1);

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
    CHECK_NE(offset, 0);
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
class VixlInstruction<"fccmp"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& vn,
                                   const auto& vm,
                                   unsigned nzcv,
                                   vixl::aarch64::Condition cond) {
    return assembler.Fccmp(vn, vm, static_cast<vixl::aarch64::StatusFlags>(nzcv << 28), cond);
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

enum UnsupportedSystemRegister { kUnsupportedFPSR };

template <>
class VixlInstruction<"mrs"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const vixl::aarch64::Register&,
                                   UnsupportedSystemRegister sysreg) {
    VIXL_ASSERT(sysreg == kUnsupportedFPSR);
    return assembler.Nop();
  }
  static decltype(auto) operator()(auto&& assembler,
                                   const vixl::aarch64::Register& rt,
                                   vixl::aarch64::SystemRegister sysreg) {
    return assembler.Mrs(rt, sysreg);
  }
};

template <>
class VixlInstruction<"msr"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   UnsupportedSystemRegister sysreg,
                                   const vixl::aarch64::Register&) {
    VIXL_ASSERT(sysreg == kUnsupportedFPSR);
    return assembler.Nop();
  }
  static decltype(auto) operator()(auto&& assembler,
                                   vixl::aarch64::SystemRegister sysreg,
                                   const vixl::aarch64::Register& rt) {
    return assembler.Msr(sysreg, rt);
  }
};

template <>
class VixlInstruction<"orr"> {
 public:
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   const auto& rn,
                                   const auto& rm) {
    return assembler.Orr(rd, rn, rm);
  }
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   const auto& rn,
                                   const auto& rm,
                                   vixl::aarch64::Shift shift,
                                   unsigned amount) {
    return assembler.Orr(rd, rn, vixl::aarch64::Operand(rm, shift, amount));
  }
  static decltype(auto) operator()(auto&& assembler,
                                   const auto& rd,
                                   uint64_t imm,
                                   vixl::aarch64::Shift shift,
                                   unsigned amount) {
    VIXL_ASSERT(shift == vixl::aarch64::LSL);
    return assembler.Orr(rd, static_cast<int>(imm), amount);
  }
  static decltype(auto) operator()(auto&& assembler, const auto& rd, uint64_t imm) {
    return assembler.Orr(rd, static_cast<int>(imm));
  }
};

struct OpaqueVRegister {
  size_t index;
  size_t size;
  constexpr operator vixl::aarch64::VRegister() const {
    return vixl::aarch64::VRegister(index, size);
  }
  constexpr friend bool IsSameFormat(OpaqueVRegister x, OpaqueVRegister y) {
    return x.size == y.size;
  }
};

struct VRegister {
  size_t index;
  vixl::aarch64::VectorFormat format;
  operator vixl::aarch64::VRegister() const { return vixl::aarch64::VRegister(index, format); }
  constexpr friend bool IsSameFormat(VRegister x, VRegister y) { return x.format == y.format; }
  constexpr friend bool IsSameFormat(OpaqueVRegister, VRegister) { return false; }
  constexpr friend bool IsSameFormat(VRegister, OpaqueVRegister) { return false; }
};

class Aarch64Assembler : public vixl::aarch64::MacroAssembler {
 public:
  Aarch64Assembler() : MacroAssembler(vixl::aarch64::PositionDependentCode) {
    SetCPUFeatures(vixl::CPUFeatures::All());
  }
  void EnableAssembler() { SetAllowAssembler(true); }
};

inline constexpr size_t kMaxLabels = 10;

enum RegState { kFree, kClobbered, kUse, kDef, kUseDef };
enum RegisterType { kUnknown, kScalar, kVector };
struct RegisterAllocation {
  RegisterType type;
  size_t index;
};

template <StringLiteral kOperands, StringLiteral kClobbers>
struct InterpretArmAllocations {
 private:
  static constexpr auto kColon = [](char ch) { return ch == ':'; };

  static constexpr auto kSplitOperands = SplitLiteral<kOperands>(kColon);
  static constexpr size_t kNumOperands = std::tuple_size_v<decltype(kSplitOperands)>;

 public:
  InterpretArmAllocations() {
    HandleClobbers();
    AllocateOperands();
  }

  std::array<RegisterAllocation, kNumOperands>& allocations() { return allocations_; }
  std::array<RegState, 31>& x_registers() { return x_registers_; }
  std::array<RegState, 32>& v_registers() { return v_registers_; }

 private:
  std::array<RegisterAllocation, kNumOperands> allocations_ = {};
  std::array<RegState, 31> x_registers_ = {};
  std::array<RegState, 32> v_registers_ = {};

  void HandleClobbers() {
    // Parse kClobbers. Currently we only support “x<N>” and “v<N>” clobbers and also permit “cc”
    // and “memory” clobbers (that are, correctly, ignored).
    static constexpr auto kSplitClobbers = SplitLiteral<kClobbers>(kColon);
    TypesToValues::ForEach<ValuesToTypes::MetaValues<&kSplitClobbers>>([this]<typename Clobber>() {
      constexpr StringLiteral kClobber = Clobber::kValue;
      if constexpr (std::string_view(kClobber) != "") {
        if constexpr (constexpr auto kRegIdx = NumberAfterPrefix<kClobber, unsigned, "x">();
                      kRegIdx.has_value()) {
          static_assert(kRegIdx->value <= 30, "InterpretArm supports only x0 to x30 clobbers");
          static_assert(std::string_view{kRegIdx->suffix} == "");
          x_registers_[kRegIdx->value] = kClobbered;
        } else if constexpr (constexpr auto kVRegIdx = NumberAfterPrefix<kClobber, unsigned, "v">();
                             kVRegIdx.has_value()) {
          static_assert(kVRegIdx->value <= 31, "InterpretArm supports only v0 to v31 clobbers");
          static_assert(std::string_view{kVRegIdx->suffix} == "");
          v_registers_[kVRegIdx->value] = kClobbered;
        } else {
          static_assert(
              std::string_view(kClobber) == "cc" || std::string_view(kClobber) == "memory",
              "InterpretArm supports only 'cc', 'memory', 'x0'-'x30', and 'v0'-'v31' clobbers");
        }
      }
    });
  }

  void AllocateOperands() {
    std::random_device random;

    auto AllocateRegister =
        [&random](
            auto& registers, size_t num_candidates, auto permitted_states, auto requested_states) {
          std::uniform_int_distribution<size_t> distribution(0, num_candidates - 1);
          size_t start_index = distribution(random);
          for (size_t count = 0; count < num_candidates; ++count) {
            size_t index = (start_index + count) % num_candidates;
            if (ValuesToValues::Any(ValuesToValues::Zip(permitted_states, requested_states),
                                    [index, &registers](auto states_information) {
                                      auto [permitted, requested] = states_information;
                                      if (registers[index] == permitted) {
                                        registers[index] = requested;
                                        return true;
                                      }
                                      return false;
                                    })) {
              return index;
            }
          }
          FATAL("Failed to allocate register");
        };

    auto AllocateScalarRegister = [this, &AllocateRegister](auto permitted_states,
                                                            auto requested_states) {
      return AllocateRegister(x_registers_, 31, permitted_states, requested_states);
    };

    auto AllocateVectorRegister = [this, &AllocateRegister](size_t num_candidates,
                                                            auto permitted_states,
                                                            auto requested_states) {
      return AllocateRegister(v_registers_, num_candidates, permitted_states, requested_states);
    };

    auto NumCandidates = [](char constraint) -> size_t {
      if (constraint == 'x') return 16;
      if (constraint == 'y') return 8;
      return 32;
    };

    // 1. Allocate input registers (marked as kUse)
    TypesToValues::ForEach<TypesToTypes::Enumerate<ValuesToTypes::MetaValues<&kSplitOperands>>>(
        [this,
         &AllocateScalarRegister,
         &AllocateVectorRegister,
         &NumCandidates]<typename EnumeratedOperand> {
          constexpr size_t kOperandIdx = std::tuple_element_t<0, EnumeratedOperand>{};
          constexpr StringLiteral kOperand = std::tuple_element_t<1, EnumeratedOperand>::kValue;
          if constexpr (std::string_view{kOperand} == "r") {
            allocations_[kOperandIdx] = {
                kScalar, AllocateScalarRegister(std::array{kFree}, std::array{kUse})};
          } else if constexpr (std::string_view{kOperand} == "w" ||
                               std::string_view{kOperand} == "x" ||
                               std::string_view{kOperand} == "y") {
            constexpr char constraint = kOperand.value[0];
            allocations_[kOperandIdx] = {
                kVector,
                AllocateVectorRegister(
                    NumCandidates(constraint), std::array{kFree}, std::array{kUse})};
          }
        });

    // 2. Allocate numbered and operands.
    TypesToValues::ForEach<TypesToTypes::Enumerate<ValuesToTypes::MetaValues<&kSplitOperands>>>(
        [this,
         &AllocateScalarRegister,
         &AllocateVectorRegister,
         &NumCandidates]<typename EnumeratedOperand> {
          constexpr size_t kOperandIdx = std::tuple_element_t<0, EnumeratedOperand>{};
          constexpr StringLiteral kOperand = std::tuple_element_t<1, EnumeratedOperand>::kValue;
          if constexpr (constexpr auto kOpIdx = NumberAfterPrefix<kOperand, unsigned>();
                        kOpIdx.has_value()) {
            static_assert(kOpIdx->value < kNumOperands);
            static_assert(std::string_view{kOpIdx->suffix} == "");

            constexpr StringLiteral kTargetOperand = std::get<kOpIdx->value>(kSplitOperands);
            if constexpr (std::string_view{kTargetOperand} == "=r" ||
                          std::string_view{kTargetOperand} == "=&r") {
              allocations_[kOperandIdx] = allocations_[kOpIdx->value] = {
                  kScalar, AllocateScalarRegister(std::array{kFree}, std::array{kUseDef})};
            } else if constexpr (std::string_view{kTargetOperand} == "=w" ||
                                 std::string_view{kTargetOperand} == "=&w" ||
                                 std::string_view{kTargetOperand} == "=x" ||
                                 std::string_view{kTargetOperand} == "=&x" ||
                                 std::string_view{kTargetOperand} == "=y" ||
                                 std::string_view{kTargetOperand} == "=&y") {
              constexpr char constraint = kOperand.value[std::size(kOperand.value) - 2];
              allocations_[kOperandIdx] = allocations_[kOpIdx->value] = {
                  kVector,
                  AllocateVectorRegister(
                      NumCandidates(constraint), std::array{kFree}, std::array{kUseDef})};
            } else {
              static_assert(kDependentValueFalse<kTargetOperand>);
            }
          } else {
            // Ensure that we don't miss any operand types.
            static_assert(
                std::string_view{kOperand} == "r" || std::string_view{kOperand} == "=r" ||
                std::string_view{kOperand} == "=&r" || std::string_view{kOperand} == "+r" ||
                std::string_view{kOperand} == "w" || std::string_view{kOperand} == "=w" ||
                std::string_view{kOperand} == "=&w" || std::string_view{kOperand} == "+w" ||
                std::string_view{kOperand} == "x" || std::string_view{kOperand} == "=x" ||
                std::string_view{kOperand} == "=&x" || std::string_view{kOperand} == "+x" ||
                std::string_view{kOperand} == "y" || std::string_view{kOperand} == "=y" ||
                std::string_view{kOperand} == "=&y" || std::string_view{kOperand} == "+y");
          }
        });

    // 3. Allocate remaining output operands. The ones allocated at step #2 are skipped.
    TypesToValues::ForEach<TypesToTypes::Enumerate<ValuesToTypes::MetaValues<&kSplitOperands>>>(
        [this,
         &AllocateScalarRegister,
         &AllocateVectorRegister,
         &NumCandidates]<typename EnumeratedOperand> {
          constexpr size_t kOperandIdx = std::tuple_element_t<0, EnumeratedOperand>{};
          constexpr StringLiteral kOperand = std::tuple_element_t<1, EnumeratedOperand>::kValue;

          // If these are allocated in previous pass then don't allocate them here.
          if (allocations_[kOperandIdx].type == kUnknown) {
            if constexpr (std::string_view{kOperand} == "=r") {
              allocations_[kOperandIdx] = {
                  kScalar,
                  AllocateScalarRegister(std::array{kFree, kUse}, std::array{kDef, kUseDef})};
            } else if constexpr (std::string_view{kOperand} == "=w" ||
                                 std::string_view{kOperand} == "=x" ||
                                 std::string_view{kOperand} == "=y") {
              constexpr char constraint = kOperand.value[1];
              allocations_[kOperandIdx] = {kVector,
                                           AllocateVectorRegister(NumCandidates(constraint),
                                                                  std::array{kFree, kUse},
                                                                  std::array{kDef, kUseDef})};
            } else if constexpr (std::string_view{kOperand} == "+r" ||
                                 std::string_view{kOperand} == "=&r") {
              allocations_[kOperandIdx] = {
                  kScalar, AllocateScalarRegister(std::array{kFree}, std::array{kUseDef})};
            } else if constexpr (std::string_view{kOperand} == "+w" ||
                                 std::string_view{kOperand} == "=&w" ||
                                 std::string_view{kOperand} == "+x" ||
                                 std::string_view{kOperand} == "=&x" ||
                                 std::string_view{kOperand} == "+y" ||
                                 std::string_view{kOperand} == "=&y") {
              constexpr char constraint = kOperand.value[std::size(kOperand.value) - 2];
              allocations_[kOperandIdx] = {
                  kVector,
                  AllocateVectorRegister(
                      NumCandidates(constraint), std::array{kFree}, std::array{kUseDef})};
            }
          }
        });
  }
};

template <StringLiteral kAsm, StringLiteral kOperands>
class InterpretArmGenCode {
  static constexpr auto IsColon = [](char ch) { return ch == ':'; };

  static constexpr auto kSplitOperands = SplitLiteral<kOperands>(IsColon);
  static constexpr size_t kNumOperands = std::tuple_size_v<decltype(kSplitOperands)>;

 public:
  InterpretArmGenCode(Aarch64Assembler& as,
                      std::array<RegisterAllocation, kNumOperands>& allocations,
                      std::array<RegState, 31>& x_registers,
                      std::array<RegState, 32>& v_registers,
                      std::array<vixl::aarch64::Label, kMaxLabels>& labels)
      : as_(as),
        allocations_(allocations),
        x_registers_(x_registers),
        v_registers_(v_registers),
        labels_(labels),
        supported_(Generate()) {}
  InterpretArmGenCode(InterpretArmGenCode&&) = delete;
  operator bool() { return std::move(supported_); }

 private:
  static constexpr auto IsComma = [](char ch) { return ch == ','; };
  static constexpr auto IsDash = [](char ch) { return ch == '-'; };
  static constexpr auto IsEndOfLine = [](char ch) { return ch == '\n'; };
  static constexpr auto IsWhiteSpace = [](char ch) { return ch == ' ' || ch == '\t'; };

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
                static constexpr auto kArguments = SplitLiteral<kCleanedArgumentsLine>(IsComma);
                // To handle complex cases like “ld1 {%0.h}[7], [%x1], %x2” (which should be
                // interpered as two operands: “{%0.h}[7]” and “[%x1], %x2” to match VIXL operands
                // pairing we employ a hack: if second-to-last operand looks like  “[…]” (that is:
                // starts with `[` and ends with `]`) then next operand is merged with it.
                // It's not perfect but works for most memory addressing instructions and the rest
                // may be fixed in the final `VixlInstruction` fixup.
                constexpr size_t kArgumentsCount = std::tuple_size_v<decltype(kArguments)>;
                if constexpr (std::tuple_size_v<decltype(kArguments)> <= 1) {
                  return std::array{std::tuple{kInstructionName, kArguments}};
                } else {
                  constexpr StringLiteral kMaybeAddress = std::get<kArgumentsCount - 2>(kArguments);
                  if constexpr (kMaybeAddress.value[0] == '[' &&
                                kMaybeAddress.value[std::size(kMaybeAddress.value) - 2] == ']') {
                    return std::array{std::tuple{
                        kInstructionName,
                        std::tuple_cat(
                            ValuesToValues::Take<kArgumentsCount - 2>(kArguments),
                            std::tuple{
                                JoinLiterals<kMaybeAddress,
                                             std::get<kArgumentsCount - 1>(kArguments)>(',')})}};
                  } else {
                    return std::array{std::tuple{kInstructionName, kArguments}};
                  }
                }
              } else {
                return std::array{std::tuple{kInstructionName, std::tuple{}}};
              }
            }
          });

  static constexpr auto IsLabel = []<typename PotentialLabelName>(PotentialLabelName) {
    constexpr StringLiteral kPotentialLabelName = PotentialLabelName::kValue;
    if constexpr (constexpr auto kLabel = NumberAfterPrefix<kPotentialLabelName, unsigned>();
                  kLabel.has_value()) {
      // Label recognized as number and colon after said number. Only kMaxLabels labels are
      // supported.
      static_assert(kLabel->value < kMaxLabels);
      static_assert(std::string_view{kLabel->suffix} == ":");
      return std::optional{kLabel->value};
    }
    return std::optional<unsigned>{};
  };

  static constexpr auto IsInvalidInstruction = []<typename MetaIndex>(bool print_error_message =
                                                                          false) {
    constexpr StringLiteral kInstructionName =
        std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
    if constexpr (IsLabel(kMeta<kInstructionName>).has_value()) {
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
  std::array<RegisterAllocation, kNumOperands>& allocations_;
  std::array<RegState, 31>& x_registers_;
  std::array<RegState, 32>& v_registers_;
  std::array<vixl::aarch64::Label, kMaxLabels>& labels_;
  bool supported_;

  bool Generate() {
    if constexpr (TypesToValues::Any<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
                      IsInvalidInstruction)) {
      TypesToValues::ForEach<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
          IsInvalidInstruction, true);
      return false;
    } else {
      constexpr size_t kMachineInstructionCount =
          TypesToValues::Produce<TypesToTypes::Indexes<decltype(kInstructionsSplitInfo)>>(
              size_t{0}, []<typename MetaIndex>(size_t& counter) {
                constexpr StringLiteral kInstructionName =
                    std::get<0>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
                if constexpr (IsLabel(kMeta<kInstructionName>).has_value()) {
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
              if constexpr (constexpr auto kLabel = IsLabel(kMeta<kInstructionName>);
                            kLabel.has_value()) {
                as_.Bind(&labels_[*kLabel]);
              } else {
                static constexpr auto kArguments =
                    std::get<1>(std::get<MetaIndex{}>(kInstructionsSplitInfo));
                std::apply(
                    VixlInstruction<kInstructionName>{},
                    std::tuple_cat(
                        std::tuple<Aarch64Assembler&>{as_},
                        TypesToValues::FlatMap<
                            ValuesToTypes::MetaValues<&kArguments>>([this]<typename Operand>() {
                          (void)this;
                          constexpr StringLiteral kOperand = Operand::kValue;
                          if constexpr (auto result = TryGetFixedArgument<kOperand>();
                                        !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetRegister<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetVectorRegister<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetVectorRegisterList<kOperand>();
                                               !std::is_same_v<std::monostate, decltype(result)>) {
                            return result;
                          } else if constexpr (auto result = TryGetMemOperand<kOperand>();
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
    } else if constexpr (std::string_view(kOperand) == "fpsr") {
      return std::tuple{kUnsupportedFPSR};
    } else if constexpr (std::string_view(kOperand) == "fpcr") {
      return std::tuple{vixl::aarch64::FPCR};
    } else if constexpr (std::string_view(kOperand) == "xzr") {
      return std::tuple{vixl::aarch64::xzr};
    } else if constexpr (std::string_view(kOperand) == "wzr") {
      return std::tuple{vixl::aarch64::wzr};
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
      static_assert(kRegIdx->prefix_counter <= 1);
      return std::tuple{vixl::aarch64::Register(allocations_[kRegIdx->value].index,
                                                32 << kRegIdx->prefix_counter)};
    } else if constexpr (constexpr auto kRegIdx = NumberAfterPrefix<kOperand, unsigned, "w", "x">();
                         kRegIdx.has_value()) {
      static_assert(kRegIdx->value <= 30);
      static_assert(std::string_view{kRegIdx->suffix} == "");
      static_assert(kRegIdx->prefix_counter <= 1);
      CHECK_EQ(x_registers_[kRegIdx->value], kClobbered);
      return std::tuple{vixl::aarch64::Register(kRegIdx->value, 32 << kRegIdx->prefix_counter)};
    } else if constexpr (std::string_view(kOperand) == "sp") {
      return std::tuple{vixl::aarch64::sp};
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand, bool kReturnBerberisRegisters = false>
  auto TryGetVectorRegister() {
    if constexpr (auto result = TryGetVectorRegisterCore<kOperand>(
                      [this](auto template_register, auto parsed_index) {
                        constexpr bool kTemplateRegister = template_register;
                        constexpr size_t kParsedIndex = parsed_index;

                        if constexpr (kTemplateRegister) {
                          static_assert(kParsedIndex < std::tuple_size_v<decltype(kSplitOperands)>);
                          CHECK_EQ(allocations_[kParsedIndex].type, kVector);
                          return allocations_[kParsedIndex].index;
                        } else {
                          static_assert(kParsedIndex <= 31);
                          CHECK_EQ(v_registers_[kParsedIndex], kClobbered);
                          return kParsedIndex;
                        }
                      });
                  !std::is_same_v<std::monostate, decltype(result)>) {
      if constexpr (kReturnBerberisRegisters) {
        return result;
      } else if constexpr (std::is_same_v<std::tuple<VRegister, size_t>, decltype(result)>) {
        return std::tuple<vixl::aarch64::VRegister, size_t>{result};
      } else {
        static_assert(std::is_same_v<std::tuple<OpaqueVRegister>, decltype(result)> ||
                      std::is_same_v<std::tuple<VRegister>, decltype(result)>);
        return std::tuple<vixl::aarch64::VRegister>{result};
      }
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  static constexpr auto TryGetVectorRegisterCore(auto GetIndex) {
    if constexpr (constexpr auto kRegIdxInfo = NumberAfterPrefix<kOperand,
                                                                 unsigned,
                                                                 "%q",
                                                                 "%d",
                                                                 "%s",
                                                                 "%h",
                                                                 "%b",
                                                                 "q",
                                                                 "d",
                                                                 "s",
                                                                 "h",
                                                                 "b",
                                                                 "%",
                                                                 "v">();
                  kRegIdxInfo.has_value()) {
      constexpr size_t kPrefix = kRegIdxInfo->prefix_counter;
      constexpr bool kIsTemplate = kPrefix < 5 || kPrefix == 10;

      size_t index = GetIndex(kMeta<kIsTemplate>, kMeta<kRegIdxInfo->value>);

      constexpr bool kHasSizePrefix = kPrefix < 10;
      if constexpr (kHasSizePrefix) {
        static_assert(std::string_view{kRegIdxInfo->suffix} == "");
        constexpr std::array<size_t, 5> kSizes = {128, 64, 32, 16, 8};
        return std::tuple{OpaqueVRegister{index, kSizes[kPrefix % 5]}};
      } else {
        if constexpr (std::string_view{kRegIdxInfo->suffix} == ".8b") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat8B}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".16b") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat16B}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".4h") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat4H}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".8h") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat8H}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".2s") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat2S}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".4s") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat4S}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".1d") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat1D}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".2d") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat2D}};
        } else if constexpr (std::string_view{kRegIdxInfo->suffix} == ".1q") {
          return std::tuple{VRegister{index, vixl::aarch64::kFormat1Q}};
        } else if constexpr (
            constexpr auto kLaneInfo =
                NumberAfterPrefix<kRegIdxInfo->suffix, size_t, ".d[", ".s[", ".h[", ".b[">();
            kLaneInfo.has_value()) {
          static_assert(kLaneInfo->value < (2 << kLaneInfo->prefix_counter));
          static_assert(std::string_view{kLaneInfo->suffix} == "]");
          static_assert(kLaneInfo->prefix_counter <= 3);
          static constexpr std::array<vixl::aarch64::VectorFormat, 4> kFormats = {
              vixl::aarch64::kFormatD,
              vixl::aarch64::kFormatS,
              vixl::aarch64::kFormatH,
              vixl::aarch64::kFormatB};
          return std::tuple{VRegister{index, kFormats[kLaneInfo->prefix_counter]},
                            kLaneInfo->value};
        } else {
          static_assert(kDependentValueFalse<kRegIdxInfo->suffix>,
                        "Unsupported vector register suffix");
        }
      }
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  auto TryGetVectorRegisterList() {
    constexpr bool RegisterGroupWithComma =
        std::char_traits<char>::find(std::begin(kOperand.value), std::size(kOperand.value), ',') !=
        nullptr;
    constexpr bool RegisterGroupWithDash =
        std::char_traits<char>::find(std::begin(kOperand.value), std::size(kOperand.value), '-') !=
        nullptr;
    if constexpr (kOperand.value[0] != '{') {
      return std::monostate{};
    } else if constexpr ((RegisterGroupWithComma || RegisterGroupWithDash) &&
                         std::char_traits<char>::find(
                             std::begin(kOperand.value), std::size(kOperand.value), '%')) {
      static_assert(kDependentValueFalse<kOperand>,
                    "Use of %N format with multiple registers is forbidden");
    } else if constexpr (RegisterGroupWithDash) {
      static constexpr auto kBrcketPos =
          std::char_traits<char>::find(std::begin(kOperand.value), std::size(kOperand.value), '}') -
          std::begin(kOperand.value);
      static constexpr auto kRegList = SubLiteral<kOperand, 1, kBrcketPos - 1>();
      static constexpr auto kLaneSuffix = SubLiteral<kOperand, kBrcketPos + 1>();
      static constexpr auto kRegs = SplitLiteral<kRegList>(IsDash);
      static_assert(std::tuple_size_v<decltype(kRegs)> == 2);

      constexpr auto GetRegisterIndex = [](auto template_register, auto parsed_index) {
        constexpr bool kTemplateRegister = template_register;
        constexpr size_t kParsedIndex = parsed_index;

        static_assert(!kTemplateRegister);
        static_assert(kParsedIndex <= 31);
        return kParsedIndex;
      };

      static_assert(std::string_view{kLaneSuffix} == "");
      constexpr auto result = TypesToValues::FlatMap<ValuesToTypes::MetaValues<&kRegs>>(
          [GetRegisterIndex]<typename RegStr>() {
            constexpr StringLiteral kReg = RegStr::kValue;
            auto res = TryGetVectorRegisterCore<kReg>(GetRegisterIndex);
            static_assert(!std::is_same_v<std::monostate, decltype(res)>);
            return res;
          });
      static_assert(ValuesToValues::All(result, [&result](auto&& element) {
        return IsSameFormat(std::get<0>(result), element);
      }));
      CHECK_EQ(v_registers_[std::get<0>(result).index], kClobbered);
      CHECK_EQ(v_registers_[std::get<1>(result).index], kClobbered);
      constexpr size_t kREgisterGroupSize =
          (std::get<1>(result).index - std::get<0>(result).index) & 0b1'1111;
      if constexpr (kREgisterGroupSize == 1) {
        return std::tuple<vixl::aarch64::VRegister, vixl::aarch64::VRegister>{result};
      } else if constexpr (kREgisterGroupSize == 2) {
        auto second_register = std::get<0>(result);
        second_register.index = (second_register.index + 1) & 0b1'1111;
        CHECK_EQ(v_registers_[second_register.index], kClobbered);
        return std::
            tuple<vixl::aarch64::VRegister, vixl::aarch64::VRegister, vixl::aarch64::VRegister>{
                std::get<0>(result), second_register, std::get<1>(result)};
      } else {
        static_assert(kREgisterGroupSize == 3);
        auto second_register = std::get<0>(result);
        second_register.index = (second_register.index + 1) & 0b1'1111;
        CHECK_EQ(v_registers_[second_register.index], kClobbered);
        auto third_register = second_register;
        third_register.index = (third_register.index + 1) & 0b1'1111;
        CHECK_EQ(v_registers_[third_register.index], kClobbered);
        return std::tuple<vixl::aarch64::VRegister,
                          vixl::aarch64::VRegister,
                          vixl::aarch64::VRegister,
                          vixl::aarch64::VRegister>{
            std::get<0>(result), second_register, third_register, std::get<1>(result)};
      }
    } else {
      static constexpr auto kBrcketPos =
          std::char_traits<char>::find(std::begin(kOperand.value), std::size(kOperand.value), '}') -
          std::begin(kOperand.value);
      static constexpr auto kRegList = SubLiteral<kOperand, 1, kBrcketPos - 1>();
      static constexpr auto kLaneSuffix = SubLiteral<kOperand, kBrcketPos + 1>();
      static constexpr auto kRegs = SplitLiteral<kRegList>(IsComma);

      if constexpr (std::string_view{kLaneSuffix} == "") {
        auto result =
            TypesToValues::FlatMap<ValuesToTypes::MetaValues<&kRegs>>([this]<typename RegStr>() {
              constexpr StringLiteral kReg = RegStr::kValue;
              auto res = this->TryGetVectorRegister<kReg, /* kReturnBerberisRegisters = */ true>();
              static_assert(!std::is_same_v<std::monostate, decltype(res)>);
              return res;
            });
        CHECK(ValuesToValues::All(result, [&result](auto&& element) {
          return IsSameFormat(std::get<0>(result), element);
        }));
        return ValuesToValues::Map(
            result, [](auto&& reg) -> vixl::aarch64::VRegister { return std::move(reg); });
      } else {
        unsigned lane = ~unsigned(0);
        auto regs_tuple = TypesToValues::FlatMap<ValuesToTypes::MetaValues<&kRegs>>(
            [this, &lane]<typename RegStr>() {
              constexpr StringLiteral kReg = RegStr::kValue;
              auto res = this->TryGetVectorRegister<ConcatLiterals<kReg, kLaneSuffix>(),
                                                    /* kReturnBerberisRegisters = */ true>();
              static_assert(!std::is_same_v<std::monostate, decltype(res)>);
              if (lane == ~unsigned(0)) {
                lane = std::get<1>(res);
              } else {
                CHECK_EQ(lane, std::get<1>(res));
              }
              return std::tuple{std::get<0>(res)};
            });
        CHECK(ValuesToValues::All(regs_tuple, [&regs_tuple](auto&& element) {
          return IsSameFormat(std::get<0>(regs_tuple), element);
        }));
        return std::tuple_cat(
            ValuesToValues::Map(
                regs_tuple, [](auto&& reg) -> vixl::aarch64::VRegister { return std::move(reg); }),
            std::tuple{static_cast<int>(lane)});
      }
    }
  }

  template <StringLiteral kOperand>
  auto TryGetMemOperand() {
    constexpr size_t kLen = std::size(kOperand.value) - 1;
    if constexpr (kLen >= 2 && kOperand.value[0] == '[') {
      // Pre-index: [reg, #imm]! or [reg, reg2]!
      if constexpr (kOperand.value[kLen - 1] == '!' && kOperand.value[kLen - 2] == ']') {
        constexpr auto kInner = SubLiteral<kOperand, 1, kLen - 3>();
        constexpr auto kParts = SplitLiteral<kInner>(IsComma);
        static_assert(std::tuple_size_v<decltype(kParts)> == 2, "Invalid pre-indexed MemOperand");
        constexpr auto kRegStr = std::get<0>(kParts);
        constexpr auto kImmStr = std::get<1>(kParts);

        if constexpr (auto reg_res = TryGetRegister<kRegStr>();
                      !std::is_same_v<std::monostate, decltype(reg_res)>) {
          if constexpr (auto reg2_res = TryGetRegister<kImmStr>();
                        !std::is_same_v<std::monostate, decltype(reg2_res)>) {
            return std::tuple{vixl::aarch64::MemOperand(
                std::get<0>(reg_res), std::get<0>(reg2_res), vixl::aarch64::PreIndex)};
          } else if constexpr (constexpr auto imm_res = NumberAfterPrefix<kImmStr, int, "#">();
                               imm_res.has_value()) {
            static_assert(std::string_view{imm_res->suffix} == "");

            return std::tuple{vixl::aarch64::MemOperand(
                std::get<0>(reg_res), imm_res->value, vixl::aarch64::PreIndex)};
          }
        } else {
          return std::monostate{};
        }
      } else {
        // Handle post-indexing: split-out post-index (if any).
        constexpr auto kSuboperands = SplitLiteral<kOperand>(IsComma);
        constexpr auto kMainOperand = std::get<0>(kSuboperands);
        constexpr size_t kLen = std::size(kMainOperand.value) - 1;
        // Plain, Pre-Index, or Offset:
        //   “[reg]”, “[reg], reg2”, “[reg], #imm”, “[reg]”, “[reg, #imm]”, or “[reg, reg2]”
        if constexpr (kLen >= 2 && kMainOperand.value[0] == '[' &&
                      kMainOperand.value[kLen - 1] == ']') {
          constexpr auto kInner = SubLiteral<kMainOperand, 1, kLen - 2>();
          constexpr auto kParts = SplitLiteral<kInner>(IsComma);
          if constexpr (std::tuple_size_v<decltype(kParts)> == 1) {
            // Pre-index or Plain: “[reg], reg2”, “[reg], #imm”, “[reg]”
            if constexpr (auto reg_res = TryGetRegister<kInner>();
                          !std::is_same_v<std::monostate, decltype(reg_res)>) {
              // Plain: “[reg]
              if constexpr (std::tuple_size_v<decltype(kSuboperands)> == 1) {
                return std::tuple{vixl::aarch64::MemOperand(std::get<0>(reg_res))};
              } else if constexpr (std::tuple_size_v<decltype(kSuboperands)> == 2) {
                constexpr auto kImmStr = std::get<1>(kSuboperands);
                if constexpr (auto reg_idx = TryGetRegister<kImmStr>();
                              !std::is_same_v<std::monostate, decltype(reg_idx)>) {
                  return std::tuple{vixl::aarch64::MemOperand(
                      std::get<0>(reg_res), std::get<0>(reg_idx), vixl::aarch64::PostIndex)};
                } else if constexpr (constexpr auto imm_res =
                                         NumberAfterPrefix<kImmStr, int, "#">();
                                     imm_res.has_value()) {
                  static_assert(std::string_view{imm_res->suffix} == "");

                  return std::tuple{vixl::aarch64::MemOperand(
                      std::get<0>(reg_res), imm_res->value, vixl::aarch64::PostIndex)};
                } else {
                  return std::monostate{};
                }
              } else {
                return std::monostate{};
              }
            } else {
              return std::monostate{};
            }
          } else if constexpr (std::tuple_size_v<decltype(kParts)> == 2 &&
                               // We shouldn't have both pre- and postoperands simultaneously.
                               std::tuple_size_v<decltype(kSuboperands)> == 1) {
            // Offset: “[reg, reg2]” or “[reg, #imm]”
            constexpr auto kRegStr = std::get<0>(kParts);
            constexpr auto kImmStr = std::get<1>(kParts);

            if constexpr (auto reg_res = TryGetRegister<kRegStr>();
                          !std::is_same_v<std::monostate, decltype(reg_res)>) {
              if constexpr (auto reg2_res = TryGetRegister<kImmStr>();
                            !std::is_same_v<std::monostate, decltype(reg2_res)>) {
                return std::tuple{vixl::aarch64::MemOperand(
                    std::get<0>(reg_res), std::get<0>(reg2_res), vixl::aarch64::Offset)};
              } else if constexpr (constexpr auto imm_res = NumberAfterPrefix<kImmStr, int, "#">();
                                   imm_res.has_value()) {
                static_assert(std::string_view{imm_res->suffix} == "");

                return std::tuple{vixl::aarch64::MemOperand(
                    std::get<0>(reg_res), imm_res->value, vixl::aarch64::Offset)};
              } else {
                return std::monostate{};
              }
            } else {
              return std::monostate{};
            }
          } else {
            return std::monostate{};
          }
        } else {
          return std::monostate{};
        }
      }
    } else {
      return std::monostate{};
    }
  }

  template <StringLiteral kOperand>
  static constexpr auto TryGetImmediate() {
    if constexpr (constexpr auto kValue = NumberAfterPrefix<kOperand, uint64_t, "#">();
                  kValue.has_value() && std::string_view{kValue->suffix} == "") {
      return std::tuple{kValue->value};
    } else if constexpr (kOperand.value[0] == '#') {
      // Note that we couldn't parse floats at compile-time, but NumberAfterPrefix guarantees that
      // there are no suffix at runtime.
      auto kFloatValue = NumberAfterPrefix<kOperand, double, "#">();
      return std::tuple{kFloatValue->value};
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
      static_assert(kShiftAmount->prefix_counter <= 9);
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
      static_assert(kLabel->value < kMaxLabels);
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
  static constexpr auto IsColon = [](char ch) { return ch == ':'; };

  static constexpr auto kSplitOperands = SplitLiteral<kOperands>(IsColon);
  static constexpr size_t kNumOperands = std::tuple_size_v<decltype(kSplitOperands)>;

 public:
  InterpretArmExecute(Aarch64Assembler& as,
                      std::array<RegisterAllocation, kNumOperands>& allocations,
                      vixl::aarch64::Simulator& simulator,
                      ArgTuple&& args)
      : as_(as),
        allocations_(allocations),
        simulator_(simulator),
        result_(Execute(std::move(args))) {}
  InterpretArmExecute(InterpretArmExecute&&) = delete;
  operator ResTuple() { return std::move(result_); }

 private:
  Aarch64Assembler& as_;
  std::array<RegisterAllocation, kNumOperands>& allocations_;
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
    auto kArgRegisterInfo = ValuesToValues::ToArray<RegisterAllocation>(
        TypesToValues::FlatMapWithTemporary<ValuesToTypes::MetaValues<&kSplitOperands>,
                                            size_t /* arg_counter = 0 */>(
            [this]<typename Operand>(size_t& counter) {
              constexpr StringLiteral kOperand = Operand::kValue;
              if constexpr (kOperand.value[0] != '=') {
                return std::tuple{allocations_[counter++]};
              } else {
                counter++;
                return std::tuple{};
              }
            }));

    // Read input data from the `args` tuple and store it into the corresponding VIXL registers.
    ValuesToValues::ForEach(ValuesToValues::Zip(kArgRegisterInfo, args),
                            [this](auto&& argument_info) {
                              auto& [allocation, arg] = argument_info;
                              using ArgType = std::decay_t<decltype(arg)>;
                              if (allocation.type == kScalar) {
                                simulator_.WriteXRegister(allocation.index, arg);
                              } else {
                                simulator_.WriteVRegister<ArgType>(allocation.index, arg);
                              }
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
      auto [type, index] = allocations_[kRegIdx];
      if (type == kScalar) {
        return static_cast<ResType>(simulator_.ReadXRegister(index));
      } else {
        return simulator_.ReadVRegister<ResType>(index);
      }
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
  InterpretArmAllocations<kOperands, kClobbers> allocator;
  std::array<vixl::aarch64::Label, kMaxLabels> labels;
  vixl::aarch64::Decoder decoder;
  vixl::aarch64::Simulator simulator(&decoder);

  if (InterpretArmGenCode<kAsm, kOperands>(
          as, allocator.allocations(), allocator.x_registers(), allocator.v_registers(), labels)) {
    return InterpretArmExecute<kOperands, ResTuple, ArgTuple>(
        as, allocator.allocations(), simulator, std::move(args));
  } else {
    return {};
  }
}

}  // namespace berberis

#define ASSERT_NO_Q_BIT(fpsr)
#define ASSERT_Q_BIT(fpsr)

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_UTILITY_EMU_IMPL_H_
