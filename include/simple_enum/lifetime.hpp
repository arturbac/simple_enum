// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <type_traits>

namespace simple_enum::inline v1_0
  {
///\brief returns \p value and ties its lifetime to \p owner
/// For a value that the lifetime analysis of clang can not follow, as a view built from a pointer and a size. The
/// caller guarantees that \p value lives no longer than \p owner: the analysis is told, not asked. Call it qualified,
/// as simple_enum::tied_to.
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wlifetime-safety-lifetimebound-violation"
#endif
template<typename value_type, typename owner_type>
[[nodiscard]]
constexpr auto tied_to(
  owner_type const & owner [[clang::lifetimebound]], value_type value [[clang::lifetimebound]]
) noexcept(std::is_nothrow_move_constructible_v<value_type>) -> value_type
  {
  static_cast<void>(owner);
  return value;
  }
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  }  // namespace simple_enum::inline v1_0
