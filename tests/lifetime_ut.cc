// SPDX-FileCopyrightText: 2026 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/lifetime.hpp>
#include <simple_enum/basic_fixed_string.hpp>
#endif
#include "simple_enum_tests.hpp"
#include <array>
#include <concepts>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

// tied_to returns the value unchanged, with its own type, and never throws.
namespace lifetime_test
  {
struct owner_t
  {
  std::array<char, 4> text{'a', 'b', 'c', 'd'};
  };

constexpr auto view_of(owner_t const & owner [[clang::lifetimebound]]) noexcept -> std::string_view
  { return simple_enum::tied_to(owner, std::string_view{owner.text.data(), owner.text.size()}); }

constexpr owner_t owner_v{};
constexpr int value_v{42};

struct throwing_move_t
  {
  throwing_move_t() = default;
  throwing_move_t(throwing_move_t const &) = default;
  throwing_move_t(throwing_move_t &&) noexcept(false) = default;
  ~throwing_move_t() = default;
  auto operator=(throwing_move_t const &) -> throwing_move_t & = default;
  auto operator=(throwing_move_t &&) noexcept(false) -> throwing_move_t & = default;
  };

static_assert(view_of(owner_v) == "abcd"sv);
static_assert(view_of(owner_v).data() == owner_v.text.data());
static_assert(simple_enum::tied_to(owner_v, value_v) == value_v);
static_assert(std::same_as<decltype(simple_enum::tied_to(owner_v, value_v)), int>);
static_assert(std::same_as<decltype(simple_enum::tied_to(owner_v, owner_v.text.data())), char const *>);
static_assert(std::same_as<decltype(view_of(owner_v)), std::string_view>);
static_assert(std::same_as<decltype(simple_enum::tied_to(owner_v, std::span{owner_v.text})), std::span<char const, 4>>);
static_assert(noexcept(simple_enum::tied_to(owner_v, std::string_view{})));
static_assert(not noexcept(simple_enum::tied_to(owner_v, std::declval<throwing_move_t>())));
  }  // namespace lifetime_test

// An unqualified tied_to of another library, called with an argument of a simple_enum type, chooses that library's
// function: simple_enum::tied_to is an object, so argument dependent lookup does not add it and the call is not
// ambiguous.
namespace other_library
  {
struct tied_marker_t
  {
  };

template<typename owner_type, typename value_type>
constexpr auto tied_to(owner_type const &, value_type const &) noexcept -> tied_marker_t
  { return {}; }

constexpr simple_enum::basic_fixed_string<char, 4> owner_v{"abcd"};

static_assert(std::same_as<decltype(tied_to(owner_v, owner_v)), tied_marker_t>);
static_assert(std::same_as<decltype(tied_to(owner_v, owner_v.view())), tied_marker_t>);
  }  // namespace other_library

static_assert(std::is_object_v<decltype(simple_enum::tied_to)>);

auto main() -> int
  {
  using namespace lifetime_test;

  "tied_to returns the value"_test = [] -> void
  {
    owner_t const owner{};
    std::string_view const view{view_of(owner)};
    expect(view == "abcd"sv) << "the view has to show the text of the owner, it shows" << view;
    expect(view.data() == owner.text.data()) << "the view has to point into the owner";
    expect(view.size() == owner.text.size())
      << "the view has" << view.size() << "characters, the owner" << owner.text.size();
  };

  "tied_to keeps a value of another type than the owner"_test = [] -> void
  {
    owner_t const owner{};
    int const value{simple_enum::tied_to(owner, value_v)};
    expect(value == value_v) << "tied_to has to return" << value_v << ", it returns" << value;
  };
  }
