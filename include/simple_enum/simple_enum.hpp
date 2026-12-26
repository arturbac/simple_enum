// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#pragma once
#include <simple_enum/core.hpp>

#include <utility>
#include <cstddef>
#include <cstdint>
#include <string_view>
#if defined(__cpp_lib_source_location)
#include <source_location>
#endif
#include <array>
#include <limits>
#include <type_traits>
#include "detail/static_call_operator_prolog.h"

// this namespace is for reducing time crunching source location and .text data
namespace se
  {
template<auto enumeration>
constexpr auto f() noexcept
  {
#if defined(__clang__) || defined(__GNUC__)
  char const * const func{__PRETTY_FUNCTION__};
#elif defined(_MSC_VER)
  char const * const func{__FUNCSIG__};
#elif defined(__cpp_lib_source_location)
  char const * const func{std::source_location::current().function_name()};
#else
#error "Can not help you not a clang, gcc or msvc"
#endif
  return func;
  }

#if defined(__clang__)
#if __clang_major__ < 13
#error "Clang minimal supported version is 13"
#endif
// This is just for speeding up user use cases to skip computation of strlen at compile time

// index of the = character in the given line "auto se::f() [enumeration =" is 26
inline constexpr auto initial_offset{26 + 1};
inline constexpr auto end_of_enumeration_name = ']';

#elif defined(__GNUC__)
#if __GNUC__ < 10
#error "Gcc minimal supported version is 10"
#endif
// index of the = character in the given line "constexpr auto se::f() [with auto enumeration =" is 46.
inline constexpr auto initial_offset{46 + 1};
inline constexpr char end_of_enumeration_name = ']';

#elif defined(_MSC_VER)
// index of the < character in the given line "auto __cdecl se::f<" is 18
//                         0x00007ff76b5d33b0 "auto __cdecl se::f<v1>(void) noexcept"
inline constexpr auto initial_offset{18};
inline constexpr char end_of_enumeration_name = '>';
#else
#error "supply information to author about Your compiler"
#endif

  }  // namespace se

namespace simple_enum::inline v1_0
  {
namespace detail
  {
  struct meta_name
    {
    char const * data;
    uint32_t size;
    bool is_valid;

    constexpr operator std::string_view() const noexcept { return std::string_view{data, size}; }

    constexpr auto as_view() const noexcept -> std::string_view { return std::string_view{data, size}; }

    constexpr auto operator==(meta_name r) const noexcept -> bool { return as_view() == r.as_view(); }

    constexpr auto operator<=>(meta_name r) const noexcept { return as_view() <=> r.as_view(); }
    };

  struct meta_enum_name
    {
    meta_name enum_name;
    meta_name enumeration_name;
    };

  /// The length of a text ended with 0, counted without a builtin of the compiler.
  [[nodiscard]]
  constexpr auto text_length_constexpr(char const * text) noexcept -> std::size_t
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    std::size_t length{};
    while(text[length] != '\0')
      ++length;
    return length;
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    }

  /// The length of a text ended with 0: the builtin, which is fast at compile time, where it is known to exist, and
  /// text_length_constexpr otherwise. cl does not define __has_builtin; cl with _MSC_VER 1952 was checked to have
  /// __builtin_strlen in a constant expression.
  [[nodiscard]]
  constexpr auto text_length(char const * text) noexcept -> std::size_t
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
#if defined(__has_builtin)
#if __has_builtin(__builtin_strlen)
    return __builtin_strlen(text);
#else
    return text_length_constexpr(text);
#endif
#elif defined(_MSC_VER) and _MSC_VER >= 1952
    return __builtin_strlen(text);
#else
    return text_length_constexpr(text);
#endif
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    }

  /// The last end_of_enum of the text; an earlier one belongs to an argument of a template, for example
  /// owner_t<int[3]>.
  template<char end_of_enum>
  [[nodiscard]]
  constexpr auto find_end(char const * text [[clang::lifetimebound]]) noexcept -> char const *
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    // text_length uses the builtin where it exists, std::string_view goes through the text at compile time
    text += text_length(text);
    while(*text != end_of_enum)
      --text;
    return text;
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    }

  template<char end_of_enum = ']'>
  constexpr void parse_enumeration_name(char const * str, meta_name & result) noexcept
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    if(*str == '(')
      ++str;
    char const * prev_colon = str;
    char const * current_colon = str;

    char const * const end_of_text{find_end<end_of_enum>(str)};
    while(str != end_of_text)
      {
      if(*str == ':')
        {
        prev_colon = current_colon;
        current_colon = str;
        str += 2;
        continue;
        }
      else if(*str == '(')
        {
        prev_colon = current_colon;
        current_colon = str;
        str += 1;
        continue;
        }
#if (defined(_MSC_VER) and not defined(__clang__)) or defined(SIMPLE_ENNUM_ENABLE_PEN_TEST)
      else if(*str == ' ')  // msvc
        {
        prev_colon = current_colon;
        current_colon = str;
        str += 1;
        continue;
        }
#endif
      else if(*str == ')')
        {
        prev_colon = current_colon;
        current_colon = str;
        str += 1;
        if(*str == ':')
          {
          str += 2;
          continue;
          }
        continue;
        }
      ++str;
      }

    if(*prev_colon == ':')
      prev_colon += 2;
    else if(*prev_colon == '(')
      ++prev_colon;
