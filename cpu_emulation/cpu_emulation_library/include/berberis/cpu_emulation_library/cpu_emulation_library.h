/*
 * Copyright (C) 2024 The Android Open Source Project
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

#ifndef BERBERIS_CPU_EMULATION_LIBRARY_CPU_EMULATION_LIBRARY_H_
#define BERBERIS_CPU_EMULATION_LIBRARY_CPU_EMULATION_LIBRARY_H_

#include "berberis/guest_state/guest_state_opaque.h"
#include "berberis/runtime_primitives/host_code.h"

namespace berberis {

extern "C" {

void berberis_RunGeneratedCode(ThreadState* state, HostCode code);
void berberis_entry_Interpret();
void berberis_entry_ExitGeneratedCode();
void berberis_entry_Stop();
void berberis_entry_NoExec();
void berberis_entry_HandleLiteCounterThresholdReached();
#if defined(__x86_64__)
void berberis_entry_PatchDirectJump();
#endif

// TODO(b/232598137): use status variable instead?
void berberis_entry_NotTranslated();
void berberis_entry_Translating();
void berberis_entry_Invalidating();
void berberis_entry_Wrapping();

static_assert(berberis_entry_NotTranslated != berberis_entry_Translating,
              "code to distinguish entry status got optimized");

}  // extern "C"

// These constants are initialized by InitHostEntries()
extern HostCodeAddr kEntryInterpret;
extern HostCodeAddr kEntryExitGeneratedCode;
extern HostCodeAddr kEntryStop;
extern HostCodeAddr kEntryNoExec;
extern HostCodeAddr kEntryNotTranslated;
extern HostCodeAddr kEntryTranslating;
extern HostCodeAddr kEntryInvalidating;
extern HostCodeAddr kEntryWrapping;
#if defined(__x86_64__)
extern HostCodeAddr kEntryPatchDirectJump;
#endif

void InitHostEntries();

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_LIBRARY_CPU_EMULATION_LIBRARY_H_
