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

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>

#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/base/algorithm.h"
#include "berberis/base/arena_vector.h"
#include "berberis/base/checks.h"
#include "berberis/base/tracing.h"

namespace berberis::x86_64 {

namespace {

bool IsLiveOutSameAsLiveIn(const MachineEdge* edge, size_t i) {
  return edge->src()->live_out().at(i) == edge->dst()->live_in().at(i);
}

bool IsSSADef(const auto* insn, int reg_idx) {
  const auto& reg_kind = insn->RegKindAt(reg_idx);
  return reg_kind.IsDef() && reg_kind.RegClass() != &x86_64::kFLAGS;
}

}  // namespace

SSACheckStatus CheckSSA(MachineIR* machine_ir, bool is_global_ssa) {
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
        return kSSANonVRegInLiveIn;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (locally_set_registers.at(vreg_idx)) {
        return kSSADuplicateLiveIn;
      }
      locally_set_registers.at(vreg_idx) = true;

      // Check predecessor live_out compatibility for this live_in register.
      if (!is_global_ssa || bb->in_edges().size() <= 1) {
        // For non-SSA mode across all basic blocks (including merges), and for non-merge blocks
        // (<= 1 predecessor) in global SSA mode, ensure that each register in live_in is present
        // in live_out of every predecessor ("somewhere, maybe in a different place").
        for (auto* edge : bb->in_edges()) {
          if (!Contains(edge->src()->live_out(), reg)) {
            return kSSALiveInNotInPredLiveOut;
          }
        }
      } else {
        // Global SSA mode with merge block (in_edges().size() >= 2):
        // Verify whether slot `i` is a Phi function (`all live_in are different from live_out`)
        // or a regular forwarded register (`all live_in are the same as live_out across all
        // preds`).
        auto* first_edge = bb->in_edges().front();
        if (first_edge->src()->live_out().size() <= i) {
          return kSSAPredLiveOutTooShort;
        }
        bool is_phi = false;
        for (auto* edge : bb->in_edges()) {
          if (edge->src()->live_out().size() <= i) {
            return kSSAPredLiveOutTooShort;
          }
          if (!IsLiveOutSameAsLiveIn(edge, i)) {
            is_phi = true;
            break;
          }
        }
        const MachineRegClass* reg_class =
            (i < bb->live_in_reg_classes().size()) ? bb->live_in_reg_classes().at(i) : nullptr;
        if (is_phi) {
          if (reg_class == nullptr) {
            return kSSAPhiMissingRegisterClass;
          }
          if (set_registers.at(vreg_idx)) {
            return kSSAPhiRegisterWrittenTwice;
          }
          set_registers.at(vreg_idx) = true;
        } else if (reg_class != nullptr) {
          return kSSANonPhiHasRegisterClass;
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
          return kSSAUseDefReg;
        }
        auto reg = insn->RegAt(reg_idx);
        if (!reg.IsVReg()) {
          return kSSANonVRegDef;
        }
        // For historical reasons, Berberis does not support copy operations with flags registers
        // and uses a singleton (kFLAGS) instead. We preserve that exception in both local and
        // global SSA modes.
        if (reg_kind.RegClass() == &x86_64::kFLAGS) {
          continue;
        }
        int vreg_idx = reg.GetVRegIndex();
        if (set_registers.at(vreg_idx)) {
          return kSSADoubleDefReg;
        }
        set_registers.at(vreg_idx) = true;
        if (is_global_ssa) {
          local_set_registers.at(vreg_idx) = true;
        }
      }
    }
    for (auto reg : bb->live_out()) {
      if (!reg.IsVReg()) {
        return kSSANonVRegInLiveOut;
      }
      int vreg_idx = reg.GetVRegIndex();
      if (!locally_set_registers.at(vreg_idx)) {
        return kSSALiveOutNotFromLiveInOrDef;
      }
    }
  }
  return kSSACheckSuccess;
}

