// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/simple_enum.hpp>
#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/enum_concept.hpp>
#include <simple_enum/concepts/last_without_successor.hpp>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <type_traits>

// The position of enum_view_iterator. Both types have the same operations, so the iterator is written once.
namespace simple_enum::inline v1_1::detail
  {
/// The arithmetic is unsigned: it has no overflow for any underlying type.
template<concepts::enum_concept enumeration>
[[nodiscard]]
constexpr auto shifted(enumeration value, std::ptrdiff_t n) noexcept -> enumeration
  {
  using underlying_type = std::underlying_type_t<enumeration>;
  return static_cast<enumeration>(
    underlying_type(std::uint64_t(simple_enum::detail::to_underlying(value)) + std::uint64_t(n))
  );
  }

template<concepts::enum_concept enumeration>
[[nodiscard]]
constexpr auto distance_between(enumeration from, enumeration to) noexcept -> std::ptrdiff_t
  {
  return std::ptrdiff_t(
    std::uint64_t(simple_enum::detail::to_underlying(to)) - std::uint64_t(simple_enum::detail::to_underlying(from))
  );
  }

/// Only the value: the end of a view is the value after the last one.
template<concepts::bounded_enum enumeration>
struct enum_position_t
  {
  enumeration current_{};

  constexpr void next() noexcept { advance(1); }

  constexpr void previous() noexcept { advance(-1); }

  constexpr void advance(std::ptrdiff_t n) noexcept { current_ = shifted(current_, n); }

  [[nodiscard]]
  constexpr auto distance_from(enum_position_t const & other) const noexcept -> std::ptrdiff_t
    { return distance_between(other.current_, current_); }

  constexpr auto operator<=>(enum_position_t const & other) const noexcept -> std::strong_ordering
    { return simple_enum::detail::to_underlying(current_) <=> simple_enum::detail::to_underlying(other.current_); }

  constexpr auto operator==(enum_position_t const & other) const noexcept -> bool = default;
  };

/// The value after the last one may not exist, so it is never made: the end of the enumeration is {last, true}.
/// It is correct for every bounded_enum and needed for last_without_successor: std::conditional_t names both types.
template<concepts::bounded_enum enumeration>
struct enum_position_past_the_end_t
  {
  static constexpr enumeration first{enum_base_info_t<enumeration>::first()};
  static constexpr enumeration last{enum_base_info_t<enumeration>::last()};

  enumeration current_{};
  bool past_the_end_{};

  constexpr void next() noexcept
    {
    if(current_ == last)
      past_the_end_ = true;
    else
      current_ = shifted(current_, 1);
    }

  constexpr void previous() noexcept
    {
    if(past_the_end_)
      past_the_end_ = false;
    else
      current_ = shifted(current_, -1);
    }

  constexpr void advance(std::ptrdiff_t n) noexcept
    {
    // it + 0 == it also for an empty view that starts after the last bound, which the position below would move; only
    // enum_view with end_compares (no underlying type, one value inside of the bounds) keeps such a view
    if(n == 0)
      return;
    std::ptrdiff_t const position{distance_between(first, current_) + std::ptrdiff_t(past_the_end_) + n};
    past_the_end_ = position - 1 == distance_between(first, last);
    current_ = past_the_end_ ? last : shifted(first, position);
    }

  [[nodiscard]]
  constexpr auto distance_from(enum_position_past_the_end_t const & other) const noexcept -> std::ptrdiff_t
    {
    return distance_between(other.current_, current_) + std::ptrdiff_t(past_the_end_)
           - std::ptrdiff_t(other.past_the_end_);
    }

  constexpr auto operator<=>(enum_position_past_the_end_t const & other) const noexcept -> std::strong_ordering
    {
    auto const order{
      simple_enum::detail::to_underlying(current_) <=> simple_enum::detail::to_underlying(other.current_)
    };
    return std::is_neq(order) ? order : int(past_the_end_) <=> int(other.past_the_end_);
    }

  constexpr auto operator==(enum_position_past_the_end_t const & other) const noexcept -> bool = default;
  };
  }  // namespace simple_enum::inline v1_1::detail
