// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
// first, so that the header is checked without any other one before it
#include <simple_enum/concepts.hpp>

// concepts.hpp is the only header so far: a concept may not be false because another header is missing
namespace concepts_alone
  {
enum struct full_e : bool
  {
  no,
  yes,
  first = no,
  last = yes
  };

enum struct part_e : bool
  {
  no,
  first = no,
  last = no
  };

static_assert(simple_enum::concepts::last_without_successor<full_e>);
static_assert(not simple_enum::concepts::last_without_successor<part_e>);
  }  // namespace concepts_alone
#endif
#include "simple_enum_tests.hpp"
#include <cstdint>

namespace concepts = simple_enum::concepts;

namespace concepts_test
  {
enum struct adl_bounded_e : uint8_t
  {
  v1,
  v2
  };

consteval auto adl_enum_bounds(adl_bounded_e) { return simple_enum::adl_info{adl_bounded_e::v1, adl_bounded_e::v2}; }

enum struct info_bounded_e : uint8_t
  {
  v1,
  v2
  };

enum struct info_reversed_e : uint8_t
  {
  v1,
  v2
  };

enum struct internally_bounded_e : uint8_t
  {
  v1,
  v2,
  first = v1,
  last = v2
  };

enum struct internally_reversed_e : uint8_t
  {
  v1,
  v2,
  first = v2,
  last = v1
  };

enum struct only_first_e : uint8_t
  {
  v1,
  first = v1
  };

enum struct only_last_e : uint8_t
  {
  v1,
  last = v1
  };

enum struct unbounded_e : uint8_t
  {
  v1,
  v2
  };

// the function returns bounds of another enumeration
enum struct wrong_result_e : uint8_t
  {
  v1,
  v2
  };

consteval auto adl_enum_bounds(wrong_result_e) { return simple_enum::adl_info{adl_bounded_e::v1, adl_bounded_e::v2}; }

enum struct adl_reversed_e : uint8_t
  {
  v1,
  v2
  };

consteval auto adl_enum_bounds(adl_reversed_e) { return simple_enum::adl_info{adl_reversed_e::v2, adl_reversed_e::v1}; }

enum struct adl_single_e : uint8_t
  {
  v1
  };

consteval auto adl_enum_bounds(adl_single_e) { return simple_enum::adl_info{adl_single_e::v1, adl_single_e::v1}; }

// the bounds in simple_enum::info are not values of the enumeration
enum struct info_of_numbers_e : uint8_t
  {
  v1,
  v2
  };

enum struct info_of_another_e : uint8_t
  {
  v1,
  v2
  };

enum struct info_of_mixed_e : uint8_t
  {
  v1,
  v2
  };

enum weak_e
  {
  weak_v1,
  weak_v2
  };

consteval auto adl_enum_bounds(weak_e) { return simple_enum::adl_info{weak_v1, weak_v2}; }

struct not_enum_t
  {
  static constexpr int first{1};
  static constexpr int last{2};
  };

// not an enumeration, although simple_enum::info is specialized for it
struct not_enum_with_info_t
  {
  };
  }  // namespace concepts_test

template<>
struct simple_enum::info<concepts_test::info_bounded_e>
  {
  static constexpr auto first{concepts_test::info_bounded_e::v1};
  static constexpr auto last{concepts_test::info_bounded_e::v2};
  };

template<>
struct simple_enum::info<concepts_test::info_reversed_e>
  {
  static constexpr auto first{concepts_test::info_reversed_e::v2};
  static constexpr auto last{concepts_test::info_reversed_e::v1};
  };

template<>
struct simple_enum::info<concepts_test::info_of_numbers_e>
  {
  static constexpr int first{0};
  static constexpr int last{1};
  };

template<>
struct simple_enum::info<concepts_test::info_of_another_e>
  {
  static constexpr auto first{concepts_test::info_bounded_e::v1};
  static constexpr auto last{concepts_test::info_bounded_e::v2};
  };

template<>
struct simple_enum::info<concepts_test::info_of_mixed_e>
  {
  static constexpr auto first{concepts_test::info_of_mixed_e::v1};
  static constexpr auto last{concepts_test::info_bounded_e::v2};
  };

template<>
struct simple_enum::info<concepts_test::not_enum_with_info_t>
  {
  static constexpr int first{1};
  static constexpr int last{2};
  };

