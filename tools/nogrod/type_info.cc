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

namespace nogrod {

const char* kKindArray = "array";
const char* kKindAtomic = "atomic";
const char* kKindConst = "const";
const char* kKindClass = "class";
const char* kKindFunction = "function";
const char* kKindIncomplete = "incomplete";
const char* kKindLabel = "label";
const char* kKindRestrict = "restrict";
const char* kKindStruct = "struct";
const char* kKindUnion = "union";
const char* kKindVolatile = "volatile";

bool TypeInfo::EqualsTo(const TypeInfo* other) const {
  return kind_ == other->kind_ && size_bits_ == other->size_bits_ && name_ == other->name_;
}

JsonNameValue TypeInfoFunction::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["has_variadic_args"] = has_variadic_args_;
  obj["is_virtual_method"] = is_virtual_method_;
  obj["kind"] = kind_;
  Json::Value params_array(Json::arrayValue);
  for (const auto& param : params_) {
    params_array.append(param);
  }
  obj["params"] = params_array;
  obj["return_type"] = return_type_;
  obj["size"] = Json::UInt64(size_bits_);

  if (!calling_convention_.empty()) {
    obj["calling_convention"] = calling_convention_;
  }

  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoReference::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["kind"] = kind_;
  obj["pointee_type"] = pointee_type_;
  obj["size"] = Json::UInt64(size_bits_);

  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoModifier::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["kind"] = kind_;
  obj["base_type"] = base_type_;
  obj["size"] = Json::UInt64(size_bits_);

  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoIncomplete::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["kind"] = kind_;

  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoLabel::GetJson() const {
  Json::Value obj(Json::objectValue);
  obj["kind"] = kind_;
  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoBase::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["kind"] = kind_;
  obj["signed"] = is_signed_;
  obj["size"] = Json::UInt64(size_bits_);

  return JsonNameValue(name_, obj);
}

JsonNameValue TypeInfoArray::GetJson() const {
  Json::Value obj(Json::objectValue);

  obj["kind"] = kind_;
  obj["element_type"] = element_type_;
  obj["size"] = Json::UInt64(size_bits_);

  return JsonNameValue(name_, obj);
}

bool operator!=(const TypeInfoClassField& one, const TypeInfoClassField& two) {
  return one.offset_bits_ != two.offset_bits_ || one.name_ != two.name_;
}

bool TypeInfoClass::EqualsTo(const TypeInfo* other) const {
  if (!TypeInfo::EqualsTo(other)) {
    return false;
  }

  auto other_class = static_cast<const TypeInfoClass*>(other);

  if (fields_.size() != other_class->fields_.size()) {
    return false;
  }

  for (size_t i = 0; i < fields_.size(); ++i) {
    if (fields_[i] != other_class->fields_[i]) {
      return false;
    }
  }

  return true;
}

JsonNameValue TypeInfoClass::GetJson() const {
  Json::Value fields(Json::arrayValue);

  for (auto& field : fields_) {
    Json::Value field_obj(Json::objectValue);
    field_obj["name"] = field.name();
    field_obj["offset"] = Json::UInt64(field.offset_bits());
    field_obj["type"] = field.type_name();
    fields.append(field_obj);
  }

  Json::Value inheritance_types_array(Json::arrayValue);
  for (const auto& inheritance_type : inheritance_types_) {
    inheritance_types_array.append(inheritance_type);
  }

  Json::Value obj(Json::objectValue);

  obj["inheritance"] = inheritance_types_array;
  obj["fields"] = fields;
  obj["kind"] = kind_;
  obj["size"] = Json::UInt64(size_bits_);

  return JsonNameValue(name_, obj);
}

}  // namespace nogrod
