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

#include "dwarf_parser.h"

#include "gtest/gtest.h"

#include <stdio.h>
#include <iostream>
#include <string>

#include <json/json.h>
#include "berberis/base/file.h"

namespace nogrod {

namespace {

bool FileExists(const std::string& path) {
  if (FILE* f = fopen(path.c_str(), "r")) {
    fclose(f);
    return true;
  }
  return false;
}

}  // namespace

TEST(DwarfParser, LoadAndParse) {
  std::string exec_dir = berberis::GetExecutableDirectory();

  std::string path = exec_dir + "/libnogrod_test_types.so";
  ASSERT_TRUE(FileExists(path)) << "Could not find libnogrod_test_types.so at " << path;

  Json::Value root;
  ProcessDwarf(path, "", &root);

  ASSERT_TRUE(root.isObject());
  ASSERT_TRUE(root.isMember("symbols"));
  ASSERT_TRUE(root.isMember("types"));

  const Json::Value& symbols = root["symbols"];
  const Json::Value& types = root["types"];

  // Assert on global_int (mangled name)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace10global_intE"));
  EXPECT_EQ(symbols["_ZN14test_namespace10global_intE"]["type"].asString(), "int32");

  // Assert on int32 type
  ASSERT_TRUE(types.isMember("int32"));
  EXPECT_EQ(types["int32"]["kind"].asString(), "int");
  EXPECT_TRUE(types["int32"]["signed"].asBool());
  EXPECT_EQ(types["int32"]["size"].asUInt64(), 32U);

  // Assert on DerivedClass
  ASSERT_TRUE(types.isMember("class test_namespace::DerivedClass"));
  const Json::Value& derived = types["class test_namespace::DerivedClass"];
  EXPECT_EQ(derived["kind"].asString(), "class");
  EXPECT_EQ(derived["size"].asUInt64(), 128U);
  ASSERT_TRUE(derived["inheritance"].isArray());
  ASSERT_EQ(derived["inheritance"].size(), 1U);
  EXPECT_EQ(derived["inheritance"][0].asString(), "class test_namespace::BaseClass");
  ASSERT_TRUE(derived["fields"].isArray());
  ASSERT_EQ(derived["fields"].size(), 2U);
  EXPECT_EQ(derived["fields"][0]["name"].asString(), "derived_float");
  EXPECT_EQ(derived["fields"][0]["offset"].asUInt64(), 32U);
  EXPECT_EQ(derived["fields"][0]["type"].asString(), "float32");
  EXPECT_EQ(derived["fields"][1]["name"].asString(), "nested_struct");
  EXPECT_EQ(derived["fields"][1]["offset"].asUInt64(), 64U);
  EXPECT_EQ(derived["fields"][1]["type"].asString(), "struct test_namespace::SimpleStruct");

  // Assert on TestFunction
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace12TestFunctionEfc"));
  std::string func_type_name = symbols["_ZN14test_namespace12TestFunctionEfc"]["type"].asString();
  ASSERT_TRUE(types.isMember(func_type_name));
  const Json::Value& func = types[func_type_name];
  EXPECT_EQ(func["kind"].asString(), "function");
  EXPECT_EQ(func["return_type"].asString(), "int32");
  ASSERT_TRUE(func["params"].isArray());
  ASSERT_EQ(func["params"].size(), 2U);
  EXPECT_EQ(func["params"][0].asString(), "float32");
  EXPECT_EQ(func["params"][1].asString(), "char8");

  // Assert on SimpleUnion
  ASSERT_TRUE(types.isMember("union test_namespace::SimpleUnion"));
  const Json::Value& union_type = types["union test_namespace::SimpleUnion"];
  EXPECT_EQ(union_type["kind"].asString(), "union");
  EXPECT_EQ(union_type["size"].asUInt64(), 32U);
  ASSERT_TRUE(union_type["fields"].isArray());
  ASSERT_EQ(union_type["fields"].size(), 2U);
  EXPECT_EQ(union_type["fields"][0]["name"].asString(), "union_int");
  EXPECT_EQ(union_type["fields"][0]["offset"].asUInt64(), 0U);
  EXPECT_EQ(union_type["fields"][1]["name"].asString(), "union_float");
  EXPECT_EQ(union_type["fields"][1]["offset"].asUInt64(), 0U);

  // Assert on global_int_rref (rvalue reference)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace15global_int_rrefE"));
  EXPECT_EQ(symbols["_ZN14test_namespace15global_int_rrefE"]["type"].asString(), "int32&&");

  ASSERT_TRUE(types.isMember("int32&&"));
  EXPECT_EQ(types["int32&&"]["kind"].asString(), "rvalue_reference");
  EXPECT_EQ(types["int32&&"]["pointee_type"].asString(), "int32");
  EXPECT_EQ(types["int32&&"]["size"].asUInt64(), 64U);

  // Assert on global_restrict_ptr (restrict pointer)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace19global_restrict_ptrE"));
  EXPECT_EQ(symbols["_ZN14test_namespace19global_restrict_ptrE"]["type"].asString(),
            "int32* restrict");

  ASSERT_TRUE(types.isMember("int32* restrict"));
  EXPECT_EQ(types["int32* restrict"]["kind"].asString(), "restrict");
  EXPECT_EQ(types["int32* restrict"]["base_type"].asString(), "int32*");
  EXPECT_EQ(types["int32* restrict"]["size"].asUInt64(), 64U);

  // Assert on global_atomic_int (atomic)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace17global_atomic_intE"));
  EXPECT_EQ(symbols["_ZN14test_namespace17global_atomic_intE"]["type"].asString(), "int32 atomic");

  ASSERT_TRUE(types.isMember("int32 atomic"));
  EXPECT_EQ(types["int32 atomic"]["kind"].asString(), "atomic");
  EXPECT_EQ(types["int32 atomic"]["base_type"].asString(), "int32");
  EXPECT_EQ(types["int32 atomic"]["size"].asUInt64(), 32U);

  // Assert on global_nullptr (nullptr_t)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace14global_nullptrE"));
  EXPECT_EQ(symbols["_ZN14test_namespace14global_nullptrE"]["type"].asString(),
            "decltype(nullptr)");

  ASSERT_TRUE(types.isMember("decltype(nullptr)"));
  EXPECT_EQ(types["decltype(nullptr)"]["kind"].asString(), "nullptr_t");
  EXPECT_EQ(types["decltype(nullptr)"]["size"].asUInt64(), 32U);

  // Assert on global_func_ptr (function pointer)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace15global_func_ptrE"));
  std::string func_ptr_type = symbols["_ZN14test_namespace15global_func_ptrE"]["type"].asString();
  ASSERT_TRUE(types.isMember(func_ptr_type));
  EXPECT_EQ(types[func_ptr_type]["kind"].asString(), "pointer");
  std::string func_type = types[func_ptr_type]["pointee_type"].asString();
  ASSERT_TRUE(types.isMember(func_type));
  EXPECT_EQ(types[func_type]["kind"].asString(), "function");
  EXPECT_EQ(types[func_type]["return_type"].asString(), "int32");

  // Assert on global_ptr_to_member (parsed as int32* due to limitations)
  ASSERT_TRUE(symbols.isMember("_ZN14test_namespace20global_ptr_to_memberE"));
  EXPECT_EQ(symbols["_ZN14test_namespace20global_ptr_to_memberE"]["type"].asString(), "int32*");
}

TEST(DwarfParser, LabelWithFilter) {
  std::string exec_dir = berberis::GetExecutableDirectory();

  std::string path = exec_dir + "/libnogrod_test_types.so";
  ASSERT_TRUE(FileExists(path)) << "Could not find libnogrod_test_types.so at " << path;

  // Create temporary filter file
  std::string filter_filename = exec_dir + "/test_filter.txt";
  FILE* f = fopen(filter_filename.c_str(), "w");
  ASSERT_NE(f, nullptr);
  fprintf(f, "my_label\n");
  fclose(f);

  Json::Value root;
  ProcessDwarf(path, filter_filename, &root);

  // Clean up file immediately
  remove(filter_filename.c_str());

  ASSERT_TRUE(root.isObject());
  ASSERT_TRUE(root.isMember("symbols"));
  ASSERT_TRUE(root.isMember("types"));

  const Json::Value& symbols = root["symbols"];
  const Json::Value& types = root["types"];

  // Assert on my_label
  ASSERT_TRUE(symbols.isMember("my_label"));
  EXPECT_EQ(symbols["my_label"]["type"].asString(), "label my_label");

  ASSERT_TRUE(types.isMember("label my_label"));
  EXPECT_EQ(types["label my_label"]["kind"].asString(), "label");
}

TEST(DwarfParserDeathTest, NonExistentElfFile) {
  Json::Value root;
  EXPECT_DEATH(ProcessDwarf("/nonexistent/file.so", "", &root), "Error loading elf-file");
}

TEST(DwarfParserDeathTest, NonExistentFilterFile) {
  std::string exec_dir = berberis::GetExecutableDirectory();
  std::string path = exec_dir + "/libnogrod_test_types.so";
  ASSERT_TRUE(FileExists(path)) << "Could not find libnogrod_test_types.so at " << path;

  Json::Value root;
  EXPECT_DEATH(ProcessDwarf(path, "/nonexistent/filter.txt", &root), "Error reading symbols");
}

}  // namespace nogrod
