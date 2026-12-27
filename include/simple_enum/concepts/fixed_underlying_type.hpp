// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/enum_concept.hpp>

namespace simple_enum::inline v1_1::concepts
  {
/// The underlying type is given, so every value of it is a value of the enumeration.
template<typename enumeration>
concept fixed_underlying_type = enum_concept<enumeration> and requires { enumeration{0}; };
  }  // namespace simple_enum::inline v1_1::concepts