namespace {

// Updates the register class for a basic block argument at `idx`.
// Setting the register class in live_in_reg_classes for the first time effectively creates
// and instantiates the Phi function at this basic block argument position.
bool UpdateLiveInRegClassAndReturnIfChanged(MachineBasicBlock* bb,
                                            size_t idx,
                                            const MachineRegClass* reg_class) {
  if (bb->live_in_reg_classes().size() < bb->live_in().size()) {
    bb->live_in_reg_classes().resize(bb->live_in().size(), nullptr);
  }
  auto& max_width_reg_class = bb->live_in_reg_classes().at(idx);
  if (max_width_reg_class == nullptr) {
    max_width_reg_class = reg_class;
    return true;
  }
  CHECK_EQ(IsGReg(max_width_reg_class), IsGReg(reg_class));
  CHECK_EQ(IsXReg(max_width_reg_class), IsXReg(reg_class));
  if (reg_class->RegSize() > max_width_reg_class->RegSize()) {
    max_width_reg_class = reg_class;
    return true;
  }
  return false;
}

struct ProcessMergePointJob {
  MachineBasicBlock* bb;
  size_t index;
  const MachineRegClass* reg_class;
};

bool AllPredecessorsPassRegAt(MachineBasicBlock* dst_bb, size_t reg_idx, MachineReg reg) {
  for (auto& in_edge : dst_bb->in_edges()) {
    if (in_edge->src()->live_out().at(reg_idx) != reg) {
      return false;
    }
  }
  return true;
}

// Helper to propagate a rename (from -> to) locally within a basic block and to its successors.
// We rename uses of 'from' to 'to' until we find a new definition of 'from' (which shadows it).
// If the rename reaches the end of the block, we propagate it to successors.
// For merge successors, we only propagate if all other predecessors have also been renamed
// to 'from' or 'to' (to avoid premature merge conflict).
void PropagateRedefineLocally(MachineBasicBlock* bb,
                              MachineInsnList::iterator insn,
                              const MachineRegClass* reg_class,
                              MachineReg from,
                              MachineReg to,
                              ArenaVector<ProcessMergePointJob>* merge_point_jobs,
                              ArenaVector<MachineBasicBlock*>* blocks_to_process) {
  while (insn != bb->insn_list().end()) {
    bool is_shadowed = false;
    for (int reg_idx = 0; reg_idx < (*insn)->NumRegOperands(); ++reg_idx) {
      auto reg = (*insn)->RegAt(reg_idx);
      if (reg == from) {
        auto& reg_kind = (*insn)->RegKindAt(reg_idx);
        if (reg_kind.IsDef()) {
          is_shadowed = true;
        } else {
          CHECK(reg_kind.IsInput());
          (*insn)->SetRegAt(reg_idx, to);
        }
      }
    }
    if (is_shadowed) {
      return;
    }
    ++insn;
  }
  auto live_out_it = Find(bb->live_out(), from);
  if (live_out_it == bb->live_out().end()) {
    return;
  }
  size_t reg_idx = std::distance(bb->live_out().begin(), live_out_it);
  for (auto& edge : bb->out_edges()) {
    MachineBasicBlock* dst_bb = edge->dst();
    bool propagate = true;
    ArenaVector<MachineReg>::iterator it;
    if (dst_bb->in_edges().size() > 1) {
      CHECK_LT(reg_idx, dst_bb->live_in().size());
      // We need to at least process reg_class at the merge point later, even if
      // there are no need to propagate register.
      merge_point_jobs->push_back({dst_bb, reg_idx, reg_class});
      propagate = AllPredecessorsPassRegAt(dst_bb, reg_idx, from);
      it = dst_bb->live_in().begin() + reg_idx;
    } else {
      it = Find(dst_bb->live_in(), from);
      if (it == dst_bb->live_in().end()) {
        continue;
      }
    }
    if (propagate) {
      *it = to;
      blocks_to_process->push_back(dst_bb);
    }
  }
  *live_out_it = to;
}

void PropagateRedefineInBasicBlocks(MachineBasicBlock* start_bb,
                                    MachineInsnList::iterator start_insn,
                                    const MachineRegClass* reg_class,
                                    MachineReg from,
                                    MachineReg to,
                                    ArenaVector<ProcessMergePointJob>* merge_point_jobs,
                                    ArenaVector<MachineBasicBlock*>* blocks_to_process) {
  PropagateRedefineLocally(
      start_bb, start_insn, reg_class, from, to, merge_point_jobs, blocks_to_process);
  while (!blocks_to_process->empty()) {
    MachineBasicBlock* curr_bb = blocks_to_process->back();
    blocks_to_process->pop_back();
    PropagateRedefineLocally(curr_bb,
                             curr_bb->insn_list().begin(),
                             reg_class,
                             from,
                             to,
                             merge_point_jobs,
                             blocks_to_process);
  }
}

// Helper to propagate a promoted register class across merge blocks without modifying virtual
// register numbers or instruction operands.
// When a Phi function's register class is promoted during Step 3 (`already_phi`), its existing
// virtual register is preserved. We only need to push the promoted register class to downstream
// merge points so that their Phi functions can also be promoted if necessary.
void PropagateRegClass(MachineBasicBlock* start_bb,
                       const MachineRegClass* reg_class,
                       MachineReg reg,
                       ArenaVector<ProcessMergePointJob>* merge_point_jobs,
                       ArenaVector<MachineBasicBlock*>* blocks_to_process) {
  CHECK(blocks_to_process->empty());
  blocks_to_process->push_back(start_bb);
  while (!blocks_to_process->empty()) {
    MachineBasicBlock* curr_bb = blocks_to_process->back();
    blocks_to_process->pop_back();
    auto live_out_it = Find(curr_bb->live_out(), reg);
    if (live_out_it == curr_bb->live_out().end()) {
      continue;
    }
    size_t reg_idx = std::distance(curr_bb->live_out().begin(), live_out_it);
    for (auto& edge : curr_bb->out_edges()) {
      MachineBasicBlock* dst_bb = edge->dst();
      bool propagate = true;
      if (dst_bb->in_edges().size() > 1) {
        // We need to at least process reg_class at the merge point later, even if
        // there are no need to propagate register.
        merge_point_jobs->push_back({dst_bb, reg_idx, reg_class});
        propagate = AllPredecessorsPassRegAt(dst_bb, reg_idx, reg);
      } else {
        auto it = Find(dst_bb->live_in(), reg);
        if (it == dst_bb->live_in().end()) {
          continue;
        }
      }
      if (propagate) {
        blocks_to_process->push_back(dst_bb);
      }
    }
  }
}

}  // namespace

