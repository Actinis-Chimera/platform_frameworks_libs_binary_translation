/*
 * Copyright (C) 2018 The Android Open Source Project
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

#include <elf.h>

#include <fstream>
#include <iostream>
#include <map>
#include <optional>
#include <queue>
#include <string>

#include <sys/param.h>

#include "dwarf_constants.h"
#include "dwarf_info.h"
#include "dwarf_parser.h"
#include "elf_reader.h"
#include "type_info.h"

#include <berberis/base/algorithm.h>
#include <berberis/base/stringprintf.h>
#include <json/json.h>

namespace {

using berberis::StringPrintf;
using namespace nogrod;

void usage(const char* argv0) {
  printf("usage: %s [--filter=<path_to_filter_file>] <path_to_elf_file>\n", argv0);
}

__attribute__((__noreturn__)) void error(const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  va_end(ap);
  fprintf(stderr, "\n");
  exit(1);
}

void warning(const char* fmt, ...) {
  va_list ap;
  va_start(ap, fmt);
  vfprintf(stderr, fmt, ap);
  va_end(ap);
  fprintf(stderr, "\n");
}

// TODO: This method does not provide necessary guarantees for being able to
// compare anonymous types by name.
//
// * There are number of situation where a type does not have a name
// * 1. There are anonymous function pointers
// * 2. Unnamed unions and structs inside other unions or structs
// The current approach is to use global counter.
//
// Note that there is no guarantee that these names are going to be same for
// a library compiled on different architectures.

bool ReadFileToStringVector(const char* name, std::vector<std::string>* lines) {
  std::ifstream fs(name);
  if (!fs.is_open()) {
    return false;
  }
  std::string line;
  while (std::getline(fs, line)) {
    lines->push_back(line);
  }
  return true;
}

}  // namespace

int main(int argc, const char** argv) {
  const char* elf_file_name = nullptr;
  const char* filter_file_name = nullptr;

  if (argc == 2) {
    elf_file_name = argv[1];
  } else if (argc == 3 && strncmp(argv[1], "--filter=", 9) == 0) {
    filter_file_name = argv[1] + 9;
    elf_file_name = argv[2];
  } else {
    usage(argv[0]);
    return 0;
  }

  std::string error_msg;

  std::unique_ptr<nogrod::ElfFile> elf_file = nogrod::ElfFile::Load(elf_file_name, &error_msg);

  if (!elf_file) {
    error("Error loading elf-file \"%s\": %s", elf_file_name, error_msg.c_str());
  }

  std::vector<std::string> names;

  if (filter_file_name) {
    if (!ReadFileToStringVector(filter_file_name, &names)) {
      error("Error reading symbols from \"%s\"", filter_file_name);
    }
  } else {
    if (!elf_file->ReadExportedSymbols(&names, &error_msg)) {
      error("Error reading exported symbols from \"%s\": %s", elf_file_name, error_msg.c_str());
    }
  }

  std::unique_ptr<nogrod::DwarfInfo> dwarf_info = elf_file->ReadDwarfInfo(&error_msg);
  if (!dwarf_info) {
    error("Error loading dwarf_info from \"%s\": %s", elf_file_name, error_msg.c_str());
  }

  // map: type id (offset) -> type
  std::unordered_map<uint64_t, std::unique_ptr<TypeInfo>> types;

  // map: symbol name -> type id (offset)
  std::map<std::string, uint64_t> symbols;

  for (const auto& name : names) {
    const nogrod::DwarfDie* die = FindBestDie(dwarf_info.get(), name);
    if (die == nullptr) {
      warning("Couldn't find compatible DIE for %s - skipping...", name.c_str());
      continue;
    }

    if (die->tag() == DW_TAG_subprogram || die->tag() == DW_TAG_label) {
      const TypeInfo* subprogram_type = ParseDie(die, nullptr, dwarf_info.get(), &types);
      symbols[name] = subprogram_type->id();
    } else if (die->tag() == DW_TAG_variable) {
      auto variable_type_die = GetAtTypeDie(die, dwarf_info.get());
      const TypeInfo* variable_type = ParseDie(variable_type_die, die, dwarf_info.get(), &types);
      symbols[name] = variable_type->id();
    } else {  // Something else
      // TODO(random-googler): parse something else meaningfully...
      ParseDie(die, nullptr, dwarf_info.get(), &types);
    }
  }

  Json::Value root(Json::objectValue);
  Json::Value symbols_json(Json::objectValue);
  for (const auto& symbol : symbols) {
    auto& type_name = types[symbol.second]->name();
    symbols_json[symbol.first]["type"] = type_name;
  }

  root["symbols"] = symbols_json;

  // Sort types by name.
  std::map<std::string, std::vector<const TypeInfo*>> types_by_name;
  for (auto& elem : types) {
    const TypeInfo* type_info = elem.second.get();
    const std::string& name = type_info->name();
    std::vector<const TypeInfo*>& types_list = types_by_name[name];
    // Remove duplicate types.
    bool type_info_exists = berberis::ContainsIf(
        types_list, [type_info](const TypeInfo* element) { return element->EqualsTo(type_info); });
    if (!type_info_exists) {
      types_list.push_back(type_info);
    }
  }

  // Second pass
  for (auto& entry : types_by_name) {
    auto& types = entry.second;
    if (types.size() == 1) {
      continue;
    }

    // Remove incomplete types
    // TODO: Improve this by removing all types referencing the incomplete type.
    // Once it is done the next step (removing modifiers and arrays with size=0)
    // can be removed as well.
    types.erase(
        std::remove_if(types.begin(),
                       types.end(),
                       [](const TypeInfo* element) { return element->kind() == kKindIncomplete; }),
        types.end());

    // Remove modifier and array types with size = 0
    // TODO: This is mostly correct, see TODO above for details.
    types.erase(std::remove_if(types.begin(),
                               types.end(),
                               [](const TypeInfo* element) {
                                 return (IsModifierType(element) || IsArrayType(element)) &&
                                        element->size() == 0;
                               }),
                types.end());

    if (types.size() != 1) {
      error_unsuccessful_dedup(entry.first, types);
    }
  }

  Json::Value types_json(Json::objectValue);
  for (const auto& type : types_by_name) {
    auto json_with_name = type.second[0]->GetJson();
    types_json[json_with_name.name()] = json_with_name.value();
  }

  root["types"] = types_json;

  Json::StreamWriterBuilder factory;
  std::unique_ptr<Json::StreamWriter> const json_writer(factory.newStreamWriter());
  json_writer->write(root, &std::cout);

  return 0;
}
