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

#include "gtest/gtest.h"

#include <cstdint>
#include <cstring>
#include <iterator>

#if defined(__x86_64__)
#include <x86intrin.h>
#endif

#include "aarch64/decoder-aarch64.h"
#include "aarch64/simulator-aarch64.h"

#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/guest_state/guest_state_utils.h"

namespace berberis {

class VixlTestHarness {
 public:
  VixlTestHarness(const uint32_t* code, size_t /*size*/) : code_(code), state_{} { Reset(); }

  void Reset() { state_.cpu.insn_addr = reinterpret_cast<uint64_t>(code_); }

  bool Run() {
    uint64_t next_insn_addr = state_.cpu.insn_addr + 4;
    bool success = RunOne();
    return success && state_.cpu.insn_addr == next_insn_addr;
  }

  bool RunBranch(uint64_t expected_target) {
    bool success = RunOne();
    return success && state_.cpu.insn_addr == expected_target;
  }

  void SetNZCV(uint8_t nzcv_bits) { berberis::SetNZCV(&state_.cpu, berberis::MakeNZCV(nzcv_bits)); }

  void CheckNZCV(uint8_t nzcv_bits) {
    EXPECT_EQ(berberis::GetNZCV(&state_.cpu) & berberis::MakeNZCV(0b1111),
              berberis::MakeNZCV(nzcv_bits));
  }

  void CheckNZCVAfterSub(uint8_t nzcv_bits) {
    // Carry is not-borrow
    CheckNZCV(nzcv_bits ^ 0b0010);
  }

  ThreadState* state() { return &state_; }

 private:
  bool RunOne() {
    using namespace vixl::aarch64;
    Decoder decoder;
    Simulator simulator(&decoder);

    SyncToVixl(&simulator);
    simulator.WritePc(reinterpret_cast<const Instruction*>(state_.cpu.insn_addr));

    simulator.ExecuteInstruction();

    SyncFromVixl(&simulator);
    return true;
  }

  void SyncToVixl(vixl::aarch64::Simulator* sim) {
    using namespace vixl::aarch64;
    for (size_t i = 0; i < std::size(state_.cpu.x); ++i) {
      sim->WriteRegister<uint64_t>(i, state_.cpu.x[i], Simulator::NoRegLog);
    }
    sim->WriteRegister<uint64_t>(kSPRegInternalCode, state_.cpu.sp, Simulator::NoRegLog);

    for (size_t i = 0; i < std::size(state_.cpu.v); ++i) {
      Simulator::qreg_t qval;
      memcpy(&qval.val, &state_.cpu.v[i], sizeof(qval.val));
      sim->WriteQRegister(i, qval, Simulator::NoRegLog);
    }

    uint16_t nzcv = berberis::GetNZCV(&state_.cpu);
    sim->ReadNzcv().SetN(berberis::GetN(nzcv));
    sim->ReadNzcv().SetZ(berberis::GetZ(nzcv));
    sim->ReadNzcv().SetC(berberis::GetC(nzcv));
    sim->ReadNzcv().SetV(berberis::GetV(nzcv));
  }

  void SyncFromVixl(vixl::aarch64::Simulator* sim) {
    using namespace vixl::aarch64;
    for (size_t i = 0; i < std::size(state_.cpu.x); ++i) {
      state_.cpu.x[i] = sim->ReadXRegister(i);
    }
    state_.cpu.sp = sim->ReadXRegister(kSPRegInternalCode);

    for (size_t i = 0; i < std::size(state_.cpu.v); ++i) {
      Simulator::qreg_t qval = sim->ReadQRegister(i);
      memcpy(&state_.cpu.v[i], &qval.val, sizeof(qval.val));
    }

    bool n = sim->ReadN();
    bool z = sim->ReadZ();
    bool c = sim->ReadC();
    bool v = sim->ReadV();
    berberis::SetNZCV(&state_.cpu, berberis::MakeNZCV(n, z, c, v));

    state_.cpu.insn_addr = reinterpret_cast<uint64_t>(sim->ReadPc());
  }

  const uint32_t* code_;
  ThreadState state_;
};

using TestHarness = VixlTestHarness;

constexpr uint64_t kTestValue64 = 0xffff'0000'ffff'0000ULL;
constexpr uint64_t kTestAddr64 = 0x0000'aaaa'ffff'0000ULL;

#define TESTSUITE BerberisVixlTest
#define VIXL_TEST_DISABLE(name) DISABLED_##name
#include "berberis/insn_tests/arm64/insn_tests_common-inl.h"

}  // namespace berberis
