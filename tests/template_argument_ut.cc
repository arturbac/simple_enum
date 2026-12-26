// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/enum_cast.hpp>
#include <simple_enum/simple_enum.hpp>
#endif
#include "simple_enum_tests.hpp"
#include <cstdint>
#include <string_view>

// The compiler prints the arguments of the enclosing template before the enumerator. They may hold the character that
// ends the text: ']' with clang and gcc, '>' with MSVC.
namespace template_argument_test
  {
struct plain_t
  {
  };

template<typename>
struct owner_t
  {
  // 1 is a hole
  enum struct inner_e : uint8_t
    {
    v0,
    v2 = 2,
    first = v0,
    last = v2
    };

  // 0 has no enumerator: the name of the type is read from a cast number
  enum struct from_one_e : uint8_t
    {
    v1 = 1,
    v2,
    first = v1,
    last = v2
    };
  };

template<typename argument>
consteval auto has_names() -> bool
  {
  using inner_e = owner_t<argument>::inner_e;
  using from_one_e = owner_t<argument>::from_one_e;
  return simple_enum::enum_name(inner_e::v0) == "v0" and simple_enum::enum_name(static_cast<inner_e>(1)).empty()
         and simple_enum::enum_name(inner_e::v2) == "v2" and simple_enum::enum_name(from_one_e::v2) == "v2"
         and simple_enum::enum_cast<inner_e>("v2").value() == inner_e::v2;
  }

template<typename argument>
consteval auto has_type_names() -> bool
  {
  return simple_enum::enumeration_name_v<typename owner_t<argument>::inner_e> == "inner_e"
         and simple_enum::enumeration_name_v<typename owner_t<argument>::from_one_e> == "from_one_e";
  }

static_assert(has_names<int>());
static_assert(has_names<plain_t>());
static_assert(has_names<int[3]>());
static_assert(has_names<owner_t<int[3]>>());
static_assert(has_names<owner_t<plain_t>::inner_e>());

static_assert(has_type_names<int>());
static_assert(has_type_names<plain_t>());
static_assert(has_type_names<int[3]>());
static_assert(has_type_names<owner_t<int[3]>>());
static_assert(has_type_names<owner_t<plain_t>::inner_e>());
  }  // namespace template_argument_test

auto main() -> int
  {
  "names at run time"_test = []
  {
    using inner_e = template_argument_test::owner_t<int[3]>::inner_e;
    expect(simple_enum::enum_name(inner_e::v2) == "v2"sv) << simple_enum::enum_name(inner_e::v2);
  };
  }
