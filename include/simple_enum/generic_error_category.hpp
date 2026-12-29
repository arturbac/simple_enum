// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/simple_enum.hpp>
#include <cxx23/expected.h>
#include <simple_enum/concepts/declared_error_code.hpp>
#include <simple_enum/concepts/error_enum.hpp>
#include <system_error>
#include <string_view>

static_assert(cxx23::expected_api_version >= 4u, "simple_enum requires cxx23_expected 1.x, from 1.0.0");

namespace simple_enum::inline v1_1
  {
/**
 * @class generic_error_category
 * @brief A generic error category template for enumerated error codes.
 *
 * This class provides a mechanism to use enumerated types as error codes
 * in a type-safe manner, utilizing the std::error_category interface.
 *
 * @tparam ErrorEnum The enumerated type representing error codes.
 */
template<concepts::error_enum ErrorEnum>
class generic_error_category : public std::error_category
  {
public:
  using enumeration_type = ErrorEnum;

  /// Returns the name of the error category.
  char const * name() const noexcept override;

  /// Returns the message corresponding to the given error code.
  std::string message(int ev) const override;

  static constexpr auto enumeration(std::integral auto ev) noexcept -> enumeration_type
    { return static_cast<enumeration_type>(ev); }

  /// Provides access to the singleton instance of the error category.
  static auto instance() noexcept -> generic_error_category const &;

  /// Creates a std::error_code from an enumerated error code.
  static auto make_error_code(enumeration_type e) noexcept -> std::error_code;
  };

/**
 * @brief Creates a std::error_code from an enumerated error code.
 *
 * @tparam ErrorEnum The enumerated type representing error codes.
 * @param e The error code of type ErrorEnum.
 * @return std::error_code The corresponding std::error_code object.
 */
template<concepts::error_enum ErrorEnum>
inline auto make_error_code(ErrorEnum e) noexcept -> std::error_code
  { return {static_cast<int>(e), generic_error_category<ErrorEnum>::instance()}; }

using cxx23::bad_expected_access;
using cxx23::expected;
using cxx23::in_place;
using cxx23::in_place_t;
using cxx23::unexpect;
using cxx23::unexpect_t;
using cxx23::unexpected;

template<typename T>
using expected_ec = expected<T, std::error_code>;

using unexpected_ec = unexpected<std::error_code>;

template<concepts::error_enum ErrorEnum>
inline auto make_unexpected_ec(ErrorEnum e) noexcept -> unexpected_ec
  { return unexpected_ec{make_error_code(e)}; }

  }  // namespace simple_enum::inline v1_1

/**
 * @brief Partial specialization of std::is_error_code_enum for enumeration types providing ADL function.
 *
 * The specialization is conditioned on the presence of an ADL-discoverable function that marks the enumeration as an
 * error code enumeration.
 *
 * The example below illustrates how to define such an enumeration and the necessary ADL functions.
 * @example
 *
 * enum class test_adl_decl_error_code
 * {
 *   success = 0,
 *   failed_other_reason,
 *   unknown
 * };
 *
 * consteval auto adl_enum_bounds(test_adl_decl_error_code)
 * {
 *   using enum test_adl_decl_error_code;
 *   return simple_enum::adl_info{success, unknown};
 * }
 *
 * consteval auto adl_decl_error_code(test_adl_decl_error_code) -> bool { return true; }
 */
template<typename T>
  requires simple_enum::concepts::declared_error_code<T>
struct std::is_error_code_enum<T> : std::true_type
  {
  };

