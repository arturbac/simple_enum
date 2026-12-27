// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>
#include <concepts>
#include <type_traits>
#include <utility>

namespace simple_enum::inline v1_1
  {
namespace concepts
  {
  // clang-format off
  /// The enumerators first and last are declared in the enumeration itself, with first <= last.
  template<typename T>
  concept internaly_bounded_enum = enum_concept<T> and requires {
    { T::first } -> std::same_as<std::remove_const_t<T>>;
    { T::last } -> std::same_as<std::remove_const_t<T>>;
    requires std::to_underlying(T::first) <= std::to_underlying(T::last);
  };
  // clang-format on
  }  // namespace concepts

namespace detail
  {
  using concepts::internaly_bounded_enum;
  }  // namespace detail
  }  // namespace simple_enum::inline v1_1
