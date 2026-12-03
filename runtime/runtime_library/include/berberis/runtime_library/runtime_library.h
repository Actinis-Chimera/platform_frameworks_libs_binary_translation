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

#ifndef BERBERIS_RUNTIME_LIBRARY_RUNTIME_LIBRARY_H_
#define BERBERIS_RUNTIME_LIBRARY_RUNTIME_LIBRARY_H_

#include "berberis/guest_state/guest_addr.h"
#include "berberis/guest_state/guest_state_opaque.h"

namespace berberis {

extern "C" __attribute__((__visibility__("hidden"))) void berberis_HandleNoExec(ThreadState* state);

void InvalidateGuestRange(GuestAddr start, GuestAddr end);

// Don't pull in the dependency on guest_abi to runtime_primitives, since GuestArgumentBuffer is
// used strictly in opaque manner here.
struct GuestArgumentBuffer;

void RunMain(GuestAddr entry_point,
             size_t argc,
             const char* argv[],
             char* envp[],
             GuestAddr linker_base_addr,
             GuestAddr main_executable_entry_point,
             GuestAddr phdr_table,
             size_t phdr_count,
             GuestAddr vdso_base_addr);

void RunGuestCall(GuestAddr pc, GuestArgumentBuffer* buf);

// region digitalis
// Optional hook invoked by berberis_HandleNoExec before it raises SIGSEGV. A
// higher layer that can resolve guest symbols may register a handler which
// services the fault — e.g. redirecting a guest call that landed in a host
// system library (because a hardened library resolved a host symbol from
// /proc/self/maps and called it directly, bypassing the loader) to the guest's
// own translatable counterpart of that library — and return true to resume the
// guest. Returning false, or registering no hook, delivers the default SIGSEGV.
using HandleNoExecHook = bool (*)(ThreadState* state);
void SetHandleNoExecHook(HandleNoExecHook hook);
// endregion
}  // namespace berberis

#endif  // BERBERIS_RUNTIME_LIBRARY_RUNTIME_LIBRARY_H_