// ================================================================================================
// Explanation and Correctness of the BuildSSA Algorithm
// ================================================================================================
//
// The BuildSSA algorithm transforms a non-SSA MachineIR graph into Static Single Assignment (SSA)
// form. In SSA form, every virtual register is defined by exactly one instruction or Φ-function,
// and every use of a register is dominated by its unique definition.
//
// References:
// - Static Single Assignment form: https://en.wikipedia.org/wiki/Static_single-assignment_form
// - Dominance and Dominance Frontiers: https://en.wikipedia.org/wiki/Dominator_(graph_theory)
// - Cytron et al., "Efficiently computing static single assignment form and the control dependence
//   graph", ACM TOPLAS 13(4), 1991.
//
// ------------------------------------------------------------------------------------------------
// 1. Prerequisites and Graph Assumptions
// ------------------------------------------------------------------------------------------------
// The input MachineIR control-flow graph (CFG) G = (V, E, B_{entry}) consists of a set of basic
// blocks V = {B_0, B_1, ...}, directed edges E, and an entry basic block B_{entry}. It satisfies:
//
// A1. No use-def operands: No instruction in G contains an operand that simultaneously reads
//     and writes the same register (use_def registers). Every register operand is strictly
//     categorized as either an input (use) or an output (def).
//
// A2. Def-before-use dominance: Along any valid execution path P = (B_{entry} = B_0, B_1, ..., B_k)
//     in G from the entry block B_{entry} to any basic block B_k containing a use of register x,
//     there exists at least one definition of x preceding that use. There are no uninitialized
//     register uses.
//
// A3. Liveness markup correctness: For any path P from block A (defining register x) to block Z
//     (using register x) via intermediary blocks B, C, D, etc., the liveness analysis
//     (BuildLiveInsLiveOuts) has correctly marked:
//     - x ∈ live_out(A),
//     - x ∈ live_in(Z),
//     - x ∈ live_in(Y) ∩ live_out(Y) for all intermediary blocks Y ∈ {B, C, D, ...}.
//
// A4. Critical edge elimination: In G, every predecessor of any basic block with multiple incoming
//     edges (|in_edges| >= 2) has only a single outgoing edge (|out_edges| == 1). Basic blocks
//     with multiple incoming edges are called merge blocks. Therefore, for any merge block M and
//     predecessor P ∈ preds(M), all values flowing out of P flow exclusively into M. As an
//     additional requirement, live_out(P) and live_in(M) are index-aligned 1-to-1 in value so
//     that they can be interpreted as basic block arguments.
//
// ------------------------------------------------------------------------------------------------
// 2. Dominance, Dominance Frontiers, and Dominance-Driven SSA Construction
// ------------------------------------------------------------------------------------------------
// In classical SSA construction (Cytron et al.), placing Φ-functions for a variable defined across
// a set of basic blocks S requires computing the Dominance Frontier DF(X) for each block X, and
// inserting Φ-nodes at the Iterated Dominance Frontier IDF(S):
// - A block D dominates a block U (D dom U) if every path from B_{entry} to U passes through D.
// - An immediate dominator idom(U) is the unique block that strictly dominates U without
//   dominating any other strict dominator of U.
// - The Dominance Frontier DF(D) is the set of all basic blocks Y such that D dominates at least
//   one predecessor of Y, but does not strictly dominate Y itself. In other words, Y's predecessors
//   are the most distant blocks that D still dominates, and control flow from D converges at Y with
//   an independent path not dominated by D.
//
// Dominator tree algorithms (such as the Lengauer-Tarjan algorithm) discover dominance frontiers
// by tracing control flow paths to find where independent paths converge. BuildSSA applies this
// path-convergence logic on a per-register basis dynamically without precomputing a global
// dominator tree:
// - Instead of a static IDF(S) precomputation, BuildSSA propagates definitions forward along CFG
//   edges (PropagateRedefineLocally and PropagateRedefineInBasicBlocks).
// - When forward propagation reaches a basic block with a single predecessor (|in_edges| == 1),
//   the reaching definition strictly dominates the block along that path, so renaming proceeds
//   linearly.
// - When forward propagation reaches a basic block with multiple predecessors (|in_edges| >= 2),
//   that block is a convergence point—a candidate Dominance Frontier node. BuildSSA evaluates
//   predecessor edges to determine whether conflicting reaching definitions (meaning distinct
//   virtual register definitions of the same original variable arriving along different
//   predecessor paths) converge at this node.
//
// ------------------------------------------------------------------------------------------------
// 3. Step-by-Step Correctness of the SSA Construction Algorithm
// ------------------------------------------------------------------------------------------------
//
// Step 1 - Trivial Single-Definition Exclusion:
// If an original virtual register x is defined in at most one basic block (defined_registers[x] <= 1),
// then by Assumption A2, that single definition dominates all uses of x. Because no secondary
// definitions exist to create conflicting reaching values at convergence points, no Φ-nodes or
// renamings are needed for x. Excluding x preserves data-flow correctness.
//
// Step 2 - Local and Linear Propagation (Pseudo-SSA Form):
// For any register x defined in multiple blocks (defined_registers[x] >= 2), Step 2 replaces each
// definition with a new virtual register and propagates it forward:
// 1. Unique definitions: Each definition instruction d of original register x is assigned a fresh,
//    globally unique virtual register x_d (`to = AllocVReg()`), guaranteeing that each new virtual
//    register is written by at most one "real" instruction.
// 2. Local shadowing: PropagateRedefineLocally walks forward instruction by instruction in block B,
//    renaming uses of x to x_d until another definition of x is encountered (which shadows x_d).
//    Propagation of x_d along this path correctly terminates at the shadow definition.
// 3. Single-predecessor edge propagation: If x_d reaches the end of block B, it is recorded in
//    live_out(B). For each successor S with a single predecessor (|in_edges| == 1), B is the sole
//    entry to S; hence B dom S, so x_d is recorded in live_in(S) and recursively propagated
//    throughout S.
// 4. Merge block propagation and candidate recording: For each merge successor M (|in_edges| >= 2),
//    M is a candidate convergence point. Candidate merge jobs are queued in `merge_point_jobs`.
//    Forward propagation across M proceeds when all predecessors carry matching values.
//    In cases where different registers reach M from different predecessors, one of the reaching
//    registers continues through M's live_in. This acts as a preliminary Φ-function that selects
//    one reaching register, but because that register was already defined in a "real" instruction,
//    this preliminary Φ-function effectively *redefines* an already-defined register.
// Result: Step 2 establishes "Pseudo-SSA" form: all virtual registers currently in the graph are
// defined in exactly one "real" instruction, but some registers may be redefined by preliminary
// Φ-functions at merge points (where `live_in_reg_classes` is initially `nullptr`).
//
// Step 3 - Iterative Convergence Resolution and Φ-Node Placement:
// Step 3 concentrates on eliminating illegal register redefinitions at merge points. It relies on
// the property that all registers in the graph at this point were defined by real instructions
// (none yet defined by true Φ-functions, only redefined):
// 1. Live-in register classes as Φ markers: Step 3 uses `live_in_reg_classes` as a marker. A value
//    of `nullptr` indicates a preliminary Φ-function that merely forwards/redefines an existing
//    register. When a true Φ-definition is created, its register class is stored in
//    `live_in_reg_classes`.
// 2. Convergence check: For each candidate merge job (block M, argument index i), Step 3 compares
//    the reaching values across all incoming edges P ∈ preds(M):
//    - If all predecessors pass the identical virtual register value, no new Φ-definition is
//      needed; the value cleanly flows through live_in(M)[i].
//    - If predecessors pass conflicting values, M is a true convergence point where distinct
//      reaching definitions meet (M ∈ DF). An illegal redefinition exists at slot i and must be
//      converted into a true Φ-definition.
// 3. Φ-node instantiation: A fresh virtual register `phi_dst = AllocVReg()` is placed in
//    live_in(M)[i] (converting the redefinition into a proper definition) and its register class is
//    recorded in `live_in_reg_classes(M)[i]`. PropagateRedefineInBasicBlocks propagates `phi_dst`
//    to all downstream uses and subsequent merge points.
// 4. Iterative re-examination and correctness: Any basic block whose `live_in` changes during
//    propagation has its downstream merge points re-queued in `merge_point_jobs`. This guarantees
//    correctness: registers that were previously identical at a merge block may diverge after
//    renaming and will be re-evaluated.
// 5. Register class monotonicity and reuse: If M already has a true Φ-function (`already_phi`),
//    its existing virtual register `prev_phi_dst` is preserved and reused; only the wider register
//    class is propagated via `PropagateRegClass`. Because register class promotions form a finite
//    monotonic lattice, each Φ-function can change its class at most a finite number of times,
//    guaranteeing termination.
//
// ------------------------------------------------------------------------------------------------
// 4. Properties and Trade-offs
// ------------------------------------------------------------------------------------------------
// - Correctness and Reduced Φ-functions: Re-examining all merge points affected by renames
//   guarantees that all conflicting definitions are resolved into valid SSA form. Reusing registers
//   when predecessors do not diverge significantly reduces the number of generated Φ-functions.
// - Non-Minimality: Once a Φ-function is instantiated as a register-defining node, it is not
//   removed even if subsequent renames make all its incoming predecessor values equal. Thus, the
//   algorithm produces valid SSA with a reduced, but potentially non-minimal, set of Φ-functions.
// - Termination: The number of virtual registers and basic blocks is finite, and register class
//   promotions strictly ascend a finite lattice, guaranteeing that the `merge_point_jobs` worklist
//   terminates in finite time.
void BuildSSA(MachineIR* machine_ir) {
  // Pass 1: Count how many basic blocks define each virtual register (skipping kFLAGS).
  // If a register is defined in at most one basic block (defined_registers <= 1), it already
  // satisfies global SSA without needing any renaming or basic block arguments.
  ArenaVector<size_t> defined_registers(machine_ir->NumVReg(), 0, machine_ir->arena());
  for (auto* bb : machine_ir->bb_list()) {
    for (auto* insn : bb->insn_list()) {
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        if (!IsSSADef(insn, reg_idx)) {
          continue;
        }
        CHECK(!insn->RegKindAt(reg_idx).IsInput());
        auto reg = insn->RegAt(reg_idx);
        CHECK(reg.IsVReg());
        int vreg_idx = reg.GetVRegIndex();
        ++defined_registers.at(vreg_idx);
      }
    }
  }

  ArenaVector<ProcessMergePointJob> merge_point_jobs(machine_ir->arena());
  // Only used in PropagateRedefine to reuse allocations.
  ArenaVector<MachineBasicBlock*> preallocated_bb_vector(machine_ir->arena());

  // Step 2: process defines for original register and propagate them. Remember merge points.
  // Note that Step 2 doesn't set reg_classes (create Phis) yet; it only schedules them in merge
  // jobs so that Step 3 can set them later.
  // On merge points we propagate one of the renamed vregs from predecessors, so that the
  // original vreg is completely removed from the IR.
  for (auto* bb : machine_ir->bb_list()) {
    for (auto insn_it = bb->insn_list().begin(); insn_it != bb->insn_list().end(); ++insn_it) {
      auto* insn = *insn_it;
      for (int reg_idx = 0; reg_idx < insn->NumRegOperands(); ++reg_idx) {
        if (!IsSSADef(insn, reg_idx)) {
          continue;
        }
        auto reg = insn->RegAt(reg_idx);
        auto* reg_class = insn->RegKindAt(reg_idx).RegClass();
        int vreg_idx = reg.GetVRegIndex();
        if (defined_registers.at(vreg_idx) <= 1) {
          continue;
        }
        auto to = machine_ir->AllocVReg();
        insn->SetRegAt(reg_idx, to);
        PropagateRedefineInBasicBlocks(
            bb, std::next(insn_it), reg_class, reg, to, &merge_point_jobs, &preallocated_bb_vector);
      }
    }
  }

  // Step 3. Handle merge points.
  // We iteratively process candidate merge points where conflicting definitions might meet.
  // For each merge point, we check if predecessors actually pass different live-out values:
  // - If all predecessors match, no Phi function is needed.
  // - If predecessors differ, we check if a Phi with the required register class is already
  //   installed in `live_in_reg_classes()`. If it is (or if a wider class is already installed),
  //   no new Phi is needed. Otherwise, we install/promote the register class, allocate a new
  //   virtual register `phi_dst`, and propagate it downstream.
  while (!merge_point_jobs.empty()) {
    auto job = merge_point_jobs.back();
    merge_point_jobs.pop_back();
    // Because critical edges are eliminated, any predecessor of a merge block
    // has only one successor (the merge block itself). Therefore, the predecessor's
    // live_out is identical to the merge block's live_in, and their indices are aligned.
    bool has_different = false;
    for (auto& edge : job.bb->in_edges()) {
      if (edge->src()->live_out().at(job.index) != job.bb->live_in().at(job.index)) {
        has_different = true;
        break;
      }
    }
    if (has_different) {
      bool already_phi = job.index < job.bb->live_in_reg_classes().size() &&
                         job.bb->live_in_reg_classes().at(job.index);
      if (UpdateLiveInRegClassAndReturnIfChanged(job.bb, job.index, job.reg_class)) {
        // Setting the register class in live_in_reg_classes for the first time effectively creates
        // and instantiates the Phi function at this basic block argument position.
        auto prev_phi_dst = job.bb->live_in().at(job.index);
        if (already_phi) {
          PropagateRegClass(
              job.bb, job.reg_class, prev_phi_dst, &merge_point_jobs, &preallocated_bb_vector);
        } else {
          auto phi_dst = machine_ir->AllocVReg();
          job.bb->live_in().at(job.index) = phi_dst;
          PropagateRedefineInBasicBlocks(job.bb,
                                         job.bb->insn_list().begin(),
                                         job.bb->live_in_reg_classes().at(job.index),
                                         prev_phi_dst,
                                         phi_dst,
                                         &merge_point_jobs,
                                         &preallocated_bb_vector);
        }
      }
    }
  }
}

