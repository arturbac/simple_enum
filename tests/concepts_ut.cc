// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
// first, so that the header is checked without any other one before it
#include <simple_enum/concepts/last_without_successor.hpp>

// the header of the concept is the only one so far: a concept may not be false because another header is missing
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

#include <simple_enum/concepts/enumerator_after_last.hpp>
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

// the enumerator right after the last bound
enum struct with_count_e : uint8_t
  {
  v1,
  v2,
  count
  };

consteval auto adl_enum_bounds(with_count_e) { return simple_enum::adl_info{with_count_e::v1, with_count_e::v2}; }

enum struct negative_with_count_e : int8_t
  {
  v1 = -3,
  v2,
  count
  };

consteval auto adl_enum_bounds(negative_with_count_e)
  { return simple_enum::adl_info{negative_with_count_e::v1, negative_with_count_e::v2}; }

enum struct info_with_count_e : uint8_t
  {
  v1,
  v2,
  count
  };

enum struct internally_with_count_e : uint8_t
  {
  v1,
  v2,
  count,
  first = v1,
  last = v2
  };

// the order of the enumerators does not matter
enum struct wrong_last_e : uint8_t
  {
  v0 = 0,
  v2 = 2,
  v1 = 1
  };

consteval auto adl_enum_bounds(wrong_last_e) { return simple_enum::adl_info{wrong_last_e::v0, wrong_last_e::v1}; }

enum struct with_gap_e : uint8_t
  {
  v1,
  v2,
  far = 10
  };

consteval auto adl_enum_bounds(with_gap_e) { return simple_enum::adl_info{with_gap_e::v1, with_gap_e::v2}; }

enum struct up_to_largest_e : uint8_t
  {
  v1 = 254,
  v2
  };

consteval auto adl_enum_bounds(up_to_largest_e)
  { return simple_enum::adl_info{up_to_largest_e::v1, up_to_largest_e::v2}; }

enum struct bool_with_next_e : bool
  {
  no,
  yes
  };

consteval auto adl_enum_bounds(bool_with_next_e)
  { return simple_enum::adl_info{bool_with_next_e::no, bool_with_next_e::no}; }

// Without a given underlying type the range of the values follows from the enumerators.
enum unfixed_with_count_e
  {
  unfixed_count_v1,
  unfixed_count_v2,
  unfixed_count
  };

consteval auto adl_enum_bounds(unfixed_with_count_e)
  { return simple_enum::adl_info{unfixed_count_v1, unfixed_count_v2}; }

// the values are 0 to 3, 3 has no name
enum unfixed_part_e
  {
  unfixed_part_v1,
  unfixed_part_v2,
  unfixed_part_v3
  };

consteval auto adl_enum_bounds(unfixed_part_e) { return simple_enum::adl_info{unfixed_part_v1, unfixed_part_v3}; }

// the values are 0 to 1, 2 is not a value
enum unfixed_whole_e
  {
  unfixed_whole_v1,
  unfixed_whole_v2
  };

consteval auto adl_enum_bounds(unfixed_whole_e) { return simple_enum::adl_info{unfixed_whole_v1, unfixed_whole_v2}; }

struct owner_t
  {
  enum inner_e
    {
    v1,
    v2,
    count
    };

  friend consteval auto adl_enum_bounds(inner_e) { return simple_enum::adl_info{v1, v2}; }
  };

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
struct simple_enum::info<concepts_test::info_with_count_e>
  {
  static constexpr auto first{concepts_test::info_with_count_e::v1};
  static constexpr auto last{concepts_test::info_with_count_e::v2};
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

static_assert(concepts::value_of_enumeration<adl_bounded_e, 1>);
static_assert(concepts::value_of_enumeration<adl_bounded_e, 255>);
static_assert(concepts::value_of_enumeration<adl_bounded_e const, 1>);
static_assert(concepts::value_of_enumeration<unfixed_part_e, 3>);
static_assert(concepts::value_of_enumeration<unfixed_whole_e, 1>);
#ifdef __clang__
// gcc takes the cast from outside of the range as a constant expression
static_assert(not concepts::value_of_enumeration<unfixed_part_e, 4>);
static_assert(not concepts::value_of_enumeration<unfixed_part_e, -1>);
static_assert(not concepts::value_of_enumeration<unfixed_whole_e, 2>);
#endif
static_assert(not concepts::value_of_enumeration<int, 1>);
static_assert(not concepts::value_of_enumeration<not_enum_t, 1>);

static_assert(concepts::enumerator_after_last<with_count_e>);
static_assert(concepts::enumerator_after_last<with_count_e const>);
static_assert(concepts::enumerator_after_last<info_with_count_e>);
static_assert(concepts::enumerator_after_last<internally_with_count_e>);
static_assert(concepts::enumerator_after_last<negative_with_count_e>);
static_assert(concepts::enumerator_after_last<wrong_last_e>);
static_assert(concepts::enumerator_after_last<bool_with_next_e>);
static_assert(concepts::enumerator_after_last<unfixed_with_count_e>);
static_assert(concepts::enumerator_after_last<owner_t::inner_e>);
static_assert(not concepts::enumerator_after_last<adl_bounded_e>);
static_assert(not concepts::enumerator_after_last<info_bounded_e>);
static_assert(not concepts::enumerator_after_last<internally_bounded_e>);
static_assert(not concepts::enumerator_after_last<weak_e>);
static_assert(not concepts::enumerator_after_last<with_gap_e>);
static_assert(not concepts::enumerator_after_last<up_to_largest_e>);
static_assert(not concepts::enumerator_after_last<unfixed_part_e>);
static_assert(not concepts::enumerator_after_last<unfixed_whole_e>);
static_assert(not concepts::enumerator_after_last<unbounded_e>);
static_assert(not concepts::enumerator_after_last<int>);

// such an enumeration has bounds, using them is an error: tests/compile_fail/enumerator_after_last.cc
static_assert(concepts::bounded_enum<with_count_e>);

// the bounds of a const enumeration are those of the enumeration, whatever the way they are declared
static_assert(simple_enum::limits::min<adl_bounded_e const>() == adl_bounded_e::v1);
static_assert(simple_enum::limits::max<adl_bounded_e const>() == adl_bounded_e::v2);
static_assert(simple_enum::limits::min<info_bounded_e const>() == info_bounded_e::v1);
static_assert(simple_enum::limits::max<info_bounded_e const>() == info_bounded_e::v2);
static_assert(simple_enum::limits::min<internally_bounded_e const>() == internally_bounded_e::v1);
static_assert(simple_enum::limits::max<internally_bounded_e const>() == internally_bounded_e::v2);

// the names also available in the namespaces simple_enum and simple_enum::detail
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
