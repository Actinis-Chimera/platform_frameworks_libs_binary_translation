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

#include "type_info.h"

#include "gtest/gtest.h"

#include <json/json.h>

namespace nogrod {

TEST(TypeInfoBase, Simple) {
  TypeInfoBase int_type(1, "int32", 32, "int", true);
  EXPECT_EQ(int_type.id(), 1U);
  EXPECT_STREQ(int_type.kind(), "int");
  EXPECT_EQ(int_type.name(), "int32");
  EXPECT_EQ(int_type.size(), 32U);

  JsonNameValue jnv = int_type.GetJson();
  EXPECT_EQ(jnv.name(), "int32");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "int");
  EXPECT_TRUE(val["signed"].asBool());
  EXPECT_EQ(val["size"].asUInt64(), 32U);
}

TEST(TypeInfoBase, Equals) {
  TypeInfoBase int_type1(1, "int32", 32, "int", true);
  TypeInfoBase int_type2(2, "int32", 32, "int", true);
  TypeInfoBase int_type3(3, "int32", 64, "int", true);  // different size
  TypeInfoBase int_type4(
      4,
      "uint32",
      32,
      "int",
      false);  // different name, signedness (but EqualsTo only checks kind, size, name)
  TypeInfoBase int_type5(5, "int32", 32, "float", true);  // different kind

  EXPECT_TRUE(int_type1.EqualsTo(&int_type2));  // ID doesn't matter for EqualsTo
  EXPECT_FALSE(int_type1.EqualsTo(&int_type3));
  EXPECT_FALSE(int_type1.EqualsTo(&int_type4));
  EXPECT_FALSE(int_type1.EqualsTo(&int_type5));
}

TEST(TypeInfoClass, Simple) {
  TypeInfoClass class_type(10, kKindClass, "class MyClass", 128, "MyClass");
  class_type.AddField("field1", "int32", 0);
  class_type.AddField("field2", "float32", 32);
  class_type.AddInheritance("class BaseClass");

  JsonNameValue jnv = class_type.GetJson();
  EXPECT_EQ(jnv.name(), "class MyClass");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "class");
  EXPECT_EQ(val["size"].asUInt64(), 128U);

  ASSERT_TRUE(val["fields"].isArray());
  ASSERT_EQ(val["fields"].size(), 2U);

  EXPECT_EQ(val["fields"][0]["name"].asString(), "field1");
  EXPECT_EQ(val["fields"][0]["type"].asString(), "int32");
  EXPECT_EQ(val["fields"][0]["offset"].asUInt64(), 0U);

  EXPECT_EQ(val["fields"][1]["name"].asString(), "field2");
  EXPECT_EQ(val["fields"][1]["type"].asString(), "float32");
  EXPECT_EQ(val["fields"][1]["offset"].asUInt64(), 32U);

  ASSERT_TRUE(val["inheritance"].isArray());
  ASSERT_EQ(val["inheritance"].size(), 1U);
  EXPECT_EQ(val["inheritance"][0].asString(), "class BaseClass");
}

TEST(TypeInfoClass, Equals) {
  TypeInfoClass class1(10, kKindClass, "class MyClass", 128, "MyClass");
  class1.AddField("field1", "int32", 0);

  TypeInfoClass class2(11, kKindClass, "class MyClass", 128, "MyClass");
  class2.AddField("field1", "int32", 0);

  TypeInfoClass class3(12, kKindClass, "class MyClass", 128, "MyClass");
  class3.AddField("field1", "int32", 32);  // different offset

  TypeInfoClass class4(13, kKindClass, "class MyClass", 128, "MyClass");
  class4.AddField("field2", "int32", 0);  // different field name

  EXPECT_TRUE(class1.EqualsTo(&class2));
  EXPECT_FALSE(class1.EqualsTo(&class3));
  EXPECT_FALSE(class1.EqualsTo(&class4));
}

TEST(TypeInfoFunction, Simple) {
  TypeInfoFunction func_type(20, "func MyFunc", "MyFunc");
  func_type.SetReturnType("int32");
  func_type.AddParam("float32");
  func_type.AddParam("char8");
  func_type.SetHasVariadicArgs(true);
  func_type.SetCallingConvention("aapcs-vfp");

  JsonNameValue jnv = func_type.GetJson();
  EXPECT_EQ(jnv.name(), "func MyFunc");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "function");
  EXPECT_EQ(val["return_type"].asString(), "int32");
  EXPECT_TRUE(val["has_variadic_args"].asBool());
  EXPECT_FALSE(val["is_virtual_method"].asBool());
  EXPECT_EQ(val["calling_convention"].asString(), "aapcs-vfp");

  ASSERT_TRUE(val["params"].isArray());
  ASSERT_EQ(val["params"].size(), 2U);
  EXPECT_EQ(val["params"][0].asString(), "float32");
  EXPECT_EQ(val["params"][1].asString(), "char8");
}

