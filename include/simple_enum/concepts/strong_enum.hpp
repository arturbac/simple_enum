// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>
#include <concepts>
#include <type_traits>

namespace simple_enum::inline v2_0::concepts
  {
/// An enumeration without an implicit conversion to its underlying type.
template<typename T>
concept strong_enum = enum_concept<T> and not std::convertible_to<T, std::underlying_type_t<T>>;
  }  // namespace simple_enum::inline v2_0::concepts
