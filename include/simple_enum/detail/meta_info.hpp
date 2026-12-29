// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/has_info_specialization.hpp>
#include <simple_enum/concepts/has_valid_adl_enum_bounds.hpp>
#include <simple_enum/concepts/internaly_bounded_enum.hpp>
#include <simple_enum/detail/info_fwd.hpp>
#include <type_traits>

namespace simple_enum::inline v2_0::detail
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
  }  // namespace simple_enum::inline v2_0::detail
