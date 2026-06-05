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
#include <charconv>
#include <limits>
#include <tuple>
#include <vector>

#include "berberis/base/checks.h"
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

// Helper struct for NumberAfterPrefix when prefix is not used or only one prefix is provided,
// and there is no suffix.
template <typename NumericType>
struct Number {
  // Allows implicit conversion to the numeric type.
  operator NumericType() { return value; }
  const NumericType value;
  // Sometimes suffix is optional. Make it possible to access it without worrying about whether it's
  // available.
  static constexpr StringLiteral suffix = StringLiteral{""};
};

// Helper struct for NumberAfterPrefix when there is a suffix but only one prefix (or none).
template <typename NumericType, size_t N>
struct NumberAndSuffix {
  const NumericType value;
  const StringLiteral<N> suffix;
};

// Helper struct for NumberAfterPrefix when there are multiple prefixes, but no suffix.
template <typename NumericType>
struct NumberAndPrefixSelector {
  operator NumericType() { return value; }
  const NumericType value;
  const size_t prefix_counter;  // Index of the matched prefix.
  // Sometimes suffix is optional. Make it possible to access it without worrying about whether it's
  // available.
  static constexpr StringLiteral suffix = StringLiteral{""};
};

// Helper struct for NumberAfterPrefix when there are multiple prefixes and a suffix.
template <typename NumericType, size_t N>
struct NumberAndSuffixAndPrefixSelector {
  const NumericType value;
  const size_t prefix_counter;  // Index of the matched prefix.
  const StringLiteral<N> suffix;
};

