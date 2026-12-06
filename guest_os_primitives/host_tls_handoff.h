// SPDX-FileCopyrightText: 2026 Actinis OÜ
// SPDX-License-Identifier: EUPL-1.2

#ifndef BERBERIS_GUEST_OS_PRIMITIVES_HOST_TLS_HANDOFF_H_
#define BERBERIS_GUEST_OS_PRIMITIVES_HOST_TLS_HANDOFF_H_

namespace berberis {

// The value TLS_SLOT_NATIVE_BRIDGE_GUEST_STATE must hold once a thread's
// GuestThread is destroyed. While the slot still points at the dying
// ThreadState storage, put back what the host kept there before the thread was
// attached (nullptr on a bionic host, the seeded bionic pthread record under
// kGlibcHostThreadIdHandoff), so a later attach on the same thread, or a glibc
// thread descriptor reused by a new thread, never reads freed guest state. A
// slot that already holds something else is left alone.
inline void* GuestStateSlotAfterDestroy(void* slot_value,
                                        const void* dying_state_storage,
                                        void* host_value) {
  return slot_value == dying_state_storage ? host_value : slot_value;
}

// The host bionic_tls a new guest thread shares. On a bionic host it is the
// host's TLS_SLOT_BIONIC_TLS. Under kGlibcHostThreadIdHandoff that slot is
// glibc's tcbhead_t.feature_1 (used by CET), so take bionic_tls from the bionic
// pthread record the host seeded in TLS_SLOT_NATIVE_BRIDGE_GUEST_STATE.
// HostThreadRecord is the host's pthread_internal_t.
template <typename HostThreadRecord>
void* HostBionicTlsForGuest(bool glibc_host_thread_id_handoff,
                            const void* host_thread_record,
                            void* host_bionic_tls_slot) {
  if (!glibc_host_thread_id_handoff) {
    return host_bionic_tls_slot;
  }
  if (host_thread_record == nullptr) {
    return nullptr;
  }
  return static_cast<const HostThreadRecord*>(host_thread_record)->bionic_tls;
}

}  // namespace berberis

#endif  // BERBERIS_GUEST_OS_PRIMITIVES_HOST_TLS_HANDOFF_H_
