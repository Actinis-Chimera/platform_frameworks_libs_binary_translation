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

#include "string_literal_processing.h"

#include <string_view>
#include <tuple>

namespace berberis {

namespace {

// Compile-time tests for ConcatLiterals, JoinLiterals, SubLiteral
static_assert(std::string_view{ConcatLiterals<>()} == "");
static_assert(std::string_view{ConcatLiterals<"mov", "x", "y">()} == "movxy");
static_assert(std::string_view{ConcatLiterals<"a", "b", "c">()} == "abc");

static_assert(std::string_view{JoinLiterals<>(' ')} == "");
static_assert(std::string_view{JoinLiterals<"mov", "x", "y">(' ')} == "mov x y");
static_assert(std::string_view{JoinLiterals<"a", "b", "c">(',')} == "a,b,c");

static_assert(std::string_view{SubLiteral<"mov x y", 4>()} == "x y");
static_assert(std::string_view{SubLiteral<"mov x y", 4, 1>()} == "x");

constexpr auto kStr = StringLiteral{"0123456789"};
static_assert(std::string_view{SubLiteral<kStr, 2, 3>()} == "234");
static_assert(std::string_view{SubLiteral<kStr, 5>()} == "56789");

constexpr auto kComma = [](char ch) { return ch == ','; };
constexpr auto kWhiteSpace = [](char ch) { return ch == ' ' || ch == '\t'; };

// SplitLiteral_Basic
constexpr auto kBasicResult = SplitLiteral<"a,b,c">(kComma);
static_assert(std::tuple_size_v<decltype(kBasicResult)> == 3);
static_assert(std::string_view{std::get<0>(kBasicResult)} == "a");
static_assert(std::string_view{std::get<1>(kBasicResult)} == "b");
static_assert(std::string_view{std::get<2>(kBasicResult)} == "c");

// SplitLiteral_WhiteSpace
constexpr auto kTestStrWS = StringLiteral{"\tadds %w0, %w2, %w3"};
constexpr auto kParts = SplitLiteral<kTestStrWS, 2>(kWhiteSpace);
static_assert(std::tuple_size_v<decltype(kParts)> == 2);
static_assert(std::string_view{std::get<0>(kParts)} == "adds");
static_assert(std::string_view{std::get<1>(kParts)} == "%w0, %w2, %w3");

constexpr auto kOps = SplitLiteral<std::get<1>(kParts)>(kComma);
static_assert(std::tuple_size_v<decltype(kOps)> == 3);
static_assert(std::string_view{std::get<0>(kOps)} == "%w0");
static_assert(std::string_view{std::get<1>(kOps)} == " %w2");
static_assert(std::string_view{std::get<2>(kOps)} == " %w3");

// SplitLiteral_BracketsProtection
constexpr auto kResultBP = SplitLiteral<"{v31.s,v0.s}[1],[%x[out]]">(kComma);
static_assert(std::tuple_size_v<decltype(kResultBP)> == 2);
static_assert(std::string_view{std::get<0>(kResultBP)} == "{v31.s,v0.s}[1]");
static_assert(std::string_view{std::get<1>(kResultBP)} == "[%x[out]]");

// SplitLiteral_NestedBrackets
constexpr auto kResultNB = SplitLiteral<"(a,b,(c,d)),[e,[f,g]]">(kComma);
static_assert(std::tuple_size_v<decltype(kResultNB)> == 2);
static_assert(std::string_view{std::get<0>(kResultNB)} == "(a,b,(c,d))");
static_assert(std::string_view{std::get<1>(kResultNB)} == "[e,[f,g]]");

// SplitLiteral_MultipleWhiteSpace
constexpr auto kResultMWS = SplitLiteral<"  adds   %w0,  %w2 \t %w3  ">(kWhiteSpace);
static_assert(std::tuple_size_v<decltype(kResultMWS)> == 4);
static_assert(std::string_view{std::get<0>(kResultMWS)} == "adds");
static_assert(std::string_view{std::get<1>(kResultMWS)} == "%w0,");
static_assert(std::string_view{std::get<2>(kResultMWS)} == "%w2");
static_assert(std::string_view{std::get<3>(kResultMWS)} == "%w3");

// SplitLiteral_NoSplit
constexpr auto kResultNoSplit = SplitLiteral<"no_split_char">(kComma);
static_assert(std::tuple_size_v<decltype(kResultNoSplit)> == 1);
static_assert(std::string_view{std::get<0>(kResultNoSplit)} == "no_split_char");

// SplitLiteral_EmptyString
constexpr auto kResultEmpty = SplitLiteral<"">(kComma);
static_assert(std::tuple_size_v<decltype(kResultEmpty)> == 0);

// NumberAfterPrefix_NoPrefix
constexpr auto kResultDec = NumberAfterPrefix<"123", int>();
static_assert(kResultDec.has_value());
static_assert(kResultDec->value == 123);
static_assert(std::string_view{kResultDec->suffix} == "");

constexpr auto kResultHex = NumberAfterPrefix<"0x7b", int>();
static_assert(kResultHex.has_value());
static_assert(kResultHex->value == 123);

static_assert(!NumberAfterPrefix<"abc", int>().has_value());

// NumberAfterPrefix_WithPrefix
constexpr auto kResultPrefixed = NumberAfterPrefix<"prefix123", int, "prefix">();
static_assert(kResultPrefixed.has_value());
static_assert(kResultPrefixed->value == 123);
static_assert(std::string_view{kResultPrefixed->suffix} == "");

static_assert(!NumberAfterPrefix<"other123", int, "prefix">().has_value());
static_assert(!NumberAfterPrefix<"prefixabc", int, "prefix">().has_value());

// NumberAfterPrefix_Hex
constexpr auto kResultHexLower = NumberAfterPrefix<"prefix0x1a", int, "prefix">();
static_assert(kResultHexLower.has_value());
static_assert(kResultHexLower->value == 26);

constexpr auto kResultHexUpper = NumberAfterPrefix<"prefix0X1A", int, "prefix">();
static_assert(kResultHexUpper.has_value());
static_assert(kResultHexUpper->value == 26);

// NumberAfterPrefix_Suffix
constexpr auto kResultSuffix = NumberAfterPrefix<"prefix123suffix", int, "prefix">();
static_assert(kResultSuffix.has_value());
static_assert(kResultSuffix->value == 123);
static_assert(std::string_view{kResultSuffix->suffix} == "suffix");

// NumberAfterPrefix_MultiplePrefixes
constexpr auto kResultMult0 = NumberAfterPrefix<"pre0_123", int, "pre0_", "pre1_">();
static_assert(kResultMult0.has_value());
static_assert(kResultMult0->value == 123);
static_assert(kResultMult0->prefix_counter == 0);

constexpr auto kResultMult1 = NumberAfterPrefix<"pre1_456", int, "pre0_", "pre1_">();
static_assert(kResultMult1.has_value());
static_assert(kResultMult1->value == 456);
static_assert(kResultMult1->prefix_counter == 1);

static_assert(!NumberAfterPrefix<"other_123", int, "pre0_", "pre1_">().has_value());
static_assert(!NumberAfterPrefix<"pre0_pre1_123", int, "pre0_", "pre1_">().has_value());

// NumberAfterPrefix_Rejection_NoCrash
static_assert(!NumberAfterPrefix<"", int>().has_value());
static_assert(!NumberAfterPrefix<"prefix", int, "prefix">().has_value());
static_assert(!NumberAfterPrefix<"prefix-123", unsigned, "prefix">().has_value());
static_assert(!NumberAfterPrefix<"0x", int>().has_value());
static_assert(!NumberAfterPrefix<"prefix0x", int, "prefix">().has_value());

// NumberAfterPrefix_UserExample
constexpr auto kRegIdxInfo_suffix = StringLiteral{".s[1]"};
constexpr auto kLaneInfo =
    NumberAfterPrefix<kRegIdxInfo_suffix, unsigned, ".d[", ".s[", ".h[", ".b[">();

static_assert(kLaneInfo.has_value());
static_assert(kLaneInfo->value == 1);
static_assert(kLaneInfo->prefix_counter == 1);
static_assert(std::string_view{kLaneInfo->suffix} == "]");

}  // namespace

}  // namespace berberis
