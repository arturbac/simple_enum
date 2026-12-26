// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <concepts>
#include <limits>
#include <string_view>
#include <type_traits>
#include <utility>

namespace simple_enum::inline v1_0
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

  // clang-format off
  /// The function adl_enum_bounds found by ADL returns adl_info of the same enumeration, with first <= last.
  template<typename enumeration>
  concept has_valid_adl_enum_bounds = enum_concept<enumeration> and requires(enumeration e) {
    { adl_enum_bounds(e) } -> std::same_as<adl_info<std::remove_const_t<enumeration>>>;
    requires std::to_underlying(adl_enum_bounds(enumeration{}).first)
               <= std::to_underlying(adl_enum_bounds(enumeration{}).last);
  };

  /// The enumerators first and last are declared in the enumeration itself, with first <= last.
  template<typename T>
  concept internaly_bounded_enum = enum_concept<T> and requires {
    { T::first } -> std::same_as<std::remove_const_t<T>>;
    { T::last } -> std::same_as<std::remove_const_t<T>>;
    requires std::to_underlying(T::first) <= std::to_underlying(T::last);
  };

  /// The template simple_enum::info is specialized for the enumeration with its own values, with first <= last.
  template<typename enumeration>
  concept has_info_specialization = enum_concept<enumeration> and requires {
    requires std::same_as<decltype(info<std::remove_const_t<enumeration>>::first), enumeration const>;
    requires std::same_as<decltype(info<std::remove_const_t<enumeration>>::last), enumeration const>;
    requires std::to_underlying(info<std::remove_const_t<enumeration>>::first)
               <= std::to_underlying(info<std::remove_const_t<enumeration>>::last);
  };
  // clang-format on

  /// The bounds of the enumeration are declared in one of the three ways. Every way accepts the same types: an
  /// enumeration, also const, whose bounds are its own values in the right order.
  template<typename enumeration>
  concept bounded_enum = has_valid_adl_enum_bounds<enumeration> or has_info_specialization<enumeration>
                         or internaly_bounded_enum<enumeration>;
  }  // namespace concepts

namespace detail
  {
  /// The bounds from the enumerators first and last.
  template<concepts::internaly_bounded_enum enumeration>
  struct internal_bounds_t
    {
    static constexpr auto first{enumeration::first};
    static constexpr auto last{enumeration::last};
    };

  /// The only place with the order of the three ways of declaring the bounds.
  template<concepts::bounded_enum enumeration>
  consteval auto get_meta_info()
    {
    if constexpr(concepts::has_valid_adl_enum_bounds<enumeration>)
      return adl_enum_bounds(enumeration{});
    else if constexpr(concepts::has_info_specialization<enumeration>)
      return info<std::remove_const_t<enumeration>>{};
    else
      return internal_bounds_t<enumeration>{};
    }
  }  // namespace detail

namespace concepts
  {
  // clang-format off
  /// The underlying type is given, so every value of it is a value of the enumeration.
  template<typename enumeration>
  concept fixed_underlying_type = enum_concept<enumeration> and requires { enumeration{0}; };

  /// The number is a value of the enumeration, also without an enumerator. Without a given underlying type the range of
  /// the values follows from the enumerators, and a cast from outside of it is not a constant expression; gcc accepts it.
  template<typename enumeration, auto number>
  concept value_of_enumeration = enum_concept<enumeration>
    and requires { typename std::integral_constant<enumeration, static_cast<enumeration>(number)>; };

  /// The value after the last declared one may not exist: the last one is the largest value of the underlying type, or
  /// the type is not given and the range of the enumeration is not known.
  template<typename enumeration>
  concept last_without_successor = bounded_enum<enumeration>
    and (not fixed_underlying_type<enumeration>
         or std::to_underlying(detail::get_meta_info<enumeration>().last)
              == std::numeric_limits<std::underlying_type_t<enumeration>>::max());

  /// The function adl_error_category_name, found by argument-dependent lookup, gives a name of the error category that is
  /// not empty. The function only names the category: an enumeration of error codes is marked as before.
  template<typename enumeration>
  concept adl_error_category_named = enum_concept<enumeration> and requires(enumeration e) {
    { adl_error_category_name(e) } -> std::same_as<std::string_view>;
    requires not adl_error_category_name(enumeration{}).empty();
  };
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
  }  // namespace simple_enum::inline v1_0