// Parses a number from a compile-time StringLiteral after matching one of the given prefixes.
//
// Template parameters:
//   kOperand: The input StringLiteral to parse.
//   NumericType: The numeric type to parse into (e.g., int, unsigned).
//   kPrefixes: A list of StringLiteral prefixes to match against.
//
// Returns:
//   An std::optional containing a structure with the parsed value, and optionally
//   the index of the matched prefix and the remaining suffix string.
//   - If prefixes are specified but none match: returns empty optional of Number<std::monostate>.
//   - If match succeeds but parsing fails: returns empty optional of the
//     appropriate selector struct.
//   - If match and parse succeed: returns optional containing the populated
//     selector struct.
//
// Supports decimal and hexadecimal (prefixed with 0x or 0X) numbers.
template <StringLiteral kOperand, typename NumericType, StringLiteral... kPrefixes>
constexpr auto NumberAfterPrefix() {
  static constexpr size_t kNoPrefixMatch = std::numeric_limits<size_t>::max();
  static constexpr size_t kParseError = std::numeric_limits<size_t>::max() - 1;
  if constexpr (std::is_floating_point_v<NumericType>) {
    struct PrefixHandlingResult {
      size_t prefix_size;
      size_t prefix_counter;
    };
    // Perform the parsing in a constexpr lambda to allow compile-time execution.
    // Note on Floating-Point Handling:
    // Standard C++ does not provide a compile-time `std::from_chars` for floating-point
    // types (unlike integers). Consequently, floating-point parsing happens at runtime.
    // Furthermore, since we cannot know at compile-time whether a suffix exists, we
    // opportunistically assume no suffix exists and enforce this via a runtime check (`CHECK_EQ`).
    // While this runtime approach is fully sufficient for VIXL test generation, if this
    // code is ever promoted to broader usage (e.g. in `berberis/base/`), we would need to
    // either implement a full compile-time floating-point parser or disallow float parsing
    // entirely.
    constexpr auto kParsedPrefix = [] -> PrefixHandlingResult {
      size_t prefix_size = 0, prefix_counter = 0;
      if (sizeof...(kPrefixes) > 0) {
        // Iterate through prefixes and check if kOperand starts with any of them.
        if (ValuesToValues::All(
                std::tuple{kPrefixes...}, [&prefix_size, &prefix_counter](auto&& prefix) {
                  prefix_size = std::size(prefix.value) - 1;
                  // If it matches, std::char_traits::compare returns 0.
                  if (std::char_traits<char>::compare(prefix, kOperand, prefix_size) != 0) {
                    prefix_counter++;
                    return true;  // Continue to next prefix
                  }
                  return false;  // Found match, stop iteration
                })) {
          // None of the prefixes matched.
          // Return prefix_size as std::numeric_limits<size_t>::max() to indicate no match.
          return {kNoPrefixMatch, 0};
        }
      }
      return {prefix_size, prefix_counter};
    }();
    if constexpr (kParsedPrefix.prefix_size == kNoPrefixMatch) {
      // Prefix match failed.
      return std::optional<Number<std::monostate>>{};
    } else {
      // A prefix matched (or no prefixes were specified).
      // Now parse the number after the prefix.
      NumericType value;
      int base = 10;
      size_t parse_offset = kParsedPrefix.prefix_size;
      auto* start = std::begin(kOperand.value) + parse_offset;
      bool negative = false;
      if (*start == '+') {
        start++;
        parse_offset++;
        if (*start == '-') {
          // Parsing failed (e.g. no digits, overflow).
          if constexpr (sizeof...(kPrefixes) <= 1) {
            return std::optional<Number<NumericType>>{};
          } else {
            return std::optional<NumberAndPrefixSelector<NumericType>>{};
          }
        }
      } else if (*start == '-') {
        negative = true;
        start++;
        parse_offset++;
      }
      // Check for "0x" or "0X" hex prefix.
      if (std::size(kOperand.value) - parse_offset > 2 && kOperand.value[parse_offset] == '0' &&
          (kOperand.value[parse_offset + 1] == 'x' || kOperand.value[parse_offset + 1] == 'X')) {
        base = 16;
        parse_offset += 2;
        start += 2;
      }
      auto* end = std::end(kOperand.value);
      auto [ptr, ec] = std::from_chars(
          start, end, value, base == 10 ? std::chars_format::general : std::chars_format::hex);
      if (ec != std::errc{}) {
        // Parsing failed (e.g. no digits, overflow).
        if constexpr (sizeof...(kPrefixes) <= 1) {
          return std::optional<Number<NumericType>>{};
        } else {
          return std::optional<NumberAndPrefixSelector<NumericType>>{};
        }
      } else {
        if (negative) {
          value = -value;
        }
        // Parsing succeeded. Return the value and ensure there are no suffix.
        // We couldn't find out whether we have suffix or not at compile-time and thus
        // couldn't process it, anyway.
        CHECK_EQ(ptr + 1, std::end(kOperand.value));
        if constexpr (sizeof...(kPrefixes) <= 1) {
          return std::optional{Number<NumericType>{value}};
        } else {
          return std::optional{
              NumberAndPrefixSelector<NumericType>{value, kParsedPrefix.prefix_counter}};
        }
      }
    }
  } else {
    struct ParsedResult {
      NumericType value;
      size_t suffix_position;
      size_t prefix_counter;
    };
    // Perform the parsing in a constexpr lambda to allow compile-time execution.
    // This lambda verifies if any prefix matches and determines which prefix matched (via
    // `prefix_counter`), allowing callers to differentiate handling based on the matched prefix.
    constexpr auto kParsedResult = [] -> ParsedResult {
      size_t prefix_size = 0, prefix_counter = 0;
      if (sizeof...(kPrefixes) > 0) {
        // Iterate through prefixes and check if kOperand starts with any of them.
        if (ValuesToValues::All(
                std::tuple{kPrefixes...}, [&prefix_size, &prefix_counter](auto&& prefix) {
                  prefix_size = std::size(prefix.value) - 1;
                  // If it matches, std::char_traits::compare returns 0.
                  if (std::char_traits<char>::compare(prefix, kOperand, prefix_size) != 0) {
                    prefix_counter++;
                    return true;  // Continue to next prefix
                  }
                  return false;  // Found match, stop iteration
                })) {
          // None of the prefixes matched.
          // Return suffix_position as kNoPrefixMatch to indicate no match.
          return {0, kNoPrefixMatch, 0};
        }
      }
      // A prefix matched (or no prefixes were specified).
      // Now parse the number after the prefix.
      NumericType value;
      int base = 10;
      size_t parse_offset = prefix_size;
      // Check for "0x" or "0X" hex prefix.
      if (std::size(kOperand.value) - prefix_size > 2 && kOperand.value[prefix_size] == '0' &&
          (kOperand.value[prefix_size + 1] == 'x' || kOperand.value[prefix_size + 1] == 'X')) {
        base = 16;
        parse_offset += 2;
      }
      // Parse the numeric using std::from_chars (constexpr in C++20).
      auto* start = std::begin(kOperand.value) + parse_offset;
      auto* end = std::end(kOperand.value);
      auto [ptr, ec] = std::from_chars(start, end, value, base);
      if (ec != std::errc{}) {
        // Parsing failed (e.g. no digits, overflow).
        // Return suffix_position as kParseError to indicate parse failure.
        return {0, kParseError, prefix_counter};
      } else {
        // Parsing succeeded. Return the value and the position of the suffix.
        return {value, static_cast<size_t>(ptr - std::begin(kOperand.value)), prefix_counter};
      }
    }();

    // Return the appropriate std::optional based on the parsing result.
    if constexpr (kParsedResult.suffix_position == kNoPrefixMatch) {
      // Prefix match failed.
      return std::optional<Number<std::monostate>>{};
    } else if constexpr (sizeof...(kPrefixes) <= 1) {
      // 0 or 1 prefix specified.
      if constexpr (kParsedResult.suffix_position == kParseError) {
        // Parse failed.
        return std::optional<Number<NumericType>>{};
      } else if constexpr (kParsedResult.suffix_position + 1 == std::size(kOperand.value)) {
        // Parsed to the end of the string (no suffix).
        return std::optional{Number<NumericType>{kParsedResult.value}};
      } else {
        // Parsed successfully and has a suffix.
        return std::optional{
            NumberAndSuffix<NumericType, std::size(kOperand.value) - kParsedResult.suffix_position>{
                kParsedResult.value, SubLiteral<kOperand, kParsedResult.suffix_position>()}};
      }
    } else {
      // Multiple prefixes specified.
      if constexpr (kParsedResult.suffix_position == kParseError) {
        // Parse failed.
        return std::optional<NumberAndPrefixSelector<NumericType>>{};
      } else if constexpr (kParsedResult.suffix_position + 1 == std::size(kOperand.value)) {
        // Parsed successfully (no suffix). Include the prefix index.
        return std::optional{NumberAndPrefixSelector<NumericType>{kParsedResult.value,
                                                                  kParsedResult.prefix_counter}};
      } else {
        // Parsed successfully and has a suffix. Include prefix index and suffix.
        constexpr size_t kSuffixLen = std::size(kOperand.value) - kParsedResult.suffix_position;
        return std::optional{NumberAndSuffixAndPrefixSelector<NumericType, kSuffixLen>{
            kParsedResult.value,
            kParsedResult.prefix_counter,
            SubLiteral<kOperand, kParsedResult.suffix_position>()}};
      }
    }
  }
}

}  // namespace berberis

#endif  // BERBERIS_CPU_EMULATION_VIXL_TESTS_STRING_LITERAL_PROCESSING_H_
