// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <concepts>
#include <type_traits>
#include <utility>

namespace simple_enum::inline v0_9
  {
// defined in core.hpp
template<typename enumeration>
struct info;

template<typename enumeration>
struct adl_info;

namespace concepts
  {
  template<typename type>
  concept enum_concept = std::is_enum_v<type>;

  template<typename T>
  concept strong_enum = enum_concept<T> and not std::convertible_to<T, std::underlying_type_t<T>>;

  /// The function adl_enum_bounds found by ADL returns adl_info of the same enumeration.
  template<typename enumeration>
  concept has_valid_adl_enum_bounds = requires(enumeration e) {
    { adl_enum_bounds(e) } -> std::same_as<adl_info<enumeration>>;
  };

  template<typename T>
  concept lower_bounded_enum = enum_concept<T> and requires {
    { T::first } -> std::convertible_to<T>;
  };

  template<typename T>
  concept upper_bounded_enum = enum_concept<T> and requires {
    { T::last } -> std::convertible_to<T>;
  };

  /// The enumerators first and last are declared in the enumeration itself.
  template<typename T>
  concept internaly_bounded_enum = lower_bounded_enum<T> and upper_bounded_enum<T> and requires {
    requires std::to_underlying(T::last) >= std::to_underlying(T::first);
  };

  /// The template simple_enum::info is specialized for the enumeration.
  // clang-format off
  template<typename enumeration>
  concept has_info_specialization = requires {
    { info<enumeration>::first } -> std::convertible_to<decltype(info<enumeration>::last)>;
    { info<enumeration>::last } -> std::convertible_to<decltype(info<enumeration>::first)>;
    requires info<enumeration>::first <= info<enumeration>::last;
  };
  // clang-format on

  /// The bounds of the enumeration are declared in one of the three ways.
  template<typename enumeration>
  concept bounded_enum = has_valid_adl_enum_bounds<enumeration> or has_info_specialization<enumeration>
                         or internaly_bounded_enum<enumeration>;
  }  // namespace concepts

using concepts::bounded_enum;
using concepts::enum_concept;

namespace detail
  {
  using concepts::has_info_specialization;
  using concepts::has_valid_adl_enum_bounds;
  using concepts::internaly_bounded_enum;
  using concepts::lower_bounded_enum;
  using concepts::upper_bounded_enum;
  }  // namespace detail
  }  // namespace simple_enum::inline v0_9
