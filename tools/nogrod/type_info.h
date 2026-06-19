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

#ifndef NOGROD_TYPE_INFO_H_
#define NOGROD_TYPE_INFO_H_

#include <memory>
#include <string>
#include <vector>

#include <json/json.h>

#include "berberis/base/macros.h"

namespace nogrod {

extern const char* kKindArray;
extern const char* kKindAtomic;
extern const char* kKindConst;
extern const char* kKindClass;
extern const char* kKindFunction;
extern const char* kKindIncomplete;
extern const char* kKindLabel;
extern const char* kKindRestrict;
extern const char* kKindStruct;
extern const char* kKindUnion;
extern const char* kKindVolatile;

class JsonNameValue {
 public:
  JsonNameValue(const std::string name, const Json::Value& value) : name_(name), value_(value) {}
  const std::string& name() const { return name_; }
  const Json::Value& value() const { return value_; }

 private:
  std::string name_;
  Json::Value value_;
};

class TypeInfo {
 public:
  TypeInfo(uint64_t id, const char* kind, const std::string& name, uint64_t size_bits)
      : id_(id), kind_(kind), name_(name), size_bits_(size_bits) {}
  virtual ~TypeInfo() {}

  uint64_t id() const { return id_; }
  const char* kind() const { return kind_; }
  const std::string& name() const { return name_; }
  uint64_t size() const { return size_bits_; }

  virtual JsonNameValue GetJson() const = 0;
  // This is default implementation - should work for most TypeInfos
  virtual bool EqualsTo(const TypeInfo* other) const;
  // It usually is just a name but for classes and function it represents just
  // the class or function name without 'class'/'func' prefix. Used to correctly
  // resolve names for nested classes/unions/...
  virtual const std::string& base_name() const { return name(); }

 private:
  uint64_t id_;

 protected:
  const char* kind_;
  std::string name_;
  uint64_t size_bits_;

 private:
  DISALLOW_IMPLICIT_CONSTRUCTORS(TypeInfo);
};

class TypeInfoFunction : public TypeInfo {
 public:
  TypeInfoFunction(uint64_t id, const std::string& name, const std::string& base_name)
      : TypeInfo(id, kKindFunction, name, 0),
        base_name_(base_name),
        has_variadic_args_(false),
        is_virtual_method_(false) {}

  virtual ~TypeInfoFunction() {}

  void SetReturnType(const std::string& return_type) { return_type_ = return_type; }
  void SetHasVariadicArgs(bool has_variadic_args) { has_variadic_args_ = has_variadic_args; }
  void SetCallingConvention(const std::string& calling_convention) {
    calling_convention_ = calling_convention;
  }
  void AddParam(const std::string& param_name) { params_.push_back(param_name); }

  // This method is not applicable for function types.
  virtual bool EqualsTo(const TypeInfo*) const override { return false; }
  virtual JsonNameValue GetJson() const override;
  virtual const std::string& base_name() const override { return base_name_; }

 private:
  std::string base_name_;
  bool has_variadic_args_;
  bool is_virtual_method_;
  std::string return_type_;
  std::string calling_convention_;
  std::vector<std::string> params_;
};

enum class ReferenceType { pointer, reference, rvalue_reference };

class TypeInfoReference : public TypeInfo {
 public:
  TypeInfoReference(uint64_t id,
                    const char* kind,
                    const std::string& name,
                    uint64_t size_bits,
                    const std::string& pointee_type)
      : TypeInfo(id, kind, name, size_bits), pointee_type_(pointee_type) {}

  virtual ~TypeInfoReference() {}
  virtual JsonNameValue GetJson() const override;

 private:
  std::string pointee_type_;
};

class TypeInfoModifier : public TypeInfo {
 public:
  TypeInfoModifier(uint64_t id,
                   const char* kind,
                   const std::string& name,
                   uint64_t size_bits,
                   const std::string& base_type)
      : TypeInfo(id, kind, name, size_bits), base_type_(base_type) {}

