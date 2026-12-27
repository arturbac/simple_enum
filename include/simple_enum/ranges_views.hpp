// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/simple_enum.hpp>
#include <simple_enum/detail/enum_position.hpp>
#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/fixed_underlying_type.hpp>
#include <simple_enum/concepts/last_without_successor.hpp>
#include <compare>
#include <iterator>
#include <ranges>
#include <utility>
#include <type_traits>

namespace simple_enum::inline v1_0::detail
  {
template<bounded_enum enumeration>
class enum_view_iterator
  {
public:
  using iterator_category = std::random_access_iterator_tag;
  using value_type = enumeration;
  using difference_type = std::ptrdiff_t;
  using pointer = enumeration const *;
  // by value, iterator owns the value so returning reference would dangle in std::reverse_iterator
  using reference = enumeration;

private:
  // the state past_the_end_ costs memory and a comparison, so only an enumeration that needs it has it
  using position_t = std::conditional_t<
    concepts::last_without_successor<enumeration>,
    enum_position_past_the_end_t<enumeration>,
    enum_position_t<enumeration>>;

  position_t position_{};

public:
  constexpr enum_view_iterator() noexcept = default;

  constexpr explicit enum_view_iterator(enumeration current) noexcept : position_{current} {}

  constexpr auto operator*() const noexcept -> reference { return position_.current_; }

  constexpr auto operator->() const noexcept [[clang::lifetimebound]] -> pointer { return &position_.current_; }

  constexpr auto operator++() noexcept [[clang::lifetimebound]] -> enum_view_iterator &
    {
    position_.next();
    return *this;
    }

  constexpr auto operator++(int) noexcept -> enum_view_iterator
    {
    enum_view_iterator tmp = *this;
    ++(*this);
    return tmp;
    }

  constexpr auto operator--() noexcept [[clang::lifetimebound]] -> enum_view_iterator &
    {
    position_.previous();
    return *this;
    }

  constexpr auto operator--(int) noexcept -> enum_view_iterator
    {
    enum_view_iterator tmp = *this;
    --(*this);
    return tmp;
    }

  constexpr auto operator+=(difference_type n) noexcept [[clang::lifetimebound]] -> enum_view_iterator &
    {
    position_.advance(n);
    return *this;
    }

  constexpr auto operator-=(difference_type n) noexcept [[clang::lifetimebound]] -> enum_view_iterator &
    {
    position_.advance(-n);
    return *this;
    }

  [[nodiscard]]
  friend constexpr auto operator+(enum_view_iterator it, difference_type n) noexcept -> enum_view_iterator
    { return it += n; }

  [[nodiscard]]
  friend constexpr auto operator+(difference_type n, enum_view_iterator it) noexcept -> enum_view_iterator
    { return it += n; }

  [[nodiscard]]
  friend constexpr auto operator-(enum_view_iterator it, difference_type n) noexcept -> enum_view_iterator
    { return it -= n; }

  constexpr auto operator-(enum_view_iterator const & other) const noexcept -> difference_type
    { return position_.distance_from(other.position_); }

  constexpr auto operator[](difference_type n) const noexcept -> reference { return *(*this + n); }

  constexpr auto operator<=>(enum_view_iterator const & other) const noexcept -> std::strong_ordering
    { return position_ <=> other.position_; }

  constexpr auto operator==(enum_view_iterator const & other) const noexcept -> bool = default;
  };
  }  // namespace simple_enum::inline v1_0::detail

