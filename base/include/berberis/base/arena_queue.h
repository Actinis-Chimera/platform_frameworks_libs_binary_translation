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

#ifndef BERBERIS_BASE_ARENA_QUEUE_H_
#define BERBERIS_BASE_ARENA_QUEUE_H_

#include <queue>

#include "berberis/base/arena_deque.h"
#include "berberis/base/arena_list.h"

namespace berberis {

template <typename Type>
using ArenaQueueOnDeque = std::queue<Type, ArenaDeque<Type>>;

template <typename Type>
using ArenaQueueOnList = std::queue<Type, ArenaList<Type>>;

}  // namespace berberis

#endif  // BERBERIS_BASE_ARENA_QUEUE_H_
