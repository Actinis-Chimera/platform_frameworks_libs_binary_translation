/*
 * Copyright (C) 2016 The Android Open Source Project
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

#include <pthread.h>

// region digitalis
#include "berberis/base/gettid.h"
#include "berberis/guest_os_primitives/guest_thread.h"
#include "berberis/guest_os_primitives/guest_thread_manager.h"
#include "guest_thread_map.h"
#include "host_tls_handoff.h"
// endregion

namespace {

// Test that host pthread_exit runs destructors of local objects.
// This should happen at pthread_cleanup (before pthread_specific destructors).

int g_count = 0;

struct ScopedCount {
  ScopedCount() { ++g_count; }
  ~ScopedCount() { --g_count; }
};

void RunPthreadExit() {
  ASSERT_EQ(1, g_count);
  pthread_exit(nullptr);
  FAIL();
}

void* ThreadFunc(void* /* arg */) {
  ScopedCount c;
  RunPthreadExit();  // does not return
  return nullptr;
}

TEST(GuestThreadTest, PthreadExitRunsLocalDtors) {
  ASSERT_EQ(0, g_count);
  pthread_t thread;
  ASSERT_EQ(0, pthread_create(&thread, nullptr, ThreadFunc, nullptr));
  ASSERT_EQ(0, pthread_join(thread, nullptr));
  // TODO(b/27860783): it turned out that on bionic pthread_exit doesn't run
  // destructors for local objects. If that gets fixed, change the code
  // accordingly (see other TODOs for this bug).
  // ASSERT_EQ(0, g_count);
  ASSERT_EQ(1, g_count);
}

}  // namespace

// region digitalis
namespace berberis {

namespace {

// A key created after the guest thread key gets its destructor run later in
// the same pthread destructor round. The guest thread must still be attached
// then, so the destructor can run guest code or read guest TLS. Part of
// Actinis-Drion/drion#2654.
struct LaterKeyDtorProbe {
  pid_t tid = 0;
  GuestThread* thread = nullptr;
  GuestThread* found_in_dtor = nullptr;
  bool dtor_ran = false;
};

pthread_key_t g_later_key;

void LaterKeyDtor(void* arg) {
  auto* probe = static_cast<LaterKeyDtorProbe*>(arg);
  probe->found_in_dtor = GuestThreadMap::GetInstance()->FindThread(GettidSyscall());
  probe->dtor_ran = true;
}

void* AttachAndSetLaterKey(void* arg) {
  auto* probe = static_cast<LaterKeyDtorProbe*>(arg);
  probe->thread = GetCurrentGuestThread();
  probe->tid = GettidSyscall();
  pthread_setspecific(g_later_key, probe);
  return nullptr;
}

TEST(GuestThreadManager, StaysAttachedForLaterKeyDestructors) {
  ASSERT_EQ(0, pthread_key_create(&g_later_key, LaterKeyDtor));
  LaterKeyDtorProbe probe;
  pthread_t thread;
  ASSERT_EQ(0, pthread_create(&thread, nullptr, AttachAndSetLaterKey, &probe));
  ASSERT_EQ(0, pthread_join(thread, nullptr));
  ASSERT_EQ(0, pthread_key_delete(g_later_key));

  ASSERT_NE(nullptr, probe.thread);
  ASSERT_TRUE(probe.dtor_ran);
  EXPECT_EQ(probe.thread, probe.found_in_dtor);
  // Deferring the detach must not leak the thread past its exit.
  EXPECT_EQ(nullptr, GuestThreadMap::GetInstance()->FindThread(probe.tid));
}

// Part of Actinis-Drion/drion#2654: Destroy hands the guest-state slot back.
TEST(HostTlsHandoff, RestoresHostValueWhileSlotHoldsDyingState) {
  int dying_state = 0;
  int host_record = 0;
  EXPECT_EQ(&host_record, GuestStateSlotAfterDestroy(&dying_state, &dying_state, &host_record));
  EXPECT_EQ(nullptr, GuestStateSlotAfterDestroy(&dying_state, &dying_state, nullptr));
}

TEST(HostTlsHandoff, LeavesSlotThatHoldsSomethingElse) {
  int dying_state = 0;
  int other = 0;
  int host_record = 0;
  EXPECT_EQ(&other, GuestStateSlotAfterDestroy(&other, &dying_state, &host_record));
  EXPECT_EQ(nullptr, GuestStateSlotAfterDestroy(nullptr, &dying_state, &host_record));
}

struct FakeHostThreadRecord {
  char before[0x300];
  void* bionic_tls;
};

TEST(HostTlsHandoff, BionicHostUsesItsBionicTlsSlot) {
  int slot = 0;
  FakeHostThreadRecord record{};
  record.bionic_tls = &record;
  EXPECT_EQ(&slot, HostBionicTlsForGuest<FakeHostThreadRecord>(false, &record, &slot));
  EXPECT_EQ(&slot, HostBionicTlsForGuest<FakeHostThreadRecord>(false, nullptr, &slot));
}

TEST(HostTlsHandoff, GlibcHandoffReadsBionicTlsFromSeededRecord) {
  int feature_1 = 0;
  int bionic_tls = 0;
  FakeHostThreadRecord record{};
  record.bionic_tls = &bionic_tls;
  EXPECT_EQ(&bionic_tls, HostBionicTlsForGuest<FakeHostThreadRecord>(true, &record, &feature_1));
  EXPECT_EQ(nullptr, HostBionicTlsForGuest<FakeHostThreadRecord>(true, nullptr, &feature_1));
}

}  // namespace

}  // namespace berberis
// endregion