#if (defined(_MSC_VER) and not defined(__clang__)) or defined(SIMPLE_ENNUM_ENABLE_PEN_TEST)
    else if(*prev_colon == ' ')  // msvc
      ++prev_colon;
#endif
    else if(prev_colon[0] == ')' && prev_colon[1] == ':')
      prev_colon += 3;
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    // Calculate the size and set the result
    result.data = prev_colon;
    result.size = uint32_t(current_colon - prev_colon);
    result.is_valid = true;
    }

  template<concepts::strong_enum enumeration>
  constexpr meta_name parse_enumeration_name() noexcept
    {
    char const * const func{se::f<enumeration{}>()};
    meta_name result;
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    parse_enumeration_name<se::end_of_enumeration_name>(func + se::initial_offset + 1, result);
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    return result;
    }

  /// Has the value printed by the compiler an enumerator. A value without one is a cast number: (type)3.
  /// Clang prints also (anonymous namespace)::type::name, so there the end of the text tells it. Going through the
  /// whole text of every such value would take a noticeable part of the time of compilation.
  [[nodiscard]]
  constexpr auto is_enumerator_text(char const * text) noexcept -> bool
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
    if(*text != '(') [[likely]]
      return true;

    // the last character is end_of_enumeration_name
    char const * last{text + text_length(text) - 2};
    while(*last >= '0' and *last <= '9')
      --last;
    return *last != ')' and *last != '-';
#pragma clang unsafe_buffer_usage end
#else
    return *text != '(';
#endif
    }

  template<auto enumeration>
  constexpr auto first_pass(meta_name & res) noexcept
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    char const * const func{se::f<enumeration>()};
    char const * end_of_name{func + se::initial_offset};
    res.is_valid = is_enumerator_text(end_of_name + 1);

    char const * last_colon{end_of_name};

    char const * const end_of_text{find_end<se::end_of_enumeration_name>(func)};
#if defined(_MSC_VER) and not defined(__clang__)
    size_t was_undefined{};
    for(; end_of_name != end_of_text; ++end_of_name)
      if(*end_of_name == ':')
        last_colon = end_of_name;
      else if(*end_of_name == ')')
        {
        last_colon = end_of_name;
        was_undefined = 5;
        }
#else
    for(; end_of_name != end_of_text; ++end_of_name)
      if(*end_of_name == ':' || *end_of_name == ')')
        last_colon = end_of_name;
#endif

    res.data = last_colon + 1;
    // invalid value is printed as casted number, same as in cont_pass it has no name
    res.size = res.is_valid ? uint32_t(end_of_name - res.data) : 0u;

#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
#if defined(_MSC_VER) and not defined(__clang__)
    return size_t(last_colon - func) + 1 - was_undefined;
#else
    return size_t(last_colon - func) + 1;
#endif
    }

  template<auto enumeration>
  constexpr void cont_pass(meta_name & res, std::size_t enum_beg) noexcept
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    char const * const func{se::f<enumeration>()};
    res.is_valid = is_enumerator_text(func + se::initial_offset + 1);
    char const * end_of_name{func + enum_beg};
    char const * enumeration_name{end_of_name};
    if(res.is_valid)
      while(*end_of_name != se::end_of_enumeration_name)
        ++end_of_name;  // for other enumerations we only need to find end of string

#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    res.data = enumeration_name;
    res.size = uint32_t(end_of_name - res.data);
    }

  template<typename enum_type, std::integral auto first, std::size_t size, typename name_array, std::size_t... indices>
  constexpr void apply_meta_enum(name_array & meta, size_t enum_beg, std::index_sequence<indices...>)
    {
    // unpack and call cont_pass for each index, using fold expression
    using utype = std::underlying_type_t<enum_type>;
    (..., cont_pass<static_cast<enum_type>(first + utype(indices))>(meta[indices + 1], enum_beg));
    }

  template<bounded_enum enum_type, std::integral auto first_index, std::integral auto last_index>
  constexpr auto prepare_enum_meta_info() noexcept -> std::array<detail::meta_name, last_index - first_index + 1>
    {
    constexpr std::size_t size_{last_index - first_index + 1};
    std::array<detail::meta_name, size_> meta;
    size_t enum_beg{first_pass<static_cast<enum_type>(first_index)>(meta[0])};
    if constexpr(size_ > 1)
      apply_meta_enum<enum_type, first_index + 1, size_ - 1>(meta, enum_beg, std::make_index_sequence<size_ - 1>{});
    return meta;
    }

  /// Has the value an enumerator.
  template<auto enumeration>
  consteval auto is_named() noexcept -> bool
    {
#ifdef __clang__
#pragma clang unsafe_buffer_usage begin
#endif
    return is_enumerator_text(se::f<enumeration>() + se::initial_offset + 1);
#ifdef __clang__
#pragma clang unsafe_buffer_usage end
#endif
    }

  template<bounded_enum enumeration>
  consteval auto named_after_last() noexcept -> bool
    {
    using underlying_type = std::underlying_type_t<enumeration>;
    constexpr underlying_type last{std::to_underlying(get_meta_info<enumeration>().last)};
    if constexpr(last != std::numeric_limits<underlying_type>::max())
      {
      constexpr auto next{underlying_type(last + 1)};
      if constexpr(concepts::value_of_enumeration<enumeration, next>)
        return is_named<static_cast<enumeration>(next)>();
      }
    return false;
    }
  }  // namespace detail

