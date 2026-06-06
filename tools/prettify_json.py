#!/usr/bin/env python3
#
# Copyright (C) 2023 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
#

import json
import sys


def main(argv):
  if len(argv) < 2 or argv[1] == '-h' or argv[1] == '--help':
    print('usage: prettify_json [-i] file...')
    return 0

  if argv[1] == '-i':
    edit_in_place = True
    file_names = argv[2:]
  else:
    edit_in_place = False
    file_names = argv[1:]

  for file_name in file_names:
    with open(file_name) as file:
      v = json.load(file)

    s = json.dumps(v, indent=2, sort_keys=True)

    if edit_in_place:
      with open(file_name, 'w') as file:
        file.write(s)
    else:
      print(s)

  return 0


if __name__ == '__main__':
  sys.exit(main(sys.argv))
