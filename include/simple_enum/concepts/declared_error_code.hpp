// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/has_valid_adl_enum_bounds.hpp>
#include <concepts>
#include <type_traits>

namespace simple_enum::inline v2_0
  {
namespace detail
  {
  // clang-format off
  /// The enumeration of error codes is marked in adl_enum_bounds.
  template<typename T>
  concept adl_info_error_declared_enum =
    has_valid_adl_enum_bounds<T> and requires { requires adl_enum_bounds(T{}).error_code_enum == true; };

  /// The enumeration of error codes is marked by the function adl_decl_error_code found by ADL.
  template<typename T>
  concept adl_decl_error_code_declared_enum = requires(T enum_value) {
    { adl_decl_error_code(enum_value) } -> std::same_as<bool>;
    // nested requirement, simple requirement would only check that expression is valid
    requires std::bool_constant<adl_decl_error_code(T{})>::value;
  };
  // clang-format on
  }  // namespace detail

namespace concepts
  {
  /// An enumeration with bounds marked as an enumeration of error codes in one of the two ways.
  template<typename T>
  concept declared_error_code
    = bounded_enum<T> and (detail::adl_decl_error_code_declared_enum<T> or detail::adl_info_error_declared_enum<T>);
  }  // namespace concepts
  }  // namespace simple_enum::inline v2_0
