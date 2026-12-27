// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>
#include <type_traits>

namespace simple_enum::inline v1_1::concepts
  {
/// The number is a value of the enumeration, also without an enumerator. Without a given underlying type the range of
/// the values follows from the enumerators, and a cast from outside of it is not a constant expression; gcc accepts it.
template<typename enumeration, auto number>
concept value_of_enumeration = enum_concept<enumeration> and requires {
  typename std::integral_constant<enumeration, static_cast<enumeration>(number)>;
};
  }  // namespace simple_enum::inline v1_1::concepts
