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
  /// The template simple_enum::info is specialized for the enumeration with its own values, with first <= last.
  template<typename enumeration>
  concept has_info_specialization = enum_concept<enumeration> and requires {
    requires std::same_as<decltype(info<std::remove_const_t<enumeration>>::first), enumeration const>;
    requires std::same_as<decltype(info<std::remove_const_t<enumeration>>::last), enumeration const>;
    requires std::to_underlying(info<std::remove_const_t<enumeration>>::first)
               <= std::to_underlying(info<std::remove_const_t<enumeration>>::last);
  };
  // clang-format on
  }  // namespace concepts

namespace detail
  {
  using concepts::has_info_specialization;
  }  // namespace detail
  }  // namespace simple_enum::inline v1_0
