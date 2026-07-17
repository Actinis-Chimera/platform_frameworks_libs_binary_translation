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

#include "berberis/backend/x86_64/ssa.h"

#include <cstddef>
#include <utility>

#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/arena_vector.h"
#include "berberis/base/checks.h"
#include "berberis/base/tracing.h"

namespace berberis::x86_64 {

namespace {

bool IsLiveOutSameAsLiveIn(const MachineEdge* edge, size_t i) {
  return edge->src()->live_out().at(i) == edge->dst()->live_in().at(i);
}

}  // namespace

bool CheckSSA(MachineIR* machine_ir, bool is_global_ssa) {
  // In local SSA mode (!kUseGlobalSSA), SSA is only enforced within each basic block (or region),
  // so set_registers is cleared at the start of every basic block.
  // In global SSA mode (kUseGlobalSSA), every virtual register across the entire machine_ir
  // can be written to at most once globally, so set_registers tracks definitions across
  // all blocks.
  ArenaVector<bool> set_registers(machine_ir->NumVReg(), false, machine_ir->arena());
  ArenaVector<bool> local_set_registers(
      is_global_ssa * machine_ir->NumVReg(), false, machine_ir->arena());
  for (auto* bb : machine_ir->bb_list()) {
    auto& locally_set_registers = is_global_ssa ? local_set_registers : set_registers;
    std::fill(begin(locally_set_registers), end(locally_set_registers), false);
    for (size_t i = 0; i < bb->live_in().size(); ++i) {
      auto reg = bb->live_in().at(i);
      if (!reg.IsVReg()) {
        TRACE("Non-vreg %s living-in before lowering", GetMachineRegDebugString(reg).c_str());
        return false;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (locally_set_registers.at(vreg_idx)) {
        return false;
      }
      locally_set_registers.at(vreg_idx) = true;

      // Check predecessor live_out compatibility for this live_in register.
      if (!is_global_ssa || bb->in_edges().size() <= 1) {
        // For non-SSA mode across all basic blocks (including merges), and for non-merge blocks
        // (<= 1 predecessor) in global SSA mode, ensure that each register in live_in is present
        // in live_out of every predecessor ("somewhere, maybe in a different place").
        for (auto* edge : bb->in_edges()) {
          if (!Contains(edge->src()->live_out(), reg)) {
            return false;
          }
        }
      } else {
        // Global SSA mode with merge block (in_edges().size() >= 2):
        // Verify whether slot `i` is a Phi function (`all live_in are different from live_out`)
        // or a regular forwarded register (`all live_in are the same as live_out across all
        // preds`).
        auto* first_edge = bb->in_edges().front();
        if (first_edge->src()->live_out().size() <= i) {
          return false;
        }
        bool is_phi = false;
        for (auto* edge : bb->in_edges()) {
          if (edge->src()->live_out().size() <= i) {
            return false;
          }
          if (!IsLiveOutSameAsLiveIn(edge, i)) {
            is_phi = true;
            break;
          }
        }
        if (is_phi) {
          if (set_registers.at(vreg_idx)) {
            return false;
          }
          set_registers.at(vreg_idx) = true;
        }
      }
    }
    for (auto* insn : bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        auto& reg_kind = insn->RegKindAt(reg_idx);
        if (!reg_kind.IsDef()) {
          continue;
        }
        if (reg_kind.IsInput()) {
          return false;
        }
        auto reg = insn->RegAt(reg_idx);
        if (!reg.IsVReg()) {
          return false;
        }
        // For historical reasons, Berberis does not support copy operations with flags registers
        // and uses a singleton (kFLAGS) instead. We preserve that exception in both local and
        // global SSA modes.
        if (reg_kind.RegClass() == &x86_64::kFLAGS) {
          continue;
        }
        int vreg_idx = reg.GetVRegIndex();
        if (set_registers.at(vreg_idx)) {
          return false;
        }
        set_registers.at(vreg_idx) = true;
        if (is_global_ssa) {
          local_set_registers.at(vreg_idx) = true;
        }
      }
    }
    for (auto reg : bb->live_out()) {
      if (!reg.IsVReg()) {
        return false;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (!locally_set_registers.at(vreg_idx)) {
        return false;
      }
    }
  }
  return true;
}

void BuildSSA(MachineIR* /*machine_ir*/) {}

void LowerSSAInstructions(MachineIR* machine_ir) {
  if (!IsConfigFlagSet(kOptimizedInterRegionABI)) {
    if (!CheckSSA(machine_ir, false)) {
      FATAL("Incorrect IR:\n%s", machine_ir->GetDebugString().c_str());
    }
  }
  for (auto* bb : machine_ir->bb_list()) {
    auto& insn_list = bb->insn_list();
    for (auto insn_it = insn_list.begin(); insn_it != insn_list.end();) {
      if (!((*insn_it)->opcode() & (1 << kSSAOpcodeBit))) {
        ++insn_it;
        continue;
      }
      auto new_insns = machine_ir->LowerInsn(*insn_it);
      insn_it = insn_list.erase(insn_it);
      insn_list.splice(insn_it, std::move(new_insns));
    }
  }
}

}  // namespace berberis::x86_64
