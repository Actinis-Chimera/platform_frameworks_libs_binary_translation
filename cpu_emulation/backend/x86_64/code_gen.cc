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
#include "berberis/backend/x86_64/rename_copy_uses.h"
#include "berberis/backend/x86_64/rename_vregs.h"
#include "berberis/backend/x86_64/scalar_guest_context_optimizer.h"
#include "berberis/backend/x86_64/ssa.h"
#include "berberis/base/checks.h"
#include "berberis/base/config_globals.h"
#include "berberis/base/tracing.h"

namespace berberis::x86_64 {

void GenCode(MachineIR* machine_ir, MachineCode* machine_code, const GenCodeParams& params) {
  CHECK_EQ(CheckMachineIR(*machine_ir), kMachineIRCheckSuccess);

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
  if (!IsConfigFlagSet(kOptimizedInterRegionABI) && !IsConfigFlagSet(kUseGlobalSSA)) {
    if (CheckSSA(machine_ir, false) != kSSACheckSuccess) {
      FATAL("Incorrect IR:\n%s", machine_ir->GetDebugString().c_str());
    }
  }

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    MoveColdBlocksToEnd(machine_ir);
    // RemoveLoopGuestContextAccesses breaks SSA (both locally and globally) by hoisting/sinking
    // guest context accesses across block boundaries without updating SSA phi functions or
    // maintaining dominance invariants. Therefore, it must run before BuildSSA. Furthermore, it
    // only manipulates instructions without use_def operands (such as 2-operand mov instructions)
    // which are natively SSA-compliant (kSSAMode == false) and have no virtual SSA siblings, so it
    // can safely run on unlowered IR before BuildSSA.
    RemoveLoopGuestContextAccesses(machine_ir);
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
    RenameCopyUses(machine_ir);
    RemoveDeadCode(machine_ir);
    OptimizeReadFlags(machine_ir);
  }

  AllocRegs(machine_ir);

  if (!IsConfigFlagSet(kDisableHeavyOptimizations)) {
    RemoveNopCopyAndMovq(machine_ir);
    x86_64::RemoveForwarderBlocks(machine_ir);
  }

  CHECK_EQ(CheckMachineIR(*machine_ir), kMachineIRCheckSuccess);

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
