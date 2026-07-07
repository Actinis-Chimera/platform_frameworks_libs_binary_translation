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

namespace test_namespace {

// Base types
int global_int = 42;
float global_float = 3.14f;
bool global_bool = true;
char global_char = 'a';
unsigned char global_uchar = 'b';

// Typedef
typedef int MyInt;
MyInt global_my_int = 10;

// Pointers and references
int* global_int_ptr = &global_int;
int& global_int_ref = global_int;

int global_for_rref = 42;
int&& global_int_rref = static_cast<int&&>(global_for_rref);

// Modifiers
extern const int global_const_int = 100;
volatile int global_volatile_int = 200;
int* __restrict global_restrict_ptr = &global_int;
_Atomic int global_atomic_int = 42;

// Arrays
int global_array[10];
int global_matrix[3][4];

// Structs/Classes/Unions
struct SimpleStruct {
  int field_int;
  float field_float;
};
SimpleStruct global_struct;

class BaseClass {
 public:
  int base_field;
};

class DerivedClass : public BaseClass {
 public:
  float derived_float;
  SimpleStruct nested_struct;
};
DerivedClass global_derived;

union SimpleUnion {
  int union_int;
  float union_float;
};
SimpleUnion global_union;

int SimpleStruct::* global_ptr_to_member = &SimpleStruct::field_int;

// Unspecified type
decltype(nullptr) global_nullptr = nullptr;

// Functions (to generate subroutine types)
int TestFunction(float param1, char param2) {
  return static_cast<int>(param1) + param2;
}

void TestVariadicFunction(int param1, ...) {
  (void)param1;
}

int (*global_func_ptr)(float, char) = &TestFunction;

}  // namespace test_namespace
