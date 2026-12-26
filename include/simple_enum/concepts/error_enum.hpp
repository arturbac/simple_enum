// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/strong_enum.hpp>
#include <system_error>

namespace simple_enum::inline v1_0::concepts
  {
/// A strong enumeration with bounds, specialized for std::is_error_code_enum.
template<typename T>
concept error_enum = bounded_enum<T> and strong_enum<T> and std::is_error_code_enum<T>::value;
  }  // namespace simple_enum::inline v1_0::concepts
