// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <type_traits>

namespace simple_enum::inline v2_0
  {
namespace concepts
  {
  /// Every enumeration.
  template<typename type>
  concept enum_concept = std::is_enum_v<type>;
  }  // namespace concepts

using concepts::enum_concept;
  }  // namespace simple_enum::inline v2_0
