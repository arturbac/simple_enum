// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#include <simple_enum/core.hpp>

namespace adl_info_ctad
  {
enum struct ctad_e : unsigned char
  {
  a,
  b
  };

constexpr simple_enum::adl_info bounds_v{ctad_e::a, ctad_e::b};
constexpr simple_enum::adl_info error_bounds_v{ctad_e::a, ctad_e::b, true};
static_assert(bounds_v.last == ctad_e::b and not bounds_v.error_code_enum);
static_assert(error_bounds_v.error_code_enum);
  }  // namespace adl_info_ctad
