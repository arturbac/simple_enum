// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum

#pragma once

#include <simple_enum/simple_enum.hpp>

#include <numeric>
#include <algorithm>
#include <iterator>
#include <cxx23/expected.h>
#include "detail/static_call_operator_prolog.h"

static_assert(cxx23::expected_api_version >= 4u, "simple_enum requires cxx23_expected 1.x, from 1.0.0");

namespace simple_enum::inline v2_0
  {
using cxx23::bad_expected_access;
using cxx23::expected;
using cxx23::in_place;
using cxx23::in_place_t;
using cxx23::unexpect;
using cxx23::unexpect_t;
using cxx23::unexpected;

namespace detail
  {
  template<bounded_enum enum_type>
  [[nodiscard]]
  constexpr auto sorted_indices() noexcept -> std::array<std::size_t, detail::enum_base_info_t<enum_type>::size()>
    {
    using enum_meta_info = detail::enum_meta_info_t<enum_type>;
    std::array<std::size_t, enum_meta_info::size()> indices;
    std::iota(indices.begin(), indices.end(), 0);
    std::sort(
      indices.begin(),
      indices.end(),
      [](std::size_t a, std::size_t b) noexcept -> bool
      { return enum_meta_info::meta_data[a] < enum_meta_info::meta_data[b]; }
    );
    return indices;
    }

  template<bounded_enum enum_type>
  struct enum_meta_info_sorted_indices_t
    {
    using enum_meta_info = detail::enum_meta_info_t<enum_type>;
    using indicies_array_type = std::array<std::size_t, enum_meta_info::size()>;
    using iterator = typename indicies_array_type::const_iterator;
    static constexpr indicies_array_type indices{sorted_indices<enum_type>()};
    };

  // optimised for small ranges like up to ~256 elements
  template<std::random_access_iterator Iterator, typename ValueType, typename CompareType>
  constexpr auto bound_leaning_lower_bound(
    Iterator first [[clang::lifetimebound]],
    Iterator last [[clang::lifetimebound]],
    ValueType const & v,
    CompareType less
  ) noexcept(noexcept(less(*first, v))) -> Iterator
    {
    if(first == last)
      return last;

    auto size = last - first;
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    auto middle = first + size / 2;

    if(less(*middle, v))
      {
      first = middle + 1;
      while(first < last && less(*(first + (last - first) / 2), v))
        first += (last - first) / 2 + 1;
      }
    else
      {
      last = middle;
      while(first < last && !less(*(first + (last - first) / 2), v))
        last = first + (last - first) / 2;
      }

    // Since ranges are small using linear search.
    for(; first < last; ++first)
      if(!less(*first, v))
        break;
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    return first;
    }

  template<bounded_enum EnumType>
  [[nodiscard]]
  constexpr auto lower_bound_search_indices(std::string_view target) noexcept ->
    typename detail::enum_meta_info_sorted_indices_t<EnumType>::iterator
    {
    using enum_meta_info = detail::enum_meta_info_t<EnumType>;
    using sorted_indices_type = detail::enum_meta_info_sorted_indices_t<EnumType>;

    auto comp = [&](std::size_t idx, std::string_view val) noexcept -> bool
    { return enum_meta_info::meta_data[idx].as_view() < val; };

    auto const last{sorted_indices_type::indices.end()};
    auto it{bound_leaning_lower_bound(sorted_indices_type::indices.begin(), last, target, comp)};
    if(
      it != last and (not enum_meta_info::meta_data[*it].is_valid or enum_meta_info::meta_data[*it].as_view() != target)
    )
      it = last;
    return it;
    }

  }  // namespace detail

enum struct enum_cast_error
  {
  invalid_cast
  };

consteval auto adl_enum_bounds(enum_cast_error)
  {
  using enum enum_cast_error;
  return simple_enum::adl_info{invalid_cast, invalid_cast};
  }

template<bounded_enum enum_type>
struct enum_cast_t
  {
  [[nodiscard]]
  static_call_operator constexpr auto operator()(std::string_view value) static_call_operator_const noexcept
    -> cxx23::expected<std::remove_const_t<enum_type>, enum_cast_error>
    {
    using enum_meta_info = detail::enum_meta_info_t<enum_type>;
    using underlying_type = std::underlying_type_t<enum_type>;
    using sorted_indices_type = detail::enum_meta_info_sorted_indices_t<enum_type>;
    auto it{detail::lower_bound_search_indices<enum_type>(value)};
    if(it != sorted_indices_type::indices.end())
      return static_cast<enum_type>(underlying_type(*it) + enum_meta_info::first_index());
    return cxx23::unexpected{enum_cast_error::invalid_cast};
    }
  };

/**
 * @brief Provides compile or runtime conversion from `std::string_view` to enum values.
 *
 * `enum_cast_t` is designed for converting string representations of enumeration values back to their
 * corresponding enum types.
 *
 * ## Error Handling
 * If the string does not match any enumeration value, `enum_cast_t` returns
 * `unexpected{enum_cast_error::invalid_cast}`, indicating the conversion failure.
 *
 * ## Usage
 * The operator() attempts to convert a `std::string_view` to the specified enum type, returning a
 * `expected<enum_type, enum_cast_error>`:
 * - On success, it returns the enum value corresponding to the given string.
 * - On failure, it returns an error indicating an invalid cast.
 *
 * ## Example
 *
 * @code{.cpp}
 * enum class my_enum { value1, value2, value3 };
 *
 * consteval auto adl_enum_bounds(my_enum)
 *  { return simple_enum::adl_info{my_enum::value1, my_enum::value3}; }
 *
 * auto result = enum_cast<my_enum>("value2");
 * if(result) {
 *     my_enum e = result.value();
 *     // Use the enum value
 * } else {
 *     // Handle the invalid cast
 * }
 * @endcode
 */
template<bounded_enum enum_type>
inline constexpr enum_cast_t<enum_type> enum_cast{};

  }  // namespace simple_enum::inline v2_0

#include "detail/static_call_operator_epilog.h"
