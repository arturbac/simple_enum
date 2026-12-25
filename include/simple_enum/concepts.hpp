// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <concepts>
#include <limits>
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

  // clang-format off
  /// The enumerators first and last are declared in the enumeration itself.
  template<typename T>
  concept internaly_bounded_enum = enum_concept<T> and requires {
    { T::first } -> std::same_as<T>;
    { T::last } -> std::same_as<T>;
    requires std::to_underlying(T::last) >= std::to_underlying(T::first);
  };

  /// The template simple_enum::info is specialized for the enumeration.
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

namespace detail
  {
  // defined in simple_enum.hpp
  template<concepts::bounded_enum enum_type>
  struct enum_base_info_t;
  }  // namespace detail

namespace concepts
  {
  // clang-format off
  /// The underlying type is given, so every value of it is a value of the enumeration.
  template<typename enumeration>
  concept fixed_underlying_type = enum_concept<enumeration> and requires { enumeration{0}; };

  /// The value after the last declared one may not exist: the last one is the largest value of the underlying type, or
  /// the type is not given and the range of the enumeration is not known.
  template<typename enumeration>
  concept last_without_successor = bounded_enum<enumeration>
    and (not fixed_underlying_type<enumeration>
         or std::to_underlying(detail::enum_base_info_t<enumeration>::last())
              == std::numeric_limits<std::underlying_type_t<enumeration>>::max());
  // clang-format on
  }  // namespace concepts

using concepts::bounded_enum;
using concepts::enum_concept;

namespace detail
  {
  using concepts::has_info_specialization;
  using concepts::has_valid_adl_enum_bounds;
  using concepts::internaly_bounded_enum;
  }  // namespace detail
  }  // namespace simple_enum::inline v0_9