  virtual ~TypeInfoModifier() {}
  virtual JsonNameValue GetJson() const override;

 private:
  std::string base_type_;
};

class TypeInfoIncomplete : public TypeInfo {
 public:
  TypeInfoIncomplete(uint64_t id, const std::string& name, const std::string& base_name)
      : TypeInfo(id, kKindIncomplete, name, 0), base_name_(base_name) {}
  virtual ~TypeInfoIncomplete() {}

  virtual JsonNameValue GetJson() const override;
  virtual const std::string& base_name() const override { return base_name_; }

 private:
  std::string base_name_;
};

class TypeInfoVoid : public TypeInfoIncomplete {
 public:
  TypeInfoVoid() : TypeInfoIncomplete(0, "void", "void") {}
  virtual ~TypeInfoVoid() {}
};

class TypeInfoLabel : public TypeInfo {
 public:
  TypeInfoLabel(uint64_t id, const std::string& name, const std::string& base_name)
      : TypeInfo(id, kKindLabel, name, 0), base_name_(base_name) {}
  virtual ~TypeInfoLabel() {}

  virtual JsonNameValue GetJson() const override;
  virtual const std::string& base_name() const override { return base_name_; }

 private:
  std::string base_name_;
};

class TypeInfoBase : public TypeInfo {
 public:
  TypeInfoBase(uint64_t id,
               const std::string& name,
               uint64_t size_bits,
               const char* kind,
               bool is_signed)
      : TypeInfo(id, kind, name, size_bits), is_signed_(is_signed) {}
  virtual ~TypeInfoBase() {}

  virtual JsonNameValue GetJson() const override;

 private:
  bool is_signed_;
};

class TypeInfoArray : public TypeInfo {
 public:
  TypeInfoArray(uint64_t id,
                const std::string& name,
                uint64_t size_bits,
                const std::string& element_type)
      : TypeInfo(id, kKindArray, name, size_bits), element_type_(element_type) {}
  virtual ~TypeInfoArray() {}

  virtual JsonNameValue GetJson() const override;

 private:
  std::string element_type_;
};

class TypeInfoClassField {
 public:
  TypeInfoClassField() : offset_bits_(0) {}
  TypeInfoClassField(const std::string& name, const std::string& type_name, uint32_t offset_bits)
      : name_(name), type_name_(type_name), offset_bits_(offset_bits) {}

  TypeInfoClassField(TypeInfoClassField&& that) = default;
  TypeInfoClassField& operator=(TypeInfoClassField&& that) = default;

  const std::string& name() const { return name_; }
  const std::string& type_name() const { return type_name_; }
  uint64_t offset_bits() const { return offset_bits_; }

 private:
  std::string name_;
  std::string type_name_;
  uint64_t offset_bits_;

  friend bool operator!=(const TypeInfoClassField& one, const TypeInfoClassField& two);

  DISALLOW_COPY_AND_ASSIGN(TypeInfoClassField);
};

bool operator!=(const TypeInfoClassField& one, const TypeInfoClassField& two);

class TypeInfoClass : public TypeInfo {
 public:
  TypeInfoClass(uint64_t id,
                const char* kind,
                const std::string& name,
                uint64_t size_bits,
                const std::string& base_name)
      : TypeInfo(id, kind, name, size_bits), base_name_(base_name) {}
  virtual ~TypeInfoClass() {}

  void AddField(const std::string& name, const std::string& type_name, uint32_t offset_bits) {
    fields_.push_back(TypeInfoClassField(name, type_name, offset_bits));
  }
  void AddInheritance(const std::string& name) { inheritance_types_.push_back(name); }

  virtual bool EqualsTo(const TypeInfo* other) const override;
  virtual JsonNameValue GetJson() const override;
  virtual const std::string& base_name() const override { return base_name_; }

 private:
  std::string base_name_;
  std::vector<TypeInfoClassField> fields_;
  std::vector<std::string> inheritance_types_;
};

}  // namespace nogrod

#endif  // NOGROD_TYPE_INFO_H_
