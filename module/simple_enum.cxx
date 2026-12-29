module;
#include <simple_enum/simple_enum.hpp>
#include <simple_enum/enum_index.hpp>
#include <simple_enum/enum_cast.hpp>
#include <simple_enum/generic_error_category.hpp>
#include <simple_enum/generic_error_category_impl.hpp>
#include <simple_enum/ranges_views.hpp>
#include <simple_enum/indexed_access.hpp>
#include <simple_enum/std_format.hpp>
#include <simple_enum/basic_fixed_string.hpp>
#include <simple_enum/enum_bitfield.h>
#include <simple_enum/concepts/enumerator_after_last.hpp>
#include <simple_enum/lifetime.hpp>

export module simple_enum;

export namespace simple_enum
  {

using simple_enum::bounded_enum;
using simple_enum::enum_concept;

namespace concepts
  {
  using simple_enum::concepts::adl_error_category_named;
  using simple_enum::concepts::bounded_enum;
  using simple_enum::concepts::declared_error_code;
  using simple_enum::concepts::enum_concept;
  using simple_enum::concepts::enumerator_after_last;
  using simple_enum::concepts::error_enum;
  using simple_enum::concepts::fixed_underlying_type;
  using simple_enum::concepts::has_info_specialization;
  using simple_enum::concepts::has_valid_adl_enum_bounds;
  using simple_enum::concepts::internaly_bounded_enum;
  using simple_enum::concepts::last_without_successor;
  using simple_enum::concepts::strong_enum;
  using simple_enum::concepts::value_of_enumeration;
  }  // namespace concepts

using simple_enum::adl_info;
using simple_enum::enum_name;
using simple_enum::enum_name_at_index;
using simple_enum::enum_name_t;
using simple_enum::enum_size;
using simple_enum::enum_value_at_index;
using simple_enum::enumeration_name_v;
using simple_enum::info;

namespace limits
  {
  using simple_enum::limits::max;
  using simple_enum::limits::min;
  }  // namespace limits

using simple_enum::consteval_enum_index;
using simple_enum::enum_index;
using simple_enum::enum_index_error;
using simple_enum::enum_index_t;
using simple_enum::enum_size_t;
using simple_enum::enum_size_v;

using simple_enum::emum_index_to_enumeration;
using simple_enum::emum_index_to_enumeration_t;
using simple_enum::is_valid_enumeration_index_t;
using simple_enum::is_valid_enumeration_index_v;
using simple_enum::is_valid_enumeration_value_t;
using simple_enum::is_valid_enumeration_value_v;

using simple_enum::enum_cast;
using simple_enum::enum_cast_error;
using simple_enum::enum_cast_t;

using simple_enum::bad_expected_access;
using simple_enum::expected;
using simple_enum::expected_ec;
using simple_enum::generic_error_category;
using simple_enum::in_place;
using simple_enum::in_place_t;
using simple_enum::make_error_code;
using simple_enum::make_unexpected_ec;
using simple_enum::unexpect;
using simple_enum::unexpect_t;
using simple_enum::unexpected;
using simple_enum::unexpected_ec;

using simple_enum::as_basic_fixed_string;
using simple_enum::basic_fixed_string;
using simple_enum::string_literal;
using simple_enum::to_camel_case;

using simple_enum::tied_to;

using simple_enum::enum_enumerations;
using simple_enum::enum_view;

using simple_enum::begin;
using simple_enum::end;
using simple_enum::enum_names;

namespace detail
  {
  using simple_enum::detail::bit_proxy_t;
  using simple_enum::detail::bitmask_t;
  using simple_enum::detail::enum_bitfield_iterator_t;
  using simple_enum::detail::enum_bitfield_traits_t;
  using simple_enum::detail::enum_mask_v;
  }  // namespace detail

using simple_enum::enum_bitfield_full_e;
using simple_enum::enum_bitfield_t;
  }  // namespace simple_enum
