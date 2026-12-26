// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>
#include <concepts>
#include <string_view>

namespace simple_enum::inline v1_0::concepts
  {
// clang-format off
/// The function adl_error_category_name, found by argument-dependent lookup, gives a name of the error category that is
/// not empty. The function only names the category: an enumeration of error codes is marked as before.
template<typename enumeration>
concept adl_error_category_named = enum_concept<enumeration> and requires(enumeration e) {
  { adl_error_category_name(e) } -> std::same_as<std::string_view>;
  requires not adl_error_category_name(enumeration{}).empty();
};
// clang-format on
  }  // namespace simple_enum::inline v1_0::concepts
