// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/has_info_specialization.hpp>
#include <simple_enum/concepts/has_valid_adl_enum_bounds.hpp>
#include <simple_enum/concepts/internaly_bounded_enum.hpp>

namespace simple_enum::inline v2_0
  {
namespace concepts
  {
  /// The bounds of the enumeration are declared in one of the three ways. Every way accepts the same types: an
  /// enumeration, also const, whose bounds are its own values in the right order.
  template<typename enumeration>
  concept bounded_enum = has_valid_adl_enum_bounds<enumeration> or has_info_specialization<enumeration>
                         or internaly_bounded_enum<enumeration>;
  }  // namespace concepts

using concepts::bounded_enum;
  }  // namespace simple_enum::inline v2_0
