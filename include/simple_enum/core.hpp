// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once

#include <simple_enum/concepts/adl_error_category_named.hpp>
#include <simple_enum/concepts/bounded_enum.hpp>
#include <simple_enum/concepts/enum_concept.hpp>
#include <simple_enum/concepts/fixed_underlying_type.hpp>
#include <simple_enum/concepts/has_info_specialization.hpp>
#include <simple_enum/concepts/has_valid_adl_enum_bounds.hpp>
#include <simple_enum/concepts/internaly_bounded_enum.hpp>
#include <simple_enum/concepts/last_without_successor.hpp>
#include <simple_enum/concepts/strong_enum.hpp>
#include <simple_enum/concepts/value_of_enumeration.hpp>
#include <concepts>
#include <type_traits>

#define SIMPLE_ENUM_NAME_VERSION "1.0.0"

namespace simple_enum::inline v1_0
  {
inline constexpr auto simple_enum_name_version{SIMPLE_ENUM_NAME_VERSION};

/**
 * @brief Struct template designed for user specialization to provide enumeration bounds information.
 *
 * This struct serves as a template for users to define external bounds for enumeration types. By specializing
 * this template, users can supply custom boundary information (first and last values) for specific enumerations,
 * facilitating operations that require knowledge of enumeration range. It is required that the value of `first`
 * is less than or equal to the value of `last`, representing the valid range of the enumeration.
 *
 * Specialization should define two static constexpr members, `first` and `last`, representing the minimum
 * and maximum values of the enumeration, respectively. Both `first` and `last` should be of the enumeration type,
 * and adhere to the condition that `first <= last`.
 *
 * Example of user-defined specialization for `std::memory_order`:
 * @code
 * namespace simple_enum {
 *   template<>
 *   struct info<std::memory_order> {
 *     static constexpr auto first = std::memory_order::relaxed; // Minimum value
 *     static constexpr auto last = std::memory_order::seq_cst;  // Maximum value, ensuring first <= last
 *   };
 * }
 * @endcode
 */
template<typename enumeration>
struct info
  {
  };

template<typename enumeration>
struct adl_info
  {
  enumeration first;
  enumeration last;
  bool error_code_enum = false;

  constexpr adl_info() noexcept = default;

  constexpr adl_info(enumeration f, enumeration l) noexcept : first{f}, last{l}, error_code_enum{false} {}

  constexpr adl_info(enumeration f, enumeration l, bool is_error_code_enum) noexcept :
      first{f},
      last{l},
      error_code_enum{is_error_code_enum}
    {
    }
  };

template<enum_concept enumeration>
adl_info(enumeration const &) -> adl_info<enumeration>;

/**
 * @brief Function intended for ADL (Argument-Dependent Lookup) to provide custom enumeration bounds.
 *
 * This function is designed to be defined by users who wish to add external enumeration bounds
 * information via ADL.
 * A user-defined function should be placed in same namespace as enumeration and
 * should return an instance of `adl_info` constructed with two elements:
 * the first and last bounds of the enumeration, where both elements are of any `std::integral` type.
 *
 * The `adl_info` struct is templated to work with enumeration types.
 *
 * Example specialization for `my_enum`, assuming `my_enum` satisfies `enum_concept` beiing enumeration:
 * @code
 * consteval auto adl_enum_bounds(my_enum) -> simple_enum::adl_info<my_enum> {
 *     return {my_enum::v1, my_enum::v3};
 * }
 * @endcode
 *
 * Additionally, a template deduction guide is provided for `adl_info` to facilitate its construction
 * with enumeration types that meet the `enum_concept` criteria:
 * @code
 * template<typename enumeration>
 * adl_info(enumeration const &) -> adl_info<enumeration>;
 * @endcode
 *
 * @note Specializations of this function must ensure that first <= last.
 */
template<typename enumeration>
constexpr auto adl_enum_bounds() -> void;

namespace detail
  {
  template<typename Enum>
  constexpr auto to_underlying(Enum e) noexcept -> std::underlying_type_t<Enum>
    { return static_cast<std::underlying_type_t<Enum>>(e); }
  }  // namespace detail
  }  // namespace simple_enum::inline v1_0
