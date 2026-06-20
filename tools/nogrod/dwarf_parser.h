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

#ifndef NOGROD_DWARF_PARSER_H_
#define NOGROD_DWARF_PARSER_H_

#include <memory>
#include <string>
#include <unordered_map>

#include "dwarf_info.h"
#include "type_info.h"

namespace nogrod {

const DwarfDie* FindBestDie(const DwarfInfo* dwarf_info, const std::string& name);

const TypeInfo* ParseDie(const DwarfDie* die,
                         const DwarfDie* referenced_by,
                         const DwarfInfo* dwarf_info,
                         std::unordered_map<uint64_t, std::unique_ptr<TypeInfo>>* types);

const DwarfDie* GetAtTypeDie(const DwarfDie* die, const DwarfInfo* info);

bool IsModifierType(const TypeInfo* type);
bool IsArrayType(const TypeInfo* type);

__attribute__((__noreturn__)) void error_unsuccessful_dedup(
    const std::string& type_name,
    const std::vector<const TypeInfo*>& types);

}  // namespace nogrod

#endif  // NOGROD_DWARF_PARSER_H_
