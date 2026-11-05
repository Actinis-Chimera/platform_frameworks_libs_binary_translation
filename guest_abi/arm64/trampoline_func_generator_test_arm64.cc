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

#include "gtest/gtest.h"

#include <bit>
#include <cstddef>
#include <string>

#include "berberis/guest_abi/function_wrappers.h"
#include "berberis/guest_state/guest_state.h"
#include "berberis/runtime_primitives/host_function_wrapper_impl.h"

namespace berberis {

namespace {

constexpr size_t kLargeNumber{0x0007'ffff'fff0};
constexpr size_t kMask32Bit{0xffff'ffff};

static_assert((kLargeNumber & kMask32Bit) != kLargeNumber);

TEST(TrampolineFuncGenerator64, OutputIsTruncated) {
  struct Callee {
    static size_t foo() { return kLargeNumber; }
  };

  TrampolineFunc func = GetTrampolineFunc<int(void)>();

  ProcessState state{};

  func(std::bit_cast<void*>(&Callee::foo), &state);

  EXPECT_EQ(kLargeNumber & kMask32Bit, state.cpu.x[0]);
}

TEST(TrampolineFuncGenerator64, InputIsTruncated) {
  struct Callee {
    static void foo(size_t x) { EXPECT_EQ(kLargeNumber & kMask32Bit, x); }
  };

  TrampolineFunc func = GetTrampolineFunc<void(int)>();

  ProcessState state{};

  state.cpu.x[0] = kLargeNumber;

  EXPECT_NO_FATAL_FAILURE(func(std::bit_cast<void*>(&Callee::foo), &state));
}

// region digitalis
// The shape of a proxied `jboolean JNIEnv::ExceptionCheck(JNIEnv*)`: x0 carries the env
// pointer in and the result out. A host `false` must reach the guest as w0 == 0, or a
// caller that tests the whole register (rustc: `cbz w0`) sees a pending exception.
TEST(TrampolineFuncGenerator64, NarrowResultClearsIncomingArgument) {
  struct Callee {
    static unsigned char NoException(void*) { return 0; }
    static unsigned char Exception(void*) { return 1; }
  };

  TrampolineFunc func = GetTrampolineFunc<unsigned char(void*)>();

  ProcessState state{};

  state.cpu.x[0] = 0x0000'7755'228a'd050;
  func(std::bit_cast<void*>(&Callee::NoException), &state);
  EXPECT_EQ(0u, state.cpu.x[0]);

  state.cpu.x[0] = 0x0000'7755'228a'd050;
  func(std::bit_cast<void*>(&Callee::Exception), &state);
  EXPECT_EQ(1u, state.cpu.x[0]);
}

void* g_forwarded_pointer = nullptr;

// A guest may pass a small non-null value, such as a handle or a sentinel, in a
// pointer argument. The trampoline forwards it unchanged, and a default build logs
// nothing for it: the proxy-argument checks are a BERBERIS_PROXY_ARG_DIAGNOSTICS
// build's only (#956).
TEST(TrampolineFuncGenerator64, SmallPointerArgumentIsForwardedWithoutLogging) {
  struct Callee {
    static void Take(void* pointer) { g_forwarded_pointer = pointer; }
  };

  TrampolineFunc func = GetTrampolineFunc<void(void*)>();

  ProcessState state{};
  state.cpu.x[0] = 0x1;

  testing::internal::CaptureStderr();
  func(std::bit_cast<void*>(&Callee::Take), &state);
  std::string logged = testing::internal::GetCapturedStderr();

  EXPECT_EQ(reinterpret_cast<void*>(0x1), g_forwarded_pointer);
#if defined(BERBERIS_PROXY_ARG_DIAGNOSTICS)
  EXPECT_NE(std::string::npos, logged.find("BAD proxy PRE-EXTRACT"));
#else
  EXPECT_EQ("", logged);
#endif
}
// endregion

}  // namespace

}  // namespace berberis
