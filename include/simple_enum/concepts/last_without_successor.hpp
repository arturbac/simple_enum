// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/fixed_underlying_type.hpp>
#include <simple_enum/detail/meta_info.hpp>
#include <limits>
#include <type_traits>
#include <utility>

namespace simple_enum::inline v1_1::concepts
  {
/// The value after the last declared one may not exist: the last one is the largest value of the underlying type, or
/// the type is not given and the range of the enumeration is not known.
// clang-format off
template<typename enumeration>
concept last_without_successor = bounded_enum<enumeration>
  and (not fixed_underlying_type<enumeration>
       or std::to_underlying(detail::get_meta_info<enumeration>().last)
            == std::numeric_limits<std::underlying_type_t<enumeration>>::max());
// clang-format on
  }  // namespace simple_enum::inline v1_1::concepts
