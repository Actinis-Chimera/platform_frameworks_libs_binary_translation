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

#ifndef BERBERIS_CPU_EMULATION_VIXL_TESTS_STRING_LITERAL_PROCESSING_H_
#define BERBERIS_CPU_EMULATION_VIXL_TESTS_STRING_LITERAL_PROCESSING_H_

#include <algorithm>
#include <array>
#include <limits>
#include <tuple>
#include <vector>

#include "berberis/base/logging.h"
#include "berberis/base/string_literal.h"
#include "berberis/base/tuple_processing.h"

namespace berberis {

// Note: While these string literal utilities could potentially live in `berberis/base/`,
// they are currently placed here as they are designed primarily to support specialized
// parsing needs (e.g., in VIXL test generators). They can be moved to `base` if/when
// broader usage arises across the codebase.

template <StringLiteral... kLiterals>
constexpr StringLiteral<(std::size(kLiterals.value) + ... + 0) - sizeof...(kLiterals) + 1>
ConcatLiterals() {
  char result[(std::size(kLiterals.value) + ... + 0) - sizeof...(kLiterals) + 1];
  size_t pos = 0;
  ValuesToValues::ForEach(std::tuple{kLiterals...}, [&result, &pos](auto&& literal) {
    std::copy_n(&literal.value[0], std::size(literal.value) - 1, std::begin(result) + pos);
    pos += std::size(literal.value) - 1;
  });
  result[std::size(result) - 1] = '\0';
  return result;
}

template <StringLiteral... kLiterals>
constexpr StringLiteral<sizeof...(kLiterals) == 0 ? 1 : (std::size(kLiterals.value) + ... + 0)>
JoinLiterals(char ch) {
  if constexpr (sizeof...(kLiterals) == 0) {
    return StringLiteral{""};
  } else {
    char result[(std::size(kLiterals.value) + ...)];
    size_t pos = 0;
    ValuesToValues::ForEach(std::tuple{kLiterals...}, [&result, &pos, ch](auto&& literal) {
      std::copy_n(&literal.value[0], std::size(literal.value) - 1, std::begin(result) + pos);
      pos += std::size(literal.value);
      result[pos - 1] = ch;
    });
    result[std::size(result) - 1] = '\0';
    return result;
  }
}

// Helper to extract a substring from a StringLiteral as a new StringLiteral.
template <StringLiteral kString, size_t kStart, size_t kLen = std::size(kString.value) - kStart - 1>
constexpr StringLiteral<kLen + 1> SubLiteral() {
  char result[kLen + 1];
  std::copy_n(&kString[kStart], kLen, std::begin(result));
  result[kLen] = '\0';
  return result;
}

// Splits a compile-time StringLiteral into an array of StringLiterals based on
// a predicate lambda. It uses Berberis's `tuple_processing` library to
// perform this parsing entirely at compile time.
template <StringLiteral kLiteral, size_t kRequestedMaxSegments = std::numeric_limits<size_t>::max()>
constexpr auto SplitLiteral(auto&& lambda) {
  using kMetaLiteral = ValuesToTypes::MetaValues<kLiteral.value>;
  static constexpr auto kHandleChar = [](auto&& lambda, auto MetaCh, std::vector<char>& brackets) {
    constexpr char kCh = MetaCh;
    if constexpr (kCh == '(') {
      brackets.push_back(')');
    } else if constexpr (kCh == '[') {
      brackets.push_back(']');
    } else if constexpr (kCh == '{') {
      brackets.push_back('}');
    }
    if (kCh == ')' || kCh == ']' || kCh == '}') {
      CHECK_EQ(brackets.back(), kCh);
      brackets.pop_back();
    }
    return kCh == '\0' || (brackets.empty() && lambda(kCh));
  };
  constexpr size_t kNumSegments = TypesToValues::ProduceWithTemporary<kMetaLiteral>(
      size_t /* counter = */ {0},
      std::pair<bool, std::vector<char>>{/* previous_is_separator = */ true, /* brackets = */ {}},
      [&lambda]<typename MetaCh>(size_t& counter, std::pair<bool, std::vector<char>>& temporary) {
        auto& [previous_is_separator, brackets] = temporary;
        bool is_separator = kHandleChar(lambda, MetaCh{}, brackets);
        if (previous_is_separator && !is_separator && counter < kRequestedMaxSegments) {
          counter++;
        }
        previous_is_separator = is_separator;
      });
  constexpr std::array<std::pair<size_t, size_t>, kNumSegments> kBoundaries =
      TypesToValues::ProduceWithTemporary<kMetaLiteral>(
          std::array<std::pair<size_t, size_t>, kNumSegments> /* result = */ {},
          std::tuple<size_t, bool, std::vector<char>, size_t, size_t>{
              /* index = */ 0,
              /* previous_is_separator = */ true,
              /* brackets = */ {},
              /* current_pos = */ 0,
              /* start_pos = */ 0},
          [&lambda]<typename MetaCh>(
              std::array<std::pair<size_t, size_t>, kNumSegments>& result,
              std::tuple<size_t, bool, std::vector<char>, size_t, size_t>& temporary) {
            auto& [index, previous_is_separator, brackets, current_pos, start_pos] = temporary;
            constexpr char kCh = MetaCh{};
            bool is_separator = kHandleChar(lambda, MetaCh{}, brackets);
            if (is_separator != previous_is_separator) {
              if (is_separator) {
                if (index < kRequestedMaxSegments) {
                  result[index++] = {start_pos, current_pos};
                } else {
                  result[kRequestedMaxSegments - 1].second = current_pos;
                }
              } else {
                start_pos = current_pos;
              }
              previous_is_separator = is_separator;
            }
            current_pos++;
          });
  return TypesToValues::Map<ValuesToTypes::MetaValues<kBoundaries>>([]<typename MetaBoundary>() {
    constexpr std::pair<size_t, size_t> kPositions = MetaBoundary{};
    return SubLiteral<kLiteral, kPositions.first, kPositions.second - kPositions.first>();
  });
}

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_STRING_LITERAL_PROCESSING_H_
