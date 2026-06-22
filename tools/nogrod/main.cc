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

#include <getopt.h>
#include <stdio.h>
#include <iostream>
#include <string>

#include <json/json.h>

#include "dwarf_parser.h"

void usage(const char* argv0) {
  printf("usage: %s [-f|--filter <filter_file>] <path_to_elf_file>\n", argv0);
}

int main(int argc, char* argv[]) {
  std::string filter_filename;

  struct option options[] = {
      {"filter", required_argument, nullptr, 'f'},
      {nullptr, 0, nullptr, 0},
  };

  int opt;
  while ((opt = getopt_long(argc, argv, "f:", options, nullptr)) != -1) {
    switch (opt) {
      case 'f':
        filter_filename = optarg;
        break;
      default:
        usage(argv[0]);
        return 1;
    }
  }

  if (optind >= argc) {
    usage(argv[0]);
    return 1;
  }

  std::string elf_filename = argv[optind];

  Json::Value root;
  nogrod::ProcessDwarf(elf_filename, filter_filename, &root);

  Json::StreamWriterBuilder builder;
  builder["commentStyle"] = "None";
  builder["indentation"] = "  ";
  std::unique_ptr<Json::StreamWriter> writer(builder.newStreamWriter());
  writer->write(root, &std::cout);
  std::cout << std::endl;

  return 0;
}
