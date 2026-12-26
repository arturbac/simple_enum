// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/enum_index.hpp>
#endif
#include "simple_enum_tests.hpp"
#include <cstdint>
#include <limits>
#include <type_traits>

using simple_enum::emum_index_to_enumeration;
using simple_enum::enum_index;
using simple_enum::enum_index_error;
using simple_enum::enum_size_v;
using simple_enum::is_valid_enumeration_index_v;
using simple_enum::is_valid_enumeration_value_v;

enum struct E1 : uint8_t
  {
  _1,
  _2,
  _3,
  _4,
  _5,
  first = _1,
  last = _5
  };

enum struct E2 : uint8_t
  {
  _1 = 10,
  _2,
  _3,
  _4,
  _5,
  first = _1,
  last = _5
  };

enum struct E3 : int8_t
  {
  _1 = -3,
  _2,  // -2 ix1
  _3,  // -1 ix2
  _4,  // 0 ix3
  // _5, hole in enum ix4
  _6 = 2,  // 2 ix5
  first = _1,
  last = _6
  };

// the last value is the largest one of a signed type, so last + 1 does not exist
enum struct int_max_e : int
  {
  v1 = std::numeric_limits<int>::max() - 2,
  v2,
  v3,
  first = v1,
  last = v3
  };

enum struct int64_max_e : std::int64_t
  {
  v1 = std::numeric_limits<std::int64_t>::max() - 2,
  v2,
  v3,
  first = v1,
  last = v3
  };

// the difference between a value outside of the bounds and a negative first one does not fit into the signed type
enum struct int_negative_e : int
  {
  v1 = -1,
  v2,
  first = v1,
  last = v2
  };

enum struct int64_negative_e : std::int64_t
  {
  v1 = -1,
  v2,
  first = v1,
  last = v2
  };

template<typename enumeration>
inline constexpr auto largest_value{
  static_cast<enumeration>(std::numeric_limits<std::underlying_type_t<enumeration>>::max())
};

template<typename enumeration>
inline constexpr auto lowest_value{
  static_cast<enumeration>(std::numeric_limits<std::underlying_type_t<enumeration>>::min())
};

static_assert(is_valid_enumeration_value_v(int_negative_e::v2));
static_assert(not is_valid_enumeration_value_v(largest_value<int_negative_e>));
static_assert(not is_valid_enumeration_value_v(lowest_value<int_negative_e>));
static_assert(is_valid_enumeration_value_v(int64_negative_e::v2));
static_assert(not is_valid_enumeration_value_v(largest_value<int64_negative_e>));
static_assert(not is_valid_enumeration_value_v(lowest_value<int64_negative_e>));

static_assert(enum_size_v<int_max_e> == 3);
static_assert(enum_size_v<int64_max_e> == 3);
static_assert(enum_index(int_max_e::v3).value() == 2);
static_assert(enum_index(int64_max_e::v3).value() == 2);
static_assert(emum_index_to_enumeration<int_max_e>(2).value() == int_max_e::v3);
static_assert(emum_index_to_enumeration<int64_max_e>(2).value() == int64_max_e::v3);
static_assert(emum_index_to_enumeration<int_max_e>(3).error() == enum_index_error::out_of_range);
static_assert(emum_index_to_enumeration<int64_max_e>(3).error() == enum_index_error::out_of_range);

static_assert(enum_size_v<E> == 16);
static_assert(enum_size_v<strong_typed> == 3);
static_assert(enum_size_v<E1> == 5);
static_assert(enum_size_v<E2> == 5);
static_assert(enum_size_v<E3> == 6);

static_assert(emum_index_to_enumeration<E3>(0).value() == E3::_1);
static_assert(emum_index_to_enumeration<E3>(2).value() == E3::_3);
static_assert(emum_index_to_enumeration<E3>(5).value() == E3::_6);
static_assert(emum_index_to_enumeration<E3>(15).error() == enum_index_error::out_of_range);

static_assert(simple_enum::consteval_enum_index<E3::_1>() == 0);
static_assert(simple_enum::consteval_enum_index<E3::_6>() == 5);

// index must not be narrowed to underlying type before range check
enum struct int8_e : std::int8_t
  {
  v0,
  v1,
  v2,
  first = v0,
  last = v2
  };

enum struct uint8_e : std::uint8_t
  {
  v0,
  v1,
  v2,
  first = v0,
  last = v2
  };

static_assert(emum_index_to_enumeration<int8_e>(2).value() == int8_e::v2);
static_assert(emum_index_to_enumeration<int8_e>(3).error() == enum_index_error::out_of_range);
static_assert(emum_index_to_enumeration<int8_e>(200).error() == enum_index_error::out_of_range);
static_assert(emum_index_to_enumeration<uint8_e>(256).error() == enum_index_error::out_of_range);
static_assert(emum_index_to_enumeration<uint8_e>(257).error() == enum_index_error::out_of_range);

static_assert(is_valid_enumeration_index_v<E3>(0));
static_assert(is_valid_enumeration_index_v<E3>(1));
static_assert(is_valid_enumeration_index_v<E3>(5));
// static_assert(not is_valid_enumeration_index_v<E3>(4));
static_assert(not is_valid_enumeration_index_v<E3>(7));

int main()
  {
  // auto data{ simple_enum::detail::enum_meta_info_t<E3>::meta_data};
  expect(not is_valid_enumeration_index_v<E3>(4));

  (void)is_valid_enumeration_index_v<E3>(4);

  "enum_index valid"_test = []
  {
    using std::to_underlying;

    expect(eq(enum_index(lorem_ipsum_short::eu).value(), to_underlying(lorem_ipsum_short::eu)));
    expect(eq(enum_index(lorem_ipsum_short::adipiscing).value(), to_underlying(lorem_ipsum_short::adipiscing)));
    expect(eq(enum_index(lorem_ipsum_short::exercitation).value(), to_underlying(lorem_ipsum_short::exercitation)));

    expect(eq(enum_index(weak::weak_typed_e::v2).value(), 1u));
    expect(eq(enum_index(test::subnamespace::example_3_e::v2).value(), 1u));
#ifndef SIMPLE_ENUM_CXX_MODULE
      {
      using mf = simple_enum::detail::enum_meta_info_t<weak::weak_typed_e>;
      static_assert(static_cast<weak::weak_typed_e>(mf::first_index()) == weak::v1);
      static_assert(static_cast<weak::weak_typed_e>(mf::last_index()) == weak::v3);
      }
#endif
  };

  "enum_index out_of_range"_test = []
  {
    using std::to_underlying;
    auto out_of_range_value = static_cast<lorem_ipsum_short>(to_underlying(lorem_ipsum_short::last) + 1);
    expect(enum_index(out_of_range_value).error() == enum_index_error::out_of_range);
  };
  }

