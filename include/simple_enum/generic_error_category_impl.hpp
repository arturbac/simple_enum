// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum

#pragma once

#include <simple_enum/generic_error_category.hpp>
#include <simple_enum/basic_fixed_string.hpp>
#include <simple_enum/concepts/adl_error_category_named.hpp>
#include <simple_enum/concepts/error_enum.hpp>

namespace simple_enum::inline v1_1
  {

/**
 * The name of an error category comes from the first of these sources:
 * - category_name in a specialization of std::is_error_code_enum,
 * - the function adl_error_category_name found by argument-dependent lookup, when its name is not empty,
 * - the name of the enumeration in Camel Space Case.
 *
 * @code
 * enum class my_error { error1 = 1, error2 };
 *
 * consteval auto adl_enum_bounds(my_error) { return simple_enum::adl_info{my_error::error1, my_error::error2, true}; }
 *
 * consteval auto adl_error_category_name(my_error) -> std::string_view { return "my.category"; }
 * @endcode
 */

namespace detail
  {
  /// adl_error_category_name exists for the enumeration, but does not return std::string_view.
  template<typename enumeration>
  concept adl_error_category_misdeclared
    = requires(enumeration e) { adl_error_category_name(e); } and not requires(enumeration e) {
        { adl_error_category_name(e) } -> std::same_as<std::string_view>;
      };

  /// adl_error_category_name takes the enumeration by a reference that is not const: it accepts a variable, but not the
  /// value enumeration{} with which the name is read.
  template<typename enumeration>
  concept adl_error_category_takes_mutable_reference = requires(enumeration e) { adl_error_category_name(e); }
                                                       and not requires { adl_error_category_name(enumeration{}); };

  /// adl_error_category_name takes the enumeration by a reference to an rvalue: it accepts the value enumeration{}, but
  /// not a variable, so the concept adl_error_category_named does not take it and the name would be skipped silently.
  template<typename enumeration>
  concept adl_error_category_takes_rvalue_reference = requires { adl_error_category_name(enumeration{}); }
                                                      and not requires(enumeration e) { adl_error_category_name(e); };

  /// adl_error_category_name returns std::string_view, but the name is not known at compile time. The name as a
  /// template argument makes the check false instead of an error, also when a specialization gives the name.
  template<typename enumeration>
  concept adl_error_category_not_constant = requires {
    { adl_error_category_name(enumeration{}) } -> std::same_as<std::string_view>;
  } and not requires { typename std::bool_constant<adl_error_category_name(enumeration{}).empty()>; };

  // Define the concept error_category_name_specialized
  template<typename ErrorEnum>
  concept error_category_name_specialized = requires {
    { std::is_error_code_enum<ErrorEnum>::category_name } -> std::same_as<std::string_view const &>;
  };

  template<concepts::error_enum ErrorEnum>
  struct cxx20_generic_error_category_name
    {
    static constexpr auto error_category_name = simple_enum::enumeration_name_v<ErrorEnum>;
    static constexpr size_t error_category_name_len{error_category_name.size()};
    };

  /// The result owns the text and ends it with a zero: std::error_category::name returns char const *, and a
  /// std::string_view does not promise a zero after its last character.
  template<concepts::error_enum ErrorEnum>
  consteval auto generic_error_category_name()
    {
    static_assert(
      not adl_error_category_takes_mutable_reference<ErrorEnum>
        and not adl_error_category_takes_rvalue_reference<ErrorEnum>,
      "adl_error_category_name has to take the enumeration by value or by const &, for example "
      "consteval auto adl_error_category_name(my_error) -> std::string_view { return \"my.category\"; }"
    );
    static_assert(
      not adl_error_category_misdeclared<ErrorEnum>,
      "adl_error_category_name has to return std::string_view, for example "
      "consteval auto adl_error_category_name(my_error) -> std::string_view { return \"my.category\"; }"
    );
    static_assert(
      not adl_error_category_not_constant<ErrorEnum>,
      "adl_error_category_name has to be known at compile time, for example "
      "consteval auto adl_error_category_name(my_error) -> std::string_view { return \"my.category\"; }"
    );
    if constexpr(error_category_name_specialized<ErrorEnum>)
      {
      constexpr std::string_view name{std::is_error_code_enum<ErrorEnum>::category_name};
      return as_basic_fixed_string<char, name.size()>(name.data());
      }
    else if constexpr(concepts::adl_error_category_named<ErrorEnum>)
      {
      constexpr std::string_view name{adl_error_category_name(ErrorEnum{})};
      return as_basic_fixed_string<char, name.size()>(name.data());
      }
    else
      {
      using meta = cxx20_generic_error_category_name<ErrorEnum>;
      return to_camel_case(
        as_basic_fixed_string<char, meta::error_category_name_len>(meta::error_category_name.data())
      );
      }
    }
  }  // namespace detail

template<concepts::error_enum ErrorEnum>
char const * generic_error_category<ErrorEnum>::name() const noexcept
  {
  static constexpr auto name_{detail::generic_error_category_name<ErrorEnum>()};
  return name_.data();
  }

template<concepts::error_enum ErrorEnum>
std::string generic_error_category<ErrorEnum>::message(int ev) const
  {
  return to_camel_case(enum_name(static_cast<ErrorEnum>(ev)));
  }

template<concepts::error_enum ErrorEnum>
auto generic_error_category<ErrorEnum>::instance() noexcept -> generic_error_category<ErrorEnum> const &
  {
  static generic_error_category category
#ifdef __clang__
    [[clang::no_destroy]]
#endif
    ;
  return category;
  }

template<concepts::error_enum ErrorEnum>
auto generic_error_category<ErrorEnum>::make_error_code(ErrorEnum e) noexcept -> std::error_code
  {
  return {static_cast<int>(e), generic_error_category<ErrorEnum>::instance()};
  }
  }  // namespace simple_enum::inline v1_1