namespace concepts_test
  {
static_assert(concepts::enum_concept<unbounded_e>);
static_assert(concepts::enum_concept<weak_e>);
static_assert(not concepts::enum_concept<int>);
static_assert(not concepts::enum_concept<not_enum_t>);

static_assert(concepts::strong_enum<unbounded_e>);
static_assert(not concepts::strong_enum<weak_e>);
static_assert(not concepts::strong_enum<int>);
static_assert(not concepts::strong_enum<not_enum_t>);

static_assert(concepts::has_valid_adl_enum_bounds<adl_bounded_e>);
static_assert(concepts::has_valid_adl_enum_bounds<weak_e>);
static_assert(not concepts::has_valid_adl_enum_bounds<wrong_result_e>);
static_assert(concepts::has_valid_adl_enum_bounds<adl_bounded_e const>);
static_assert(concepts::has_valid_adl_enum_bounds<adl_single_e>);
static_assert(not concepts::has_valid_adl_enum_bounds<adl_reversed_e>);
static_assert(not concepts::has_valid_adl_enum_bounds<internally_bounded_e>);
static_assert(not concepts::has_valid_adl_enum_bounds<int>);

static_assert(concepts::has_info_specialization<info_bounded_e>);
static_assert(concepts::has_info_specialization<info_bounded_e const>);
static_assert(not concepts::has_info_specialization<info_reversed_e>);
static_assert(not concepts::has_info_specialization<info_of_numbers_e>);
static_assert(not concepts::has_info_specialization<info_of_another_e>);
static_assert(not concepts::has_info_specialization<info_of_mixed_e>);
static_assert(not concepts::has_info_specialization<not_enum_with_info_t>);
static_assert(not concepts::has_info_specialization<adl_bounded_e>);
static_assert(not concepts::has_info_specialization<int>);

static_assert(concepts::internaly_bounded_enum<internally_bounded_e>);
static_assert(concepts::internaly_bounded_enum<internally_bounded_e const>);
static_assert(not concepts::internaly_bounded_enum<internally_reversed_e>);
static_assert(not concepts::internaly_bounded_enum<only_first_e>);
static_assert(not concepts::internaly_bounded_enum<only_last_e>);
static_assert(not concepts::internaly_bounded_enum<not_enum_t>);

static_assert(concepts::bounded_enum<adl_bounded_e>);
static_assert(concepts::bounded_enum<info_bounded_e>);
static_assert(concepts::bounded_enum<internally_bounded_e>);
static_assert(concepts::bounded_enum<weak_e>);
static_assert(concepts::bounded_enum<adl_bounded_e const>);
static_assert(concepts::bounded_enum<info_bounded_e const>);
static_assert(concepts::bounded_enum<internally_bounded_e const>);
static_assert(not concepts::bounded_enum<unbounded_e>);
static_assert(not concepts::bounded_enum<unbounded_e const>);
static_assert(not concepts::bounded_enum<adl_reversed_e>);
static_assert(not concepts::bounded_enum<info_of_numbers_e>);
static_assert(not concepts::bounded_enum<info_of_another_e>);
static_assert(not concepts::bounded_enum<info_of_mixed_e>);
static_assert(not concepts::bounded_enum<not_enum_with_info_t>);
static_assert(not concepts::bounded_enum<wrong_result_e>);
static_assert(not concepts::bounded_enum<info_reversed_e>);
static_assert(not concepts::bounded_enum<internally_reversed_e>);
static_assert(not concepts::bounded_enum<only_first_e>);
static_assert(not concepts::bounded_enum<only_last_e>);
static_assert(not concepts::bounded_enum<int>);
static_assert(not concepts::bounded_enum<not_enum_t>);

// the bounds of a const enumeration are those of the enumeration, whatever the way they are declared
static_assert(simple_enum::limits::min<adl_bounded_e const>() == adl_bounded_e::v1);
static_assert(simple_enum::limits::max<adl_bounded_e const>() == adl_bounded_e::v2);
static_assert(simple_enum::limits::min<info_bounded_e const>() == info_bounded_e::v1);
static_assert(simple_enum::limits::max<info_bounded_e const>() == info_bounded_e::v2);
static_assert(simple_enum::limits::min<internally_bounded_e const>() == internally_bounded_e::v1);
static_assert(simple_enum::limits::max<internally_bounded_e const>() == internally_bounded_e::v2);

// the names used before the header concepts.hpp
static_assert(simple_enum::enum_concept<unbounded_e> and not simple_enum::enum_concept<int>);
static_assert(simple_enum::bounded_enum<adl_bounded_e> and not simple_enum::bounded_enum<unbounded_e>);
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(simple_enum::detail::has_valid_adl_enum_bounds<adl_bounded_e>);
static_assert(simple_enum::detail::has_info_specialization<info_bounded_e>);
static_assert(simple_enum::detail::internaly_bounded_enum<internally_bounded_e>);
#endif

template<concepts::bounded_enum enumeration>
consteval auto accepted(enumeration) -> bool
  { return true; }

template<typename type>
consteval auto accepted(type) -> bool
  { return false; }
  }  // namespace concepts_test

auto main() -> int
  {
  "bounded_enum selects an overload"_test = []
  {
    using namespace concepts_test;
    expect(accepted(adl_bounded_e::v1)) << "bounds from adl_enum_bounds are not recognized";
    expect(not accepted(unbounded_e::v1)) << "an enumeration without bounds is accepted";
  };
  }
