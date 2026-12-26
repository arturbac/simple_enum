// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/ranges_views.hpp>
#endif
#include "simple_enum_tests.hpp"
#include "enum_view_model.hpp"
#include <array>
#include <concepts>
#include <cstdint>
#include <limits>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

// Every value of an enumeration is in its view, also when the value after the last one does not exist.
namespace view_test
  {
namespace concepts = simple_enum::concepts;
namespace ranges = std::ranges;
namespace views = std::views;

enum struct bool_e : bool
  {
  no,
  yes
  };

consteval auto adl_enum_bounds(bool_e) { return simple_enum::adl_info{bool_e::no, bool_e::yes}; }

enum struct bool_first_only_e : bool
  {
  no
  };

consteval auto adl_enum_bounds(bool_first_only_e)
  { return simple_enum::adl_info{bool_first_only_e::no, bool_first_only_e::no}; }

enum struct byte_e : std::uint8_t
  {
  v0 = 0,
  v255 = 255
  };

consteval auto adl_enum_bounds(byte_e) { return simple_enum::adl_info{byte_e::v0, byte_e::v255}; }

enum struct signed_byte_e : std::int8_t
  {
  lowest = -128,
  largest = 127
  };

consteval auto adl_enum_bounds(signed_byte_e)
  { return simple_enum::adl_info{signed_byte_e::lowest, signed_byte_e::largest}; }

enum struct int64_e : std::int64_t
  {
  v1 = std::numeric_limits<std::int64_t>::max() - 2,
  v2,
  v3
  };

consteval auto adl_enum_bounds(int64_e) { return simple_enum::adl_info{int64_e::v1, int64_e::v3}; }

enum struct uint64_e : std::uint64_t
  {
  v1 = std::numeric_limits<std::uint64_t>::max() - 2,
  v2,
  v3
  };

consteval auto adl_enum_bounds(uint64_e) { return simple_enum::adl_info{uint64_e::v1, uint64_e::v3}; }

// without an underlying type the values are only 0 to 3
enum unfixed_e
  {
  unfixed_0,
  unfixed_1,
  unfixed_2,
  unfixed_3
  };

consteval auto adl_enum_bounds(unfixed_e) { return simple_enum::adl_info{unfixed_0, unfixed_3}; }

// the values are only -4 to 3
enum unfixed_signed_e
  {
  unfixed_m4 = -4,
  unfixed_p3 = 3
  };

consteval auto adl_enum_bounds(unfixed_signed_e) { return simple_enum::adl_info{unfixed_m4, unfixed_p3}; }

enum struct plain_e : std::uint8_t
  {
  v1 = 1,
  v2,
  v3
  };

consteval auto adl_enum_bounds(plain_e) { return simple_enum::adl_info{plain_e::v1, plain_e::v3}; }

enum struct int_e
  {
  v1 = -2,
  v5 = 2
  };

consteval auto adl_enum_bounds(int_e) { return simple_enum::adl_info{int_e::v1, int_e::v5}; }

// one value below the largest one
enum struct byte_254_e : std::uint8_t
  {
  v253 = 253,
  v254
  };

consteval auto adl_enum_bounds(byte_254_e) { return simple_enum::adl_info{byte_254_e::v253, byte_254_e::v254}; }

// enumerators before and behind the bounds
enum struct with_outside_e : std::uint8_t
  {
  below = 0,
  v1 = 2,
  v2,
  v3,
  far = 10
  };

consteval auto adl_enum_bounds(with_outside_e) { return simple_enum::adl_info{with_outside_e::v1, with_outside_e::v3}; }

enum unfixed_with_outside_e
  {
  unfixed_below = 0,
  unfixed_v1 = 2,
  unfixed_v2,
  unfixed_v3,
  unfixed_far = 10
  };

consteval auto adl_enum_bounds(unfixed_with_outside_e) { return simple_enum::adl_info{unfixed_v1, unfixed_v3}; }

// the values are only 0 to 3, so the value before the only one inside of the bounds does not exist
enum unfixed_single_e
  {
  unfixed_single_0,
  unfixed_single_2 = 2
  };

consteval auto adl_enum_bounds(unfixed_single_e) { return simple_enum::adl_info{unfixed_single_0, unfixed_single_0}; }

// the values are only 0 to 3, and the value before the only one inside of the bounds exists: end() does not compare
enum unfixed_single_above_e
  {
  unfixed_above_0,
  unfixed_above_2 = 2
  };

consteval auto adl_enum_bounds(unfixed_single_above_e)
  { return simple_enum::adl_info{unfixed_above_2, unfixed_above_2}; }

enum struct unbounded_e : bool
  {
  no,
  yes
  };

static_assert(concepts::fixed_underlying_type<bool_e>);
static_assert(concepts::fixed_underlying_type<int_e>);
static_assert(concepts::fixed_underlying_type<weak::weak_typed_e>);
static_assert(not concepts::fixed_underlying_type<unfixed_e>);
static_assert(not concepts::fixed_underlying_type<int>);

static_assert(concepts::last_without_successor<bool_e>);
static_assert(concepts::last_without_successor<byte_e>);
static_assert(concepts::last_without_successor<signed_byte_e>);
static_assert(concepts::last_without_successor<int64_e>);
static_assert(concepts::last_without_successor<uint64_e>);
static_assert(concepts::last_without_successor<unfixed_e>);
static_assert(concepts::last_without_successor<unfixed_signed_e>);
static_assert(not concepts::last_without_successor<bool_first_only_e>);
static_assert(not concepts::last_without_successor<byte_254_e>);
static_assert(not concepts::last_without_successor<plain_e>);
static_assert(not concepts::last_without_successor<int_e>);
static_assert(not concepts::last_without_successor<weak::weak_typed_e>);
static_assert(not concepts::last_without_successor<unbounded_e>);
static_assert(not concepts::last_without_successor<int>);

template<typename enumeration>
using iterator_t = ranges::iterator_t<simple_enum::enum_view<enumeration>>;

// only an enumeration that needs the state pays for it
static_assert(sizeof(iterator_t<plain_e>) == sizeof(plain_e));
static_assert(sizeof(iterator_t<int_e>) == sizeof(int_e));
static_assert(sizeof(iterator_t<byte_254_e>) == sizeof(byte_254_e));
static_assert(sizeof(iterator_t<bool_e>) == 2 * sizeof(bool_e));
static_assert(sizeof(iterator_t<uint64_e>) == 2 * sizeof(uint64_e));

template<typename enumeration>
concept complete_view
  = std::random_access_iterator<iterator_t<enumeration>> and ranges::common_range<simple_enum::enum_view<enumeration>>
    and ranges::sized_range<simple_enum::enum_view<enumeration>>
    and ranges::borrowed_range<simple_enum::enum_view<enumeration>>
    and std::same_as<decltype(std::declval<iterator_t<enumeration> const &>().operator->()), enumeration const *>;

static_assert(complete_view<bool_e>);
static_assert(complete_view<unfixed_e>);
static_assert(complete_view<plain_e>);

/// Consecutive values from first, made without the library.
template<typename enumeration, std::size_t size>
[[nodiscard]]
consteval auto values_from(std::int64_t first) -> std::array<enumeration, size>
  {
  std::array<enumeration, size> values{};
  ranges::transform(
    views::iota(std::int64_t{}, std::int64_t{size}),
    values.begin(),
    [first](std::int64_t offset) { return static_cast<enumeration>(first + offset); }
  );
  return values;
  }

inline constexpr std::array bool_values{bool_e::no, bool_e::yes};
inline constexpr std::array int64_values{int64_e::v1, int64_e::v2, int64_e::v3};
inline constexpr std::array uint64_values{uint64_e::v1, uint64_e::v2, uint64_e::v3};
inline constexpr std::array unfixed_values{unfixed_0, unfixed_1, unfixed_2, unfixed_3};
inline constexpr std::array plain_values{plain_e::v1, plain_e::v2, plain_e::v3};
inline constexpr std::array byte_254_values{byte_254_e::v253, byte_254_e::v254};
inline constexpr std::array bool_first_only_values{bool_first_only_e::no};
inline constexpr auto byte_values{values_from<byte_e, 256>(0)};
inline constexpr auto signed_byte_values{values_from<signed_byte_e, 256>(-128)};
inline constexpr auto unfixed_signed_values{values_from<unfixed_signed_e, 8>(-4)};
inline constexpr auto int_values{values_from<int_e, 5>(-2)};

/// All states and events.
template<auto const & values>
[[nodiscard]]
constexpr auto failure_of_all(ranges::input_range auto const & distances) -> std::optional<enum_view_model::failure_t>
  {
  using enumeration = ranges::range_value_t<decltype(values)>;
  return enum_view_model::find_failure(simple_enum::enum_view<enumeration>{}, std::span{values}, distances);
  }

template<auto const & values>
inline constexpr auto every_distance{views::iota(std::size_t{}, values.size() + 1)};

static_assert(not failure_of_all<bool_values>(every_distance<bool_values>));
static_assert(not failure_of_all<int64_values>(every_distance<int64_values>));
static_assert(not failure_of_all<uint64_values>(every_distance<uint64_values>));
static_assert(not failure_of_all<unfixed_values>(every_distance<unfixed_values>));
static_assert(not failure_of_all<unfixed_signed_values>(every_distance<unfixed_signed_values>));
static_assert(not failure_of_all<plain_values>(every_distance<plain_values>));
static_assert(not failure_of_all<byte_254_values>(every_distance<byte_254_values>));
static_assert(not failure_of_all<bool_first_only_values>(every_distance<bool_first_only_values>));
static_assert(not failure_of_all<int_values>(every_distance<int_values>));

template<auto const & values>
void expect_no_failure(ranges::input_range auto const & distances)
  {
  auto const failure{failure_of_all<values>(distances)};
  expect(not failure.has_value()) << "from position" << (failure ? failure->from.position : 0) << "event"
                                  << (failure ? simple_enum::enum_name(failure->event.kind) : std::string_view{})
                                  << "by" << (failure ? failure->event.by : 0);
  }

/// A view of a part of the values has its own end, also before the last value of the enumeration.
template<auto const & values>
[[nodiscard]]
constexpr auto failure_of_part(std::size_t first, std::size_t size) -> std::optional<enum_view_model::failure_t>
  {
  auto const part{std::span{values}.subspan(first, size)};
  return enum_view_model::find_failure(
    simple_enum::enum_view{part.front(), part.back()}, part, views::iota(std::size_t{}, size + 1)
  );
  }

/// The values of the view, at most 16: a view without an end does not stop the test.
template<typename enumeration>
[[nodiscard]]
auto values_of(simple_enum::enum_view<enumeration> view) -> std::vector<enumeration>
  {
  static constexpr std::size_t limit{16};
  std::vector<enumeration> values;
  for(auto it{view.begin()}; it != view.end() and values.size() != limit; ++it)
    values.emplace_back(*it);
  return values;
  }

/// The view from first to last has only the expected values, which are inside of the bounds.
template<typename enumeration>
void expect_view(enumeration first, enumeration last, std::vector<enumeration> const & expected)
  {
  simple_enum::enum_view<enumeration> const view{first, last};
  auto const values{values_of(view)};
  expect(values == expected) << "from" << std::to_underlying(first) << "to" << std::to_underlying(last) << "got"
                             << values.size() << "values, expected" << expected.size();
  expect(view.empty() == expected.empty() and std::cmp_equal(view.size(), expected.size()))
    << "from" << std::to_underlying(first) << "to" << std::to_underlying(last) << "size" << view.size();
  }

template<typename enumeration>
void expect_views_inside_of_the_bounds(
  enumeration below, enumeration v1, enumeration v2, enumeration v3, enumeration far
)
  {
  expect_view(v1, far, {v1, v2, v3});
  expect_view(v3, far, {v3});
  expect_view(below, v2, {v1, v2});
  expect_view(below, far, {v1, v2, v3});
  expect_view(far, far, {});
  expect_view(below, below, {});
  expect_view(v3, v1, {});
  expect_view(far, below, {});
  }

static_assert(ranges::size(simple_enum::enum_view{with_outside_e::v1, with_outside_e::far}) == 3);
static_assert(ranges::size(simple_enum::enum_view{unfixed_v1, unfixed_far}) == 3);
static_assert(ranges::empty(simple_enum::enum_view{unfixed_far, unfixed_far}));

/// The constructor stores an empty view so that end() without a comparison is begin().
template<typename enumeration>
[[nodiscard]]
consteval auto begin_is_end(enumeration first, enumeration last) -> bool
  {
  simple_enum::enum_view<enumeration> const view{first, last};
  return view.begin() == view.end();
  }

// the position with the value only
static_assert(begin_is_end(with_outside_e::v3, with_outside_e::v1));
static_assert(begin_is_end(with_outside_e::far, with_outside_e::below));
static_assert(begin_is_end(with_outside_e::below, with_outside_e::below));
static_assert(begin_is_end(with_outside_e::far, with_outside_e::far));
static_assert(begin_is_end(bool_first_only_e{true}, bool_first_only_e::no));
// the position with the end flag
static_assert(begin_is_end(unfixed_v3, unfixed_v1));
static_assert(begin_is_end(unfixed_far, unfixed_below));
static_assert(begin_is_end(unfixed_below, unfixed_below));
static_assert(begin_is_end(unfixed_far, unfixed_far));
static_assert(begin_is_end(bool_e::yes, bool_e::no));
static_assert(begin_is_end(byte_e::v255, byte_e::v0));
static_assert(begin_is_end(signed_byte_e::largest, signed_byte_e::lowest));
// end() compares: without an underlying type and with one value inside of the bounds
static_assert(begin_is_end(unfixed_single_2, unfixed_single_2));
// the only view that starts after the last bound: it + 0 and it - 0 stay where they are
inline constexpr simple_enum::enum_view after_single_view{static_cast<unfixed_single_e>(1), unfixed_single_2};
static_assert(ranges::empty(after_single_view) and ranges::size(after_single_view) == 0);
static_assert(after_single_view.begin() + 0 == after_single_view.begin());
static_assert(after_single_view.begin() - 0 == after_single_view.begin());
static_assert(after_single_view.end() - after_single_view.begin() == 0);
// one value greater than 0: the empty view is stored as last_ = first_ - 1, which clang checks against the range
static_assert(begin_is_end(unfixed_above_0, unfixed_above_0));
static_assert(begin_is_end(static_cast<unfixed_single_above_e>(3), unfixed_above_2));
static_assert(ranges::equal(simple_enum::enum_view<unfixed_single_above_e>{}, std::array{unfixed_above_2}));
static_assert(ranges::equal(simple_enum::enum_view<unfixed_single_e>{}, std::array{unfixed_single_0}));

// An empty view from the value right after the last bound: that value has no name, so only a cast makes it.
inline constexpr simple_enum::enum_view after_last_view{static_cast<unfixed_with_outside_e>(5), unfixed_far};
static_assert(ranges::empty(after_last_view));
static_assert(after_last_view.begin() + 0 == after_last_view.begin());
static_assert(after_last_view.begin() - 0 == after_last_view.begin());

static_assert(not failure_of_part<bool_values>(0, 1) and not failure_of_part<bool_values>(1, 1));
static_assert(not failure_of_part<unfixed_values>(1, 2) and not failure_of_part<unfixed_values>(1, 3));
// all states of 256 values need more steps than a compiler allows: both ends here, all of them in main
static_assert(not failure_of_part<byte_values>(0, 4) and not failure_of_part<byte_values>(252, 4));
static_assert(not failure_of_part<signed_byte_values>(0, 4) and not failure_of_part<signed_byte_values>(252, 4));
static_assert(ranges::size(simple_enum::enum_view<byte_e>{}) == 256);
static_assert(*(simple_enum::enum_view<byte_e>{}.begin() + 255) == byte_e::v255);
static_assert(simple_enum::enum_view<byte_e>{}.begin() + 256 == simple_enum::enum_view<byte_e>{}.end());
static_assert(ranges::size(simple_enum::enum_view<signed_byte_e>{}) == 256);
static_assert(*(simple_enum::enum_view<signed_byte_e>{}.end() - 256) == signed_byte_e::lowest);
static_assert(not failure_of_part<plain_values>(1, 1) and not failure_of_part<plain_values>(1, 2));
  }  // namespace view_test

