// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>
#include <simple_enum/detail/info_fwd.hpp>
#include <concepts>
#include <type_traits>
#include <utility>

namespace simple_enum::inline v1_0
  {
namespace concepts
  {
  // clang-format off
  /// The function adl_enum_bounds found by ADL returns adl_info of the same enumeration, with first <= last.
  template<typename enumeration>
  concept has_valid_adl_enum_bounds = enum_concept<enumeration> and requires(enumeration e) {
    { adl_enum_bounds(e) } -> std::same_as<adl_info<std::remove_const_t<enumeration>>>;
    requires std::to_underlying(adl_enum_bounds(enumeration{}).first)
               <= std::to_underlying(adl_enum_bounds(enumeration{}).last);
  };
  // clang-format on
  }  // namespace concepts

namespace detail
  {
  using concepts::has_valid_adl_enum_bounds;
  }  // namespace detail
  }  // namespace simple_enum::inline v1_0
