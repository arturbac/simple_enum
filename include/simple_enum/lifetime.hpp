// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <type_traits>

namespace simple_enum::inline v1_1
  {
///\brief function object type of simple_enum::tied_to
/// An object, not a function: argument dependent lookup never finds it, so an unqualified tied_to of another library
/// called with arguments of simple_enum types is not ambiguous with it.
struct tied_to_fn
  {
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunknown-warning-option"
#pragma clang diagnostic ignored "-Wlifetime-safety-lifetimebound-violation"
#endif
  template<typename value_type, typename owner_type>
  [[nodiscard]]
  constexpr auto operator()(
    owner_type const & owner [[clang::lifetimebound]], value_type value [[clang::lifetimebound]]
  ) const noexcept(std::is_nothrow_move_constructible_v<value_type>) -> value_type
    {
    static_cast<void>(owner);
    return value;
    }
#ifdef __clang__
#pragma clang diagnostic pop
#endif
  };

///\brief returns \p value and ties its lifetime to \p owner
/// For a value that the lifetime analysis of clang can not follow, as a view built from a pointer and a size. The
/// caller guarantees that \p value lives no longer than \p owner: the analysis is told, not asked. Call it qualified,
/// as simple_enum::tied_to.
inline constexpr tied_to_fn tied_to{};
  }  // namespace simple_enum::inline v1_1