auto main() -> int
  {
  using namespace view_test;

  "every state and event of the iterator"_test = []
  {
    expect_no_failure<bool_values>(every_distance<bool_values>);
    expect_no_failure<byte_values>(every_distance<byte_values>);
    expect_no_failure<signed_byte_values>(every_distance<signed_byte_values>);
    expect_no_failure<int64_values>(every_distance<int64_values>);
    expect_no_failure<uint64_values>(every_distance<uint64_values>);
    expect_no_failure<unfixed_values>(every_distance<unfixed_values>);
    expect_no_failure<unfixed_signed_values>(every_distance<unfixed_signed_values>);
    expect_no_failure<plain_values>(every_distance<plain_values>);
    expect_no_failure<byte_254_values>(every_distance<byte_254_values>);
    expect_no_failure<bool_first_only_values>(every_distance<bool_first_only_values>);
    expect_no_failure<int_values>(every_distance<int_values>);
  };

  "a view of a part of the values"_test = []
  {
    expect(not failure_of_part<byte_values>(0, 255).has_value()) << "0 to 254";
    expect(not failure_of_part<byte_values>(1, 255).has_value()) << "1 to 255";
    expect(not failure_of_part<unfixed_values>(0, 2).has_value()) << "0 to 1";
  };

  "a view with an end outside of the bounds"_test = []
  {
    using enum with_outside_e;
    expect_views_inside_of_the_bounds(below, v1, v2, v3, far);
    expect_views_inside_of_the_bounds(unfixed_below, unfixed_v1, unfixed_v2, unfixed_v3, unfixed_far);
  };

  "algorithms from the front and from the back"_test = []
  {
    expect(ranges::equal(simple_enum::enum_view<bool_e>{}, bool_values)) << "forward bool";
    expect(ranges::equal(simple_enum::enum_view<byte_e>{}, byte_values)) << "forward 0 to 255";
    expect(ranges::equal(simple_enum::enum_view<byte_e>{} | views::reverse, byte_values | views::reverse))
      << "backward 0 to 255";
    expect(ranges::equal(simple_enum::enum_view<unfixed_e>{} | views::reverse, unfixed_values | views::reverse))
      << "backward without an underlying type";
  };

  "names of the last value"_test = []
  {
    static constexpr std::array expected{"no"sv, "yes"sv};
    expect(ranges::equal(simple_enum::enum_names<bool_e>(), expected)) << "names of bool";
  };
  }