TEST(TypeInfoReference, Simple) {
  TypeInfoReference ref_type(30, "pointer", "int32*", 64, "int32");
  JsonNameValue jnv = ref_type.GetJson();
  EXPECT_EQ(jnv.name(), "int32*");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "pointer");
  EXPECT_EQ(val["pointee_type"].asString(), "int32");
  EXPECT_EQ(val["size"].asUInt64(), 64U);
}

TEST(TypeInfoModifier, Simple) {
  TypeInfoModifier mod_type(40, kKindConst, "int32 const", 32, "int32");
  JsonNameValue jnv = mod_type.GetJson();
  EXPECT_EQ(jnv.name(), "int32 const");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "const");
  EXPECT_EQ(val["base_type"].asString(), "int32");
  EXPECT_EQ(val["size"].asUInt64(), 32U);
}

TEST(TypeInfoArray, Simple) {
  TypeInfoArray arr_type(50, "int32[10]", 320, "int32");
  JsonNameValue jnv = arr_type.GetJson();
  EXPECT_EQ(jnv.name(), "int32[10]");

  Json::Value val = jnv.value();
  EXPECT_EQ(val["kind"].asString(), "array");
  EXPECT_EQ(val["element_type"].asString(), "int32");
  EXPECT_EQ(val["size"].asUInt64(), 320U);
}

TEST(TypeInfoIncomplete, Simple) {
  TypeInfoIncomplete inc_type(60, "struct IncompleteStruct", "IncompleteStruct");
  EXPECT_EQ(inc_type.base_name(), "IncompleteStruct");

  JsonNameValue jnv = inc_type.GetJson();
  EXPECT_EQ(jnv.name(), "struct IncompleteStruct");
  EXPECT_EQ(jnv.value()["kind"].asString(), "incomplete");
  EXPECT_EQ(jnv.value()["size"].asUInt64(), 0U);
}

TEST(TypeInfoVoid, Simple) {
  TypeInfoVoid void_type;
  EXPECT_EQ(void_type.id(), 0U);
  EXPECT_EQ(void_type.name(), "void");
  EXPECT_EQ(void_type.base_name(), "void");

  JsonNameValue jnv = void_type.GetJson();
  EXPECT_EQ(jnv.name(), "void");
  EXPECT_EQ(jnv.value()["kind"].asString(), "incomplete");
}

TEST(TypeInfoLabel, Simple) {
  TypeInfoLabel label_type(70, "label my_label", "my_label");
  EXPECT_EQ(label_type.base_name(), "my_label");

  JsonNameValue jnv = label_type.GetJson();
  EXPECT_EQ(jnv.name(), "label my_label");
  EXPECT_EQ(jnv.value()["kind"].asString(), "label");
  EXPECT_EQ(jnv.value()["size"].asUInt64(), 0U);
}

TEST(TypeInfoFunction, EqualsTo) {
  TypeInfoFunction func1(20, "func MyFunc", "MyFunc");
  TypeInfoFunction func2(20, "func MyFunc", "MyFunc");
  EXPECT_FALSE(func1.EqualsTo(&func2));
}

TEST(TypeInfoFunction, DefaultJsonFields) {
  TypeInfoFunction func_type(21, "func SimpleFunc", "SimpleFunc");
  func_type.SetReturnType("void");

  Json::Value val = func_type.GetJson().value();
  EXPECT_FALSE(val["has_variadic_args"].asBool());
  EXPECT_FALSE(val.isMember("calling_convention"));
}

TEST(TypeInfoClass, EqualsDifferentFieldCount) {
  TypeInfoClass class1(10, kKindClass, "class MyClass", 128, "MyClass");
  class1.AddField("field1", "int32", 0);

  TypeInfoClass class2(11, kKindClass, "class MyClass", 128, "MyClass");
  class2.AddField("field1", "int32", 0);
  class2.AddField("field2", "float32", 32);

  EXPECT_FALSE(class1.EqualsTo(&class2));
}

}  // namespace nogrod
