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

#include "berberis/translator/translator.h"

#include <bit>
#include <cstdint>
#include <cstring>

#include "berberis/base/bit_util.h"
#include "berberis/base/checks.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/runtime_primitives/host_code.h"
#include "berberis/runtime_primitives/translation_cache.h"

namespace berberis {

extern "C" __attribute__((used, __visibility__("hidden"))) void berberis_PatchDirectJump(
    ThreadState* state,
    void* patch_site_end) {
  TranslationCache* cache = TranslationCache::GetInstance();

  // TODO(b/505115225): In two-gear mode this may return lite-translated code, which we don't want
  // to link from heavy regions. We need to force heavy-translation here, and only patch jumps from
  // heavy regions. Right now we only test this with BERBERIS_MODE=heavy-optimize, so it's fine.
  TranslateRegionAtFirstGear(state->cpu.insn_addr);
  // Note that host code may change in other thread after TranslateRegion, so it may become one
  // of the entries below including kEntryNotTranslated again.
  // TODO(b/505115225): We need to coalesce source and target cache invalidation before reading the
  // target's address, so that it cannot be invalidated independently from the source while
  // we are patching.
  HostCode host_code = AsHostCode(cache->GetHostCodePtr(state->cpu.insn_addr)->load());

  // Do not patch jumps to transient or special entries.
  // Jumps to kEntryStop and kEntryExitGeneratedCode is fine to patch.
  // TODO(b/505115225): We probably should tell if the target is "patchable" from GuestCodeEntry
  // kind.
  if (host_code == AsHostCode(kEntryNotTranslated) || host_code == AsHostCode(kEntryTranslating) ||
      host_code == AsHostCode(kEntryInvalidating) || host_code == AsHostCode(kEntryWrapping)) {
    return;
  }

  // Return address points right after the call instruction in generated code.
  // The call instruction is 5 bytes: E8 <disp32>.
  uint8_t* patch_addr = static_cast<uint8_t*>(patch_site_end) - 5;

  // Patch "call berberis_entry_PatchDirectJump" with "jmp <host_code>".
  // JMP rel32 is E9 <disp32>.
  intptr_t disp = std::bit_cast<intptr_t>(host_code) - std::bit_cast<intptr_t>(patch_site_end);
  CHECK(IsInRange<int32_t>(disp));
  // TODO(b/505115225): This needs to be atomic. We'll either need to align the patch location when
  // generating call or use assembly CAS here to patch unaligned code.
  patch_addr[0] = 0xe9;
  memcpy(patch_addr + 1, &disp, 4);
}

}  // namespace berberis
