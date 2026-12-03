/*
 * Copyright (C) 2023 The Android Open Source Project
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

#ifndef BERBERIS_BACKEND_X86_64_SCALAR_GUEST_CONTEXT_OPTIMIZER_H_
#define BERBERIS_BACKEND_X86_64_SCALAR_GUEST_CONTEXT_OPTIMIZER_H_

#include <bitset>
#include <cstddef>
#include <optional>
#include <utility>
#include <variant>

#include "berberis/backend/x86_64/machine_ir.h"
#include "berberis/backend/x86_64/reg_lifetime.h"
#include "berberis/base/arena_vector.h"
#include "berberis/base/config_globals.h"

namespace berberis::x86_64 {

struct OptimizeLocalParams {
  size_t general_reg_limit = 12;
  size_t simd_reg_limit = 12;
};

struct PredecessorReg {};

using MappedValue = std::variant<MachineReg, uint64_t, PredecessorReg>;
// region digitalis
// Bytes of the CPU-state slot a guest-context access actually touches, and
// whether it goes through an SIMD register. mem_reg_map is keyed by offset
// alone, so a mapping is only interchangeable with an access of the same
// register class that touches no more bytes than the mapping recorded.
struct ContextAccess {
  size_t size;
  bool is_simd;
};
// endregion
struct MappedRegUsage {
  MappedValue value;
  std::optional<MachineInsnList::iterator> last_store;
  // region digitalis
  ContextAccess access;
  // endregion
};

using MemRegUsageMap = ArenaVector<std::optional<MappedRegUsage>>;

class ScalarGuestContextOptimizer {
 public:
  class OffsetPopulator {
   public:
    OffsetPopulator(ScalarGuestContextOptimizer& outer) : outer_ref_(outer) {}

    void AddOffsetIfNotIgnored(ArenaVector<std::pair<uint32_t, uint16_t>>& offsets,
                               uint32_t pos,
                               uint32_t disp);
    void Ignore(uint32_t disp) { ignored_.set(disp); }
    void PopulateOffsetsUsed(MachineBasicBlock* bb);

   private:
    ScalarGuestContextOptimizer& outer_ref_;
    std::bitset<sizeof(CPUState)> ignored_;
    size_t gen_regs_added_;
    size_t simd_regs_added_;
  };

  struct DispRegMapping {
    uint32_t disp;
    MappedValue value;
    // region digitalis
    // Carried across blocks so a mapping inherited from a predecessor keeps the
    // width it was recorded at; a zero-width mapping would never satisfy the
    // size check in ReplaceGetAndUpdateMap and would defeat global forwarding.
    ContextAccess access;
    // endregion
  };

  explicit ScalarGuestContextOptimizer(x86_64::MachineIR* machine_ir,
                                       const OptimizeLocalParams& params)
      : machine_ir_(machine_ir),
        context_map_(
            ContextMapping{MemRegUsageMap(sizeof(CPUState), std::nullopt, machine_ir->arena()),
                           RegLifetimeCounter(machine_ir)}),
        params_(params),
        global_mappings_(machine_ir->arena()),
        offsets_used_(machine_ir->arena()),
        offsets_reservation_(machine_ir->arena()) {
    params_.general_reg_limit =
        machine_ir_->abi() == MachineIR::ABI::kOptimizedEnabled
            ? (params_.general_reg_limit >= 6 ? params_.general_reg_limit - 6 : 0UL)
            : params_.general_reg_limit;
    offsets_reservation_.reserve(sizeof(CPUState));
    offsets_used_.resize(machine_ir->NumBasicBlocks(),
                         ArenaVector<std::pair<uint32_t, uint16_t>>(machine_ir->arena()));
    global_mappings_.resize(machine_ir->NumBasicBlocks(),
                            ArenaVector<DispRegMapping>(machine_ir->arena()));
  }

  // Removes entries from mem_reg_map with last use <= pos.
  void UnmapOlderThan(size_t pos, RegType reg_type_to_unmap);
  const ArenaVector<ArenaVector<DispRegMapping>>& GetGlobalMappingsForTesting() const {
    return global_mappings_;
  }
  const RegLifetimeCounter& GetLifetimeCounterForTesting() const {
    return context_map_.reg_counter;
  }
  const MemRegUsageMap& GetMemRegUsageMapForTesting() const { return context_map_.mem_reg_map; }
  const ArenaVector<ArenaVector<std::pair<uint32_t, uint16_t>>>& GetOffsetsUsedForTesting() const {
    return offsets_used_;
  }
  void PopulateOffsetsUsedForTesting(const MachineBasicBlockList& nonloop_nodes) {
    return PopulateOffsetsUsed(nonloop_nodes);
  }
  void RemoveLocalGuestContextAccesses();

 private:
  struct ContextMapping {
    MemRegUsageMap mem_reg_map;
    RegLifetimeCounter reg_counter;
  };

  MachineReg PropagatePredecessorReg(MachineBasicBlock* bb,
                                     uint32_t disp,
                                     const MachineRegClass* reg_class);
  bool EligibleForGlobalOpt(const MachineBasicBlockList& nonloop_nodes, MachineBasicBlock* bb);
  DispRegMapping* FindGlobalMappingWithOffset(MachineBasicBlock* bb, uint32_t offset);
  void InitMemRegMapFromPreds(MachineBasicBlock* bb);
  // Populate offsets_used_.
  void PopulateOffsetsUsed(const MachineBasicBlockList& nonloop_nodes);
  std::optional<MachineReg> ReplaceGetAndUpdateMap(MachineBasicBlock* bb,
                                                   const MachineInsnList::iterator insn_it);
  void ReplacePutAndUpdateMap(MachineBasicBlock* bb, const MachineInsnList::iterator insn_it);
  void PrepareGlobalMappingsForSuccessors(MachineBasicBlock* bb);
  // Updates register lifetimes and mem_reg_map when a register's lifetime is extended.
  void UpdateRegLastUse(MachineReg reg, size_t new_pos, uint32_t offset);
  // region digitalis
#if defined(NATIVE_BRIDGE_GUEST_ARCH_ARM64)
  // Drops every mapping whose register this instruction redefines.
  void InvalidateMappingsForDefs(const berberis::MachineInsn* insn);
#endif
  // endregion

  MachineIR* machine_ir_;
  ContextMapping context_map_;
  OptimizeLocalParams params_;
  // These are the mappings available for global context optimization. They
  // map from bb.id -> [DispRegMapping]
  ArenaVector<ArenaVector<DispRegMapping>> global_mappings_;
  // Mapping of bb.id() -> [offsets used by bb].
  static_assert(sizeof(CPUState) <= std::numeric_limits<uint16_t>::max());
  ArenaVector<ArenaVector<std::pair<uint32_t, uint16_t>>> offsets_used_;
  // Kept as member variable as optimization to prevent reallocations.
  ArenaVector<std::pair<uint32_t, uint16_t>> offsets_reservation_;
};

void RemoveLocalGuestContextAccesses(x86_64::MachineIR* machine_ir,
                                     const OptimizeLocalParams& params = OptimizeLocalParams());

// region digitalis
// Forwards guest-context reads along chains of basic blocks that a faulting
// guest memory access split (the access's block ends in a Branch to a
// continuation with no other predecessor, and its other successor is the
// recovery block). Stores are kept: the recovery block exits the region and
// reads the whole guest state. Runs before RenameVRegs, which connects the
// forwarded values across the splits.
void ForwardGuestContextGetsAcrossRecoverySplits(
    x86_64::MachineIR* machine_ir,
    const OptimizeLocalParams& params = OptimizeLocalParams());
// endregion digitalis

}  // namespace berberis::x86_64

#endif  // BERBERIS_BACKEND_X86_64_SCALAR_GUEST_CONTEXT_OPTIMIZER_H_