namespace concepts
  {
  /// There is an enumerator right after the last bound: the bound is wrong or the enumerator is a number of values.
  /// An enumerator behind a gap is not looked for.
  template<typename enumeration>
  concept enumerator_after_last = bounded_enum<enumeration> and detail::named_after_last<enumeration>();
  }  // namespace concepts

namespace detail
  {
  template<bounded_enum enum_type>
  struct enum_base_info_t
    {
    static_assert(
      not concepts::enumerator_after_last<enum_type>,
      "an enumerator stands right after the last bound of the enumeration: correct the last bound or remove the "
      "enumerator, enum_size_v gives the number of values"
    );

    static constexpr auto emum_info_ = get_meta_info<enum_type>();

    static constexpr auto first() noexcept { return emum_info_.first; }

    static constexpr auto last() noexcept { return emum_info_.last; }

    static constexpr auto first_index() noexcept { return simple_enum::detail::to_underlying(emum_info_.first); }

    static constexpr auto last_index() noexcept { return simple_enum::detail::to_underlying(emum_info_.last); }

    // unsigned: the largest value of a signed type has no next one
    static constexpr auto size() noexcept -> std::size_t
      { return std::size_t(last_index()) - std::size_t(first_index()) + 1; }
    };

  template<bounded_enum enum_type>
  struct enum_meta_info_t : public enum_base_info_t<enum_type>
    {
    using base = enum_base_info_t<enum_type>;

    static constexpr auto meta_data{
      detail::prepare_enum_meta_info<enum_type, base::first_index(), base::last_index()>()
    };
    };

  }  // namespace detail

struct enum_name_t
  {
  template<bounded_enum enum_type>
  static_call_operator constexpr auto operator()(enum_type value) static_call_operator_const noexcept
    -> std::string_view
    {
    using enum_meta_info = detail::enum_meta_info_t<enum_type>;
    auto const requested_index{simple_enum::detail::to_underlying(value)};
    if(requested_index >= enum_meta_info::first_index() && requested_index <= enum_meta_info::last_index())
      {
      detail::meta_name const & res{enum_meta_info::meta_data[size_t(requested_index - enum_meta_info::first_index())]};
      return std::string_view{res.data, res.size};
      }
    else
      return {""};  // return empty but null terminated
    }
  };

/**
 * @brief Converts enumeration values to string names at compile or runtime.
 *
 * `enum_name_t` allows for conversion of enum values to their string representations by utilizing metadata
 * defined during compile time evaluation
 * @code{.cpp}
 * enum class my_enum { value1, value2, value3 };
 *
 * consteval auto adl_enum_bounds(my_enum)
 *  { return simple_enum::adl_info{my_enum::value1, my_enum::value3}; }
 *
 * std::cout << enum_name(my_enum::value2);
 * @endcode
 */
inline constexpr enum_name_t enum_name;

namespace detail
  {

  template<concepts::strong_enum enum_type>
  struct enumeration_name_t
    {
    static constexpr std::string_view value{detail::parse_enumeration_name<enum_type>()};
    };
  }  // namespace detail

/**
 * @brief Provides the enumeration name for a specified enum type.
 *
 * @details This template deduces and provides access to the name of the enumeration specified by the enum_type
 * parameter, utilizing the compile-time parsing utilities. Usage example:
 *
 * enum class MyEnum { Value1, Value2 };
 * std::cout << enumeration_name_v<MyEnum> << std::endl;
 *
 * This will output the name of the enumeration (e.g., "MyEnum") as a compile-time
 * constant std::string_view.
 */
template<concepts::strong_enum enum_type>
inline constexpr std::string_view enumeration_name_v = detail::enumeration_name_t<enum_type>::value;

namespace detail
  {
  template<bounded_enum enumeration>
  struct min_t
    {
    consteval auto operator()() const -> enumeration { return detail::enum_base_info_t<enumeration>::first(); }
    };

  template<bounded_enum enumeration>
  struct max_t
    {
    consteval auto operator()() const -> enumeration { return detail::enum_base_info_t<enumeration>::last(); }
    };
  }  // namespace detail

namespace limits
  {
  /*!
   * \brief Function object for getting the minimum enum value.
   */
  template<bounded_enum enumeration>
  inline constexpr detail::min_t<enumeration> min{};

  /*!
   * \brief Function object for getting the maximum enum value.
   */
  template<bounded_enum enumeration>
  inline constexpr detail::max_t<enumeration> max{};
  }  // namespace limits

  }  // namespace simple_enum::inline v1_0

#include "detail/static_call_operator_epilog.h"

