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

#ifndef BERBERIS_KERNEL_API_SCOPED_ENTER_TRANSLATION_RUNTIME_H_
#define BERBERIS_KERNEL_API_SCOPED_ENTER_TRANSLATION_RUNTIME_H_

#include "berberis/guest_os_primitives/guest_thread.h"
#include "berberis/guest_os_primitives/guest_thread_manager.h"
#include "berberis/guest_os_primitives/scoped_pending_signals.h"

namespace berberis {

// RAII helper to transition from kernel syscall emulation into the translation runtime.
//
// Guest pending signals are enabled during translator execution and generated code execution,
// preventing guest handlers from running while executing non-reentrant code.
// Pending signals are temporarily disabled when jumping into host syscalls (which might
// block and never return to run the guest handler).
//
// When an emulated syscall executes non-reentrant translation runtime primitives
// (such as rt_sigaction, sigaltstack, mmap, munmap, mprotect, mremap, clone, clone3, fork,
// cacheflush), we must re-enable guest pending signals. This ensures arriving signals are
// queued rather than immediately and synchronously dispatched by HandleHostSignal while
// runtime locks (e.g. GetSignalActionsGuardMutex or TranslationCache::mutex_) are held,
// preventing deadlocks if the signal handler makes re-entrant calls.
class ScopedEnterTranslationRuntime {
 public:
  explicit ScopedEnterTranslationRuntime(GuestThread* thread = GetCurrentGuestThread())
      : scoped_pending_signals_enabler_(thread) {}

  ScopedEnterTranslationRuntime(const ScopedEnterTranslationRuntime&) = delete;
  ScopedEnterTranslationRuntime& operator=(const ScopedEnterTranslationRuntime&) = delete;

 private:
  ScopedPendingSignalsEnabler scoped_pending_signals_enabler_;
};

}  // namespace berberis

#endif  // BERBERIS_KERNEL_API_SCOPED_ENTER_TRANSLATION_RUNTIME_H_
