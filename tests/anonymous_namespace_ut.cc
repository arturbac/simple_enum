// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/enum_bitfield.h>
#include <simple_enum/enum_cast.hpp>
#include <simple_enum/enum_index.hpp>
#include <simple_enum/simple_enum.hpp>
#include <simple_enum/concepts/enumerator_after_last.hpp>
#endif
#include "simple_enum_tests.hpp"
#include <cstdint>

// Clang prints the names of these enumerations with a '(' in front: (anonymous namespace)::strong_e::v1. No named
// namespace may enclose them, then the text would start with its name.
namespace
  {
// 2 is a hole
enum struct strong_e : uint8_t
  {
  v0,
  v1,
  v3 = 3
  };

consteval auto adl_enum_bounds(strong_e) { return simple_enum::adl_info{strong_e::v0, strong_e::v3}; }

enum weak_e : int8_t
  {
  weak_v0 = -1,
  weak_v2 = 1
  };

consteval auto adl_enum_bounds(weak_e) { return simple_enum::adl_info{weak_v0, weak_v2}; }

enum struct with_count_e : uint8_t
  {
  v0,
  v1,
  count
  };

consteval auto adl_enum_bounds(with_count_e) { return simple_enum::adl_info{with_count_e::v0, with_count_e::v1}; }

template<typename>
struct owner_t
  {
  enum struct inner_e : uint8_t
    {
    v0,
    v2 = 2,
    first = v0,
    last = v2
    };
  };

using inner_e = owner_t<strong_e>::inner_e;

static_assert(simple_enum::enum_name(strong_e::v0) == "v0");
static_assert(simple_enum::enum_name(strong_e::v1) == "v1");
static_assert(simple_enum::enum_name(static_cast<strong_e>(2)).empty());
static_assert(simple_enum::enum_name(strong_e::v3) == "v3");
static_assert(simple_enum::enum_name(weak_v0) == "weak_v0");
static_assert(simple_enum::enum_name(static_cast<weak_e>(0)).empty());
static_assert(simple_enum::enum_name(weak_v2) == "weak_v2");
static_assert(simple_enum::enum_name(inner_e::v0) == "v0");
static_assert(simple_enum::enum_name(static_cast<inner_e>(1)).empty());
static_assert(simple_enum::enum_name(inner_e::v2) == "v2");

static_assert(simple_enum::enum_cast<strong_e>("v3").value() == strong_e::v3);
static_assert(not simple_enum::enum_cast<strong_e>("").has_value());

static_assert(simple_enum::is_valid_enumeration_value_v(strong_e::v3));
static_assert(not simple_enum::is_valid_enumeration_value_v(static_cast<strong_e>(2)));

static_assert(simple_enum::concepts::enumerator_after_last<with_count_e>);
static_assert(not simple_enum::concepts::enumerator_after_last<strong_e>);
static_assert(not simple_enum::concepts::enumerator_after_last<weak_e>);
  }  // namespace

auto main() -> int
  {
  "a bitfield keeps the values and ignores the hole"_test = []
  {
    simple_enum::enum_bitfield_t<strong_e> bits{strong_e::v1};
    bits[strong_e::v3] = true;
    bits[static_cast<strong_e>(2)] = true;
    expect(eq(int(bits.bits_), 0b1010)) << "expected only the bits of v1 and v3";
    expect(bits[strong_e::v1] and bits[strong_e::v3]) << "a written value reads as false";
    expect(not bits[static_cast<strong_e>(2)]) << "a value without a name has a bit";
  };
  }
