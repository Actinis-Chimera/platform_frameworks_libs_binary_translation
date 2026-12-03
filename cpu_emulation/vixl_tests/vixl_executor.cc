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

#include "vixl_executor.h"

#include <bit>
#include <iterator>
#include <mutex>

#include "aarch64/decoder-aarch64.h"
#include "aarch64/simulator-aarch64.h"

#include "berberis/base/checks.h"
#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/guest_state/guest_state_utils.h"

namespace berberis {

namespace {

void SyncToVixl(ThreadState* state, vixl::aarch64::Simulator* sim) {
  using namespace vixl::aarch64;
  for (size_t i = 0; i < std::size(state->cpu.x); ++i) {
    sim->WriteRegister<uint64_t>(i, state->cpu.x[i], Simulator::NoRegLog);
  }
  sim->WriteRegister<uint64_t>(kSPRegInternalCode, state->cpu.sp, Simulator::NoRegLog);

  for (size_t i = 0; i < std::size(state->cpu.v); ++i) {
    sim->WriteQRegister(i, std::bit_cast<Simulator::qreg_t>(state->cpu.v[i]), Simulator::NoRegLog);
  }

  uint16_t nzcv = berberis::GetNZCV(&state->cpu);
  sim->ReadNzcv().SetN(berberis::GetN(nzcv));
  sim->ReadNzcv().SetZ(berberis::GetZ(nzcv));
  sim->ReadNzcv().SetC(berberis::GetC(nzcv));
  sim->ReadNzcv().SetV(berberis::GetV(nzcv));

  sim->ReadFpcr().SetRawValue(state->cpu.cached_fpcr);

  sim->WritePc(std::bit_cast<const Instruction*>(state->cpu.insn_addr));
}

void SyncFromVixl(vixl::aarch64::Simulator* sim, ThreadState* state) {
  using namespace vixl::aarch64;
  for (size_t i = 0; i < std::size(state->cpu.x); ++i) {
    state->cpu.x[i] = sim->ReadXRegister(i);
  }
  state->cpu.sp = sim->ReadXRegister(kSPRegInternalCode);

  for (size_t i = 0; i < std::size(state->cpu.v); ++i) {
    state->cpu.v[i] = std::bit_cast<std::decay_t<decltype(state->cpu.v[0])>>(sim->ReadQRegister(i));
  }

  bool n = sim->ReadN();
  bool z = sim->ReadZ();
  bool c = sim->ReadC();
  bool v = sim->ReadV();
  berberis::SetNZCV(&state->cpu, berberis::MakeNZCV(n, z, c, v));

  state->cpu.cached_fpcr = sim->ReadFpcr().GetRawValue();

  state->cpu.insn_addr = std::bit_cast<uint64_t>(sim->ReadPc());
}

constexpr bool kUseInterceptibleVixlExecutor = false;

}  // namespace

bool ExecuteOneInstructionWithVixl(ThreadState* state) {
  using namespace vixl::aarch64;
  static std::mutex mutex;
  static Decoder* decoder = new Decoder();
  static Simulator* simulator = [] {
    Simulator* simulator = new Simulator(decoder);
    simulator->DisableGCSCheck();
    return simulator;
  }();

  std::lock_guard<std::mutex> lock(mutex);

  SyncToVixl(state, simulator);

  simulator->ExecuteInstruction();

  SyncFromVixl(simulator, state);
  return true;
}

bool UseInterceptibleVixlExecutor() {
  return kUseInterceptibleVixlExecutor;
}

extern "C" __attribute__((visibility("default"))) bool BerberisExecuteOneInstructionWithVixl(
    berberis::ThreadState* state) {
  if constexpr (kUseInterceptibleVixlExecutor) {
    return berberis::ExecuteOneInstructionWithVixl(state);
  } else {
    FATAL("VIXL execution interface is disabled");
  }
}

extern "C" __attribute__((visibility("default"))) bool BerberisUseInterceptibleVixlExecutor() {
  return berberis::UseInterceptibleVixlExecutor();
}

}  // namespace berberis