namespace simple_enum::inline v1_0
  {

/// The values from first to last that are inside of the bounds of the enumeration; empty when there are none or when
/// last is before first.
template<bounded_enum enumeration>
class enum_view : public std::ranges::view_interface<enum_view<enumeration>>
  {
public:
  // the values are stored and changed, so without const
  using value_type = std::remove_const_t<enumeration>;
  using iterator = detail::enum_view_iterator<value_type>;

private:
  using info_type = detail::enum_base_info_t<value_type>;

  value_type first_;
  value_type last_;

  [[nodiscard]]
  static constexpr auto is_less(enumeration left, enumeration right) noexcept -> bool
    { return std::to_underlying(left) < std::to_underlying(right); }

  // without an underlying type the value before the only one may be outside of the range of the enumeration; 0 is
  // inside of the range of every such enumeration, so the value before one that is greater than 0 is inside too
  // the comparison stands only for a type without an underlying type, which is never bool
  [[nodiscard]]
  static consteval auto needs_end_comparison() noexcept -> bool
    {
    if constexpr(concepts::fixed_underlying_type<value_type>)
      return false;
    else
      return info_type::first() == info_type::last() and std::to_underlying(info_type::first()) <= 0;
    }

  static constexpr bool end_compares{needs_end_comparison()};

public:
  constexpr enum_view() noexcept : first_{info_type::first()}, last_{info_type::last()} {}

  /// An empty view is stored as last_ = first_ - 1, so end() is begin() without a comparison; only for end_compares
  /// last_ stays and end() compares.
  constexpr enum_view(enumeration first, enumeration last) noexcept :
      first_{is_less(first, info_type::first()) ? info_type::first() : first},
      last_{is_less(info_type::last(), last) ? info_type::last() : last}
    {
    if constexpr(not end_compares)
      {
      if(is_less(last_, first_))
        {
        // ++ from the last value sets the end flag instead of going to first_, so first_ moves to the last value
        if constexpr(concepts::last_without_successor<value_type>)
          if(is_less(info_type::last(), first_))
            first_ = info_type::last();
        last_ = detail::shifted(first_, -1);
        }
      }
    }

  constexpr auto begin() const noexcept -> iterator { return iterator(first_); }

  constexpr auto end() const noexcept -> iterator
    {
    if constexpr(end_compares)
      if(is_less(last_, first_))
        return begin();

    iterator it{last_};
    ++it;
    return it;
    }
  };

template<typename enumeration>
enum_view(enumeration) -> enum_view<enumeration>;

template<typename enumeration>
enum_view(enumeration, enumeration) -> enum_view<enumeration>;

/**
 * @brief Returns a view over all enumeration values for bounded enumerations.
 *
 * This function object is designed to work specifically with bounded enumerations,
 * which are enumerations where the range of valid values is explicitly defined.
 * It utilizes `enum_view` to provide a range-based view over the entire collection
 * of enumeration values, facilitating iteration and other range-based operations.
 *
 * Usage example:
 * @code
 * enum class Color { Red, Green, Blue, first = Red, last = Blue };
 *
 * auto color_values = enum_enumerations<Color>();
 * for (auto enum_value : color_values) {
 *     std::cout << int(enum_value) << std::endl;
 * }
 * @endcode
 */
template<bounded_enum enumeration>
inline constexpr auto enum_enumerations = []() { return enum_view<enumeration>{}; };

/**
 * @brief Constructs a transform view over all values of a bounded enumeration, converting each to its string
 * representation.
 *
 * This function object creates a view that iterates over all possible values of a bounded enumeration
 * and transforms each value into its corresponding string name. This is facilitated by combining `enum_view` with
 * `std::views::transform` and the `enum_name` function. It is designed for bounded enumerations, which are enumerations
 * with explicitly defined bounds, typically via `first` and `last` enumerators.
 *
 * Example Usage:
 * @code
 * enum class Color { Red, Green, Blue, first = Red, last = Blue };
 *
 * // Assuming enum_name is a function that converts Color values to their string representations
 * auto color_names{ enum_names<Color>() };
 * for (auto color_name : color_names) {
 *     std::cout << color_name << std::endl; // Outputs the string representation of each Color value
 * }
 * @endcode
 */
template<bounded_enum enumeration>
inline constexpr auto enum_names = []() { return enum_view<enumeration>{} | std::views::transform(enum_name); };

template<typename enumeration>
constexpr auto begin(enum_view<enumeration> const & v) -> typename enum_view<enumeration>::iterator
  { return v.begin(); }

template<typename enumeration>
constexpr auto end(enum_view<enumeration> const & v) -> typename enum_view<enumeration>::iterator
  { return v.end(); }

  }  // namespace simple_enum::inline v1_0

namespace std::ranges
  {

template<typename enumeration>
inline constexpr bool enable_borrowed_range<simple_enum::enum_view<enumeration>> = true;

  }  // namespace std::ranges
