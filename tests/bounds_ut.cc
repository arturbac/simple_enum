// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/enum_bitfield.h>
#include <simple_enum/enum_cast.hpp>
#include <simple_enum/enum_index.hpp>
#include <simple_enum/indexed_access.hpp>
#include <simple_enum/ranges_views.hpp>
#endif
#include "simple_enum_tests.hpp"
#include <algorithm>
#include <array>
#include <concepts>
#include <cstdint>
#include <ranges>

// Everything that uses the bounds accepts an enumeration with bounds and rejects one without them.
namespace bounds_test
  {
enum struct bounded_e : uint8_t
  {
  v1,
  v2
  };

consteval auto adl_enum_bounds(bounded_e) { return simple_enum::adl_info{bounded_e::v1, bounded_e::v2}; }

enum struct unbounded_e : uint8_t
  {
  v1,
  v2
  };

enum struct only_first_e : uint8_t
  {
  v1,
  v2,
  first = v1
  };

enum struct only_last_e : uint8_t
  {
  v1,
  v2,
  last = v2
  };

template<typename type>
concept has_enum_name = std::invocable<simple_enum::enum_name_t, type>;

template<typename type>
concept has_enum_index = std::invocable<simple_enum::enum_index_t, type>;

template<typename type>
concept has_value_check = std::invocable<simple_enum::is_valid_enumeration_value_t, type>;

template<typename type>
concept has_enum_cast = requires { typename simple_enum::enum_cast_t<type>; };

template<typename type>
concept has_index_to_enumeration = requires { typename simple_enum::emum_index_to_enumeration_t<type>; };

template<typename type>
concept has_index_check = requires { typename simple_enum::is_valid_enumeration_index_t<type>; };

template<typename type>
concept has_enum_size = requires { typename simple_enum::enum_size_t<type>; };

template<typename type>
concept has_size_function = requires { simple_enum::enum_size<type>(); };

template<typename type>
concept has_value_at_index = requires { simple_enum::enum_value_at_index<type>(0U); };

template<typename type>
concept has_name_at_index = requires { simple_enum::enum_name_at_index<type>(0U); };

template<typename type>
concept has_lower_limit = requires { simple_enum::limits::min<type>(); };

template<typename type>
concept has_upper_limit = requires { simple_enum::limits::max<type>(); };

template<typename type>
concept has_enum_enumerations = requires { simple_enum::enum_enumerations<type>(); };

template<typename type>
concept has_enum_names = requires { simple_enum::enum_names<type>(); };

template<typename type>
concept has_enum_view = requires { typename simple_enum::enum_view<type>; };

template<typename type>
concept has_enum_bitfield = requires { typename simple_enum::enum_bitfield_t<type>; };

template<typename type>
concept has_everything
  = has_enum_name<type> and has_enum_index<type> and has_value_check<type> and has_enum_cast<type>
    and has_index_to_enumeration<type> and has_index_check<type> and has_enum_size<type> and has_size_function<type>
    and has_value_at_index<type> and has_name_at_index<type> and has_lower_limit<type> and has_upper_limit<type>
    and has_enum_enumerations<type> and has_enum_names<type> and has_enum_view<type> and has_enum_bitfield<type>;

template<typename type>
concept has_anything
  = has_enum_name<type> or has_enum_index<type> or has_value_check<type> or has_enum_cast<type>
    or has_index_to_enumeration<type> or has_index_check<type> or has_enum_size<type> or has_size_function<type>
    or has_value_at_index<type> or has_name_at_index<type> or has_lower_limit<type> or has_upper_limit<type>
    or has_enum_enumerations<type> or has_enum_names<type> or has_enum_view<type> or has_enum_bitfield<type>;

static_assert(has_everything<bounded_e>);
static_assert(has_everything<bounded_e const>);
static_assert(not has_anything<unbounded_e>);
static_assert(not has_anything<only_first_e>);
static_assert(not has_anything<only_last_e>);
static_assert(not has_anything<int>);

// adl_info deduces its argument from the constructors with two or three arguments; one argument constructs nothing
template<typename type>
concept adl_info_from_one = requires(type e) { simple_enum::adl_info{e}; };

static_assert(
  std::same_as<decltype(simple_enum::adl_info{bounded_e::v1, bounded_e::v2}), simple_enum::adl_info<bounded_e>>
);
static_assert(
  std::same_as<decltype(simple_enum::adl_info{bounded_e::v1, bounded_e::v2, true}), simple_enum::adl_info<bounded_e>>
);
static_assert(not adl_info_from_one<bounded_e>);

// const does not change the values, the names and the bits; the view has the same iterator
static_assert(std::ranges::view<simple_enum::enum_view<bounded_e const>>);
static_assert(std::ranges::random_access_range<simple_enum::enum_view<bounded_e const>>);
static_assert(
  std::ranges::equal(simple_enum::enum_enumerations<bounded_e const>(), std::array{bounded_e::v1, bounded_e::v2})
);
static_assert(std::ranges::equal(simple_enum::enum_names<bounded_e const>(), std::array{"v1"sv, "v2"sv}));
static_assert(simple_enum::enum_cast<bounded_e const>("v2").value() == bounded_e::v2);
static_assert(simple_enum::emum_index_to_enumeration<bounded_e const>(1).value() == bounded_e::v2);
static_assert(simple_enum::enum_value_at_index<bounded_e const>(1) == bounded_e::v2);
static_assert(simple_enum::enum_name_at_index<bounded_e const>(1) == "v2");
static_assert(simple_enum::is_valid_enumeration_index_v<bounded_e const>(1));
static_assert(simple_enum::enum_size_v<bounded_e const> == 2);

consteval auto bitfield_of_const() -> bool
  {
  simple_enum::enum_bitfield_t<bounded_e const> bits{bounded_e::v2};
  bits.set_values(bounded_e::v1, bounded_e::v2);
  bits[bounded_e::v1] = false;
  return bits[bounded_e::v2] and not bits.at(bounded_e::v1) and std::ranges::equal(bits, std::array{bounded_e::v2});
  }

static_assert(bitfield_of_const());

// the name of the enumeration itself needs no bounds
static_assert(simple_enum::enumeration_name_v<unbounded_e> == "unbounded_e");
  }  // namespace bounds_test

auto main() -> int
  {
  "names inside and outside of the bounds"_test = []
  {
    using bounds_test::bounded_e;
    expect(simple_enum::enum_name(bounded_e::v2) == "v2"sv) << simple_enum::enum_name(bounded_e::v2);
    expect(simple_enum::enum_name(static_cast<bounded_e>(2)).empty()) << "a value outside of the bounds has a name";
  };
  }
