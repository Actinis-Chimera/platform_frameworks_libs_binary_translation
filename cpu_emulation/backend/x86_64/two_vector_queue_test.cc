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

#include "gtest/gtest.h"

#include "berberis/backend/x86_64/two_vector_queue.h"

#include <memory>
#include <utility>

#include "berberis/base/arena_alloc.h"

namespace berberis::x86_64 {

namespace {

TEST(TwoVectorQueueTest, PushPopSingleElement) {
  Arena arena;
  TwoVectorQueue<int> queue(&arena);
  EXPECT_TRUE(queue.Empty());
  EXPECT_EQ(queue.Size(), 0U);

  queue.Push(42);
  EXPECT_FALSE(queue.Empty());
  EXPECT_EQ(queue.Size(), 1U);
  EXPECT_EQ(queue.Front(), 42);

  queue.Pop();
  EXPECT_TRUE(queue.Empty());
  EXPECT_EQ(queue.Size(), 0U);
}

TEST(TwoVectorQueueTest, FIFOOrderingMultipleElements) {
  Arena arena;
  TwoVectorQueue<int> queue(&arena);

  queue.Push(1);
  queue.Push(2);
  queue.Push(3);

  EXPECT_EQ(queue.Size(), 3U);
  EXPECT_EQ(queue.Front(), 1);
  queue.Pop();

  EXPECT_EQ(queue.Size(), 2U);
  EXPECT_EQ(queue.Front(), 2);

  queue.Push(4);
  EXPECT_EQ(queue.Size(), 3U);
  EXPECT_EQ(queue.Front(), 2);
  queue.Pop();

  EXPECT_EQ(queue.Size(), 2U);
  EXPECT_EQ(queue.Front(), 3);
  queue.Pop();

  EXPECT_EQ(queue.Size(), 1U);
  EXPECT_EQ(queue.Front(), 4);
  queue.Pop();

  EXPECT_TRUE(queue.Empty());
}

struct MoveOnly {
  MoveOnly(int v) : val(v) {}
  MoveOnly(const MoveOnly&) = delete;
  MoveOnly& operator=(const MoveOnly&) = delete;
  MoveOnly(MoveOnly&& other) noexcept : val(other.val) { other.val = -1; }
  MoveOnly& operator=(MoveOnly&& other) noexcept {
    val = other.val;
    other.val = -1;
    return *this;
  }
  int val;
};

TEST(TwoVectorQueueTest, MoveOnlyElement) {
  Arena arena;
  TwoVectorQueue<MoveOnly> queue(&arena);

  queue.Push(MoveOnly(100));
  queue.Push(MoveOnly(200));

  EXPECT_EQ(queue.Front().val, 100);
  queue.Pop();
  EXPECT_EQ(queue.Front().val, 200);
  queue.Pop();
  EXPECT_TRUE(queue.Empty());
}

TEST(TwoVectorQueueTest, PreallocatedReserve) {
  Arena arena;
  TwoVectorQueue<int> queue(16, &arena);
  EXPECT_TRUE(queue.Empty());
  EXPECT_GE(queue.ReservationSizeForTesting(), 16U);
  queue.Push(10);
  EXPECT_EQ(queue.Front(), 10);
  queue.Pop();
  EXPECT_TRUE(queue.Empty());
}

}  // namespace

}  // namespace berberis::x86_64
