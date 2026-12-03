/*
 * Copyright (C) 2021 The Android Open Source Project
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

#include "berberis/backend/x86_64/code_gen.h"

#include "berberis/assembler/machine_code.h"
#include "berberis/backend/code_emitter.h"
#include "berberis/backend/common/machine_ir_opt.h"
#include "berberis/backend/common/reg_alloc.h"
#include "berberis/backend/x86_64/insn_folding.h"
#include "berberis/backend/x86_64/loop_guest_context_optimizer.h"
#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/machine_ir_analysis.h"
#include "berberis/backend/x86_64/machine_ir_check.h"
#include "berberis/backend/x86_64/machine_ir_opt.h"
#include "berberis/backend/x86_64/merge_basic_blocks.h"
#include "berberis/backend/x86_64/read_flags_optimizer.h"
// region digitalis
#include "berberis/backend/x86_64/place_blocks_before_branch_targets.h"
#include "berberis/backend/x86_64/remove_nop_reg_moves.h"
#include "berberis/backend/x86_64/use_lea_for_copied_adds.h"
#include "berberis/backend/x86_64/use_vex_three_operand_forms.h"
// endregion
#include "berberis/backend/x86_64/rename_copy_uses.h"
#include "berberis/backend/x86_64/rename_vregs.h"
#include "berberis/backend/x86_64/scalar_guest_context_optimizer.h"
#include "berberis/backend/x86_64/ssa.h"
#include "berberis/base/checks.h"
#include "berberis/base/config_globals.h"
#include "berberis/base/tracing.h"
// region digitalis
#include "berberis/runtime_primitives/platform.h"
// endregion

namespace berberis::x86_64 {

void GenCode(MachineIR* machine_ir, MachineCode* machine_code, const GenCodeParams& params) {
  // region digitalis
  // MachineIR validation costs a full IR walk per translation; production
  // images opt out via ro.berberis.flags=disable-ir-check, while host tests
  // (no flags configured) always validate.
  if (!IsConfigFlagSet(kDisableIrCheck)) {
    // endregion
    CHECK_EQ(CheckMachineIR(*machine_ir), kMachineIRCheckSuccess);
    // region digitalis
  }
  // endregion
  if (IsConfigFlagSet(kVerboseTranslation) || IsConfigFlagSet(kPrintIRs)) {
    TRACE("MachineIR before optimizations {\n");
    TRACE("%s", machine_ir->GetDebugString().c_str());
    TRACE("}\n\n");
  }

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    // Must be called before any IR passes which introduce bb live_in's and live_out's
    MergeBasicBlocks(machine_ir);
  }

  // Required unconditionally by RenameVRegs.
  RemoveCriticalEdges(machine_ir);

  // In non-global SSA mode, validate local SSA invariants before optimization passes.
  // Note: Optimized inter-region ABI does not comply with local SSA invariants (due to entry block
  // register pre-allocations), so local CheckSSA is skipped.
  // In global SSA mode, local CheckSSA is not run here because the full CheckSSA is performed after
  // BuildSSA below.
  // region digitalis
  // CheckSSA requires the frontend to have left no use_def operand in the IR.
  // The ARM64 frontend does leave them (~2900 emissions write a register in
  // place), and every pass after lowering handles use_def operands. Skip the
  // check for frontends that emit non-SSA IR and keep it for upstream guests.
#if !defined(BERBERIS_GUEST_FRONTEND_EMITS_NON_SSA)
  // endregion
  if (!IsConfigFlagSet(kOptimizedInterRegionABI) && !IsConfigFlagSet(kUseGlobalSSA)) {
    if (CheckSSA(machine_ir, false) != kSSACheckSuccess) {
      FATAL("Incorrect IR:\n%s", machine_ir->GetDebugString().c_str());
    }
  }
  // region digitalis
#endif
  // endregion

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    MoveColdBlocksToEnd(machine_ir);
    // RemoveLoopGuestContextAccesses breaks SSA (both locally and globally) by hoisting/sinking
    // guest context accesses across block boundaries without updating SSA phi functions or
    // maintaining dominance invariants. Therefore, it must run before BuildSSA. Furthermore, it
    // only manipulates instructions without use_def operands (such as 2-operand mov instructions)
    // which are natively SSA-compliant (kSSAMode == false) and have no virtual SSA siblings, so it
    // can safely run on unlowered IR before BuildSSA.
    RemoveLoopGuestContextAccesses(machine_ir);
    // region digitalis
    // Values the local pass cannot carry past the end of a recovery split.
    ForwardGuestContextGetsAcrossRecoverySplits(machine_ir);
    // endregion digitalis
  }

  if (IsConfigFlagSet(kUseGlobalSSA)) {
    // Calculate initial liveness across basic blocks before renaming.
    BuildLiveInsLiveOuts(machine_ir);
    // Build global SSA form where Phi functions across block boundaries are implicitly
    // represented via basic block arguments (matching live_in and live_out vectors).
    BuildSSA(machine_ir);
    // Note: Optimized inter-region ABI is not currently used or tested together with kUseGlobalSSA.
    // TODO(b/232598137): Investigate combining kOptimizedInterRegionABI with kUseGlobalSSA.
    if (!IsConfigFlagSet(kOptimizedInterRegionABI)) {
      if (CheckSSA(machine_ir, true) != kSSACheckSuccess) {
        FATAL("Incorrect IR:\n%s", machine_ir->GetDebugString().c_str());
      }
    }
    if (IsConfigFlagSet(kVerboseTranslation)) {
      TRACE("MachineIR in SSA {\n");
      TRACE("%s", machine_ir->GetDebugString().c_str());
      TRACE("}\n\n");
    }
  } else {
    // Either BuildSSA (which runs BuildLiveInsLiveOuts) in global SSA mode or RenameVRegs in
    // non-SSA mode is required unconditionally for AllocRegs to operate correctly with accurate
    // basic block liveness information.
    // TODO(b/232598137): BuildLiveInsLiveOuts alone might be sufficient for AllocRegs without local
    // vregs renaming in RenameVRegs, but removing RenameVRegs requires performance evaluation.
    RenameVRegs(machine_ir);
  }

  LowerSSAInstructions(machine_ir);

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    RemoveLocalGuestContextAccesses(machine_ir);
    RemoveRedundantPut(machine_ir);
    FoldInsns(machine_ir);
    // Call this after all phases that create copy instructions.
    // region digitalis
    // Skipped for the ARM64 guest. This frontend's IR mixes forms: some
    // emissions go through the builder, which inserts copies of its own, while
    // most write their register in place and the frontend copies the guest
    // value itself before mutating it. Renaming over that IR breaks two
    // independent invariants of the pass, each an abort rather than bad code:
    //
    //   rename_copy_uses.cc: CHECK failed:
    //       rename_copy_uses_map->Get(mapped).IsInvalidReg()
    //   lifetime.h: CHECK failed: <reg> != <reg>
    //
    // Upstream's frontend emits one uniform SSA form and hits neither. The
    // cost here is an optimization, not correctness: the copies the pass would
    // have renamed away simply stay, so the code is bigger and a little
    // slower. Making the frontend emit one form is the real fix and is a
    // codegen change for the benchmark gate to drive.
#if !defined(BERBERIS_GUEST_FRONTEND_EMITS_NON_SSA)
    // endregion
    RenameCopyUses(machine_ir);
    // region digitalis
#endif
    // endregion
    RemoveDeadCode(machine_ir);
    OptimizeReadFlags(machine_ir);
    // region digitalis
    if (host_platform::kHasAVX) {
      UseVexThreeOperandForms(machine_ir);
    }
    UseLeaForCopiedAdds(machine_ir);
    // endregion
  }

  AllocRegs(machine_ir);

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    RemoveNopCopyAndMovq(machine_ir);
        // region digitalis
    RemoveNopRegMoves(machine_ir);
    // endregion
    x86_64::RemoveForwarderBlocks(machine_ir);
    // region digitalis
    PlaceBlocksBeforeBranchTargets(machine_ir);
    // endregion
  }

  // region digitalis
  if (!IsConfigFlagSet(kDisableIrCheck)) {
    // endregion
    CHECK_EQ(CheckMachineIR(*machine_ir), kMachineIRCheckSuccess);
    // region digitalis
  }
  // endregion

  if (IsConfigFlagSet(kVerboseTranslation) || IsConfigFlagSet(kPrintIRs)) {
    TRACE("MachineIR before emit {\n");
    TRACE("%s", machine_ir->GetDebugString().c_str());
    TRACE("}\n\n");
  }

  if (IsConfigFlagSet(kPrintIRsAsDot)) {
    TRACE("MachineIR before emit as Dot {\n");
    TRACE("%s", machine_ir->GetDebugStringAsDot().c_str());
    TRACE("}\n\n");
  }

  if (!params.skip_emit) {
    CodeEmitter emitter(
        machine_code, machine_ir->FrameSize(), machine_ir->NumBasicBlocks(), machine_ir->arena());
    bool region_contains_calls = machine_ir->Emit(&emitter);
    if (region_contains_calls) {
      machine_ir->set_contains_calls();
    }
    emitter.Finalize();
  }
}

}  // namespace berberis::x86_64
