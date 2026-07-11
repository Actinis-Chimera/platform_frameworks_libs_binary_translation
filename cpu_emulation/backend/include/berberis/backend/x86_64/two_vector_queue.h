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

#ifndef BERBERIS_BACKEND_X86_64_TWO_VECTOR_QUEUE_H_
#define BERBERIS_BACKEND_X86_64_TWO_VECTOR_QUEUE_H_

#include <algorithm>
#include <cstddef>
#include <utility>

#include "berberis/base/arena_alloc.h"
#include "berberis/base/arena_vector.h"

namespace berberis::x86_64 {

// Arena-friendly FIFO queue backed by two vectors (in_stack_ and out_stack_).
// This provides amortized O(1) push and pop operations without element shifting or dynamic
// heap reallocations during iterative SSA propagation.
template <typename Type>
class TwoVectorQueue {
 public:
  TwoVectorQueue(Arena* arena) : in_stack_(arena), out_stack_(arena) {}
  TwoVectorQueue(size_t size, Arena* arena) : in_stack_(arena), out_stack_(arena) {
    in_stack_.reserve(size);
    out_stack_.reserve(size);
  }

  void Push(const Type& val) { in_stack_.push_back(val); }
  void Push(Type&& val) { in_stack_.push_back(std::move(val)); }

  void Pop() {
    FillOutStack();
    if (!out_stack_.empty()) out_stack_.pop_back();
  }

  Type& Front() {
    FillOutStack();
    return out_stack_.back();
  }

  const Type& Front() const {
    FillOutStack();
    return out_stack_.back();
  }

  bool Empty() const { return in_stack_.empty() && out_stack_.empty(); }
  size_t Size() const { return in_stack_.size() + out_stack_.size(); }

  // Returns the reserved capacity of the internal stacks for verification in unit tests.
  size_t ReservationSizeForTesting() const {
    return std::min(in_stack_.capacity(), out_stack_.capacity());
  }

 private:
  // Both vectors are marked mutable so that Front() const can lazily transfer
  // elements from in_stack_ to out_stack_. This internal mutability is used
  // strictly by Front() const to maintain O(1) amortized access without affecting
  // logical queue contents.
  mutable ArenaVector<Type> in_stack_;
  mutable ArenaVector<Type> out_stack_;

  void FillOutStack() const {
    if (out_stack_.empty()) {
      while (!in_stack_.empty()) {
        out_stack_.push_back(std::move(in_stack_.back()));
        in_stack_.pop_back();
      }
    }
  }
};

}  // namespace berberis::x86_64

#endif  // BERBERIS_BACKEND_X86_64_TWO_VECTOR_QUEUE_H_