// Converts SSA form with block arguments into directly emittable non-SSA form.
// For every basic block with a single outgoing edge, whenever live_out and successor live_in
// specify different registers, we insert a Copy in the predecessor block right before the branch.
void ConvertSSAToNonSSA(MachineIR* machine_ir) {
  for (auto* bb : machine_ir->bb_list()) {
    // Because critical edges were eliminated, basic blocks with multiple outgoing edges (splits)
    // only jump to single-predecessor blocks where live_out and live_in already match.
    if (bb->out_edges().size() != 1) {
      continue;
    }
    for (auto* edge : bb->out_edges()) {
      auto* succ_bb = edge->dst();
      auto& live_out = bb->live_out();
      const auto& live_in = succ_bb->live_in();
      const auto& reg_classes = succ_bb->live_in_reg_classes();

      CHECK_EQ(live_out.size(), live_in.size());

      for (size_t i = 0; i < live_out.size(); ++i) {
        MachineReg pred_vreg = live_out.at(i);
        MachineReg succ_vreg = live_in.at(i);
        CHECK(pred_vreg.IsVReg());
        if (succ_vreg != pred_vreg) {
          CHECK(succ_bb->IsLiveInPhi(i));
          const MachineRegClass* reg_class = reg_classes.at(i);
          CHECK_NE(reg_class, &x86_64::kFLAGS);

          Copy* copy = machine_ir->NewInsn<Copy>(succ_vreg, pred_vreg, reg_class);
          CHECK(!bb->insn_list().empty());
          CHECK_EQ(bb->insn_list().back()->opcode(), Branch::kOpcode);
          bb->insn_list().insert(--bb->insn_list().end(), copy);
          live_out.at(i) = succ_vreg;
        }
      }
    }
  }
}
void LowerSSAInstructions(MachineIR* machine_ir) {
  if (!IsConfigFlagSet(kOptimizedInterRegionABI)) {
    if (CheckSSA(machine_ir, IsConfigFlagSet(kUseGlobalSSA)) != kSSACheckSuccess) {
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
  if (IsConfigFlagSet(kUseGlobalSSA)) {
    ConvertSSAToNonSSA(machine_ir);
  }
}

}  // namespace berberis::x86_64
