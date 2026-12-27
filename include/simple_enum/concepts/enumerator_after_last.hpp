// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/simple_enum.hpp>

namespace simple_enum::inline v1_0::concepts
  {
/// There is an enumerator right after the last bound: the bound is wrong or the enumerator is a number of values.
/// An enumerator behind a gap is not looked for. It needs the names of the enumerators, so it includes simple_enum.hpp.
template<typename enumeration>
concept enumerator_after_last = bounded_enum<enumeration> and detail::named_after_last<enumeration>();
  }  // namespace simple_enum::inline v1_0::concepts
