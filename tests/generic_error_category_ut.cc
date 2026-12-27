// SPDX-FileCopyrightText: 2024 Artur Bać
// SPDX-License-Identifier: BSL-1.0
// SPDX-PackageHomePage: https://github.com/arturbac/simple_enum
#ifndef SIMPLE_ENUM_CXX_MODULE
#include <simple_enum/generic_error_category_impl.hpp>
#include <simple_enum/basic_fixed_string.hpp>
#endif
#include "simple_enum_tests.hpp"

using namespace boost::ut;
using namespace simple_enum;
using namespace std::string_view_literals;

namespace
  {
suite basic_fixed_string_tests = []
{
  "basic_fixed_string content test"_test = []
  {
    constexpr basic_fixed_string my_string{"Hello"};
    expect(eq("Hello"sv, my_string.view())) << "String content does not match";
  };

  "basic_fixed_string size test"_test = []
  {
    constexpr basic_fixed_string my_string{"Test"};
    expect(4_u == my_string.size()) << "String size is incorrect";
  };

  "basic_fixed_string operator == test"_test = []
  {
    constexpr basic_fixed_string my_string{"Test"};
    constexpr basic_fixed_string my_string2{"Test"};
    constexpr basic_fixed_string my_string3{"Tes3"};
    expect(my_string == my_string2);
    expect(my_string2 == my_string2);
    expect(my_string2 == my_string);
    expect(my_string2 != my_string3);
    expect(my_string != my_string3);
  };
};

static constexpr basic_fixed_string my_error_str{"ErrorCategoryName"};
using my_error_cat_name_string_literal = string_literal<my_error_str>;

suite string_literal_tests = []
{
  "string_literal value test"_test = []
  {
    expect(eq("ErrorCategoryName"sv, my_error_cat_name_string_literal::value.view()))
      << "String literal value does not match";
    expect(17_u == my_error_cat_name_string_literal::value.size()) << "String literal size is incorrect";
  };
};
  }  // namespace

// Assuming the error category template and other necessary code is defined above

// Example enum for demonstration purposes
enum class test_error_modern
  {
  success = 0,
  failed_other_reason,
  unknown
  };

consteval auto adl_enum_bounds(test_error_modern)
  {
  using enum test_error_modern;
  return simple_enum::adl_info{success, unknown, true};
  }
template class simple_enum::generic_error_category<test_error_modern>;

// old approach on declaring error_code
enum class test_error
  {
  success = 0,
  failed_other_reason,
  unknown
  };

consteval auto adl_enum_bounds(test_error)
  {
  using enum test_error;
  return simple_enum::adl_info{success, unknown};
  }

static_assert(!simple_enum::concepts::declared_error_code<test_error>);

template<>
struct std::is_error_code_enum<test_error> : true_type
  {
  };

// Test cases
static_assert(
  std::is_same_v<decltype(to_camel_case(basic_fixed_string{"hello"})), basic_fixed_string<char, 5>>,
  "Return type mismatch"
);
static_assert(
  to_camel_case(basic_fixed_string{"hello "}) == basic_fixed_string{"Hello "}, "Single word to CamelCase failed"
);
static_assert(
  to_camel_case(basic_fixed_string{"hello world"}) == basic_fixed_string{"Hello World"}, "Two words to CamelCase failed"
);
static_assert(to_camel_case(basic_fixed_string{" "}) == basic_fixed_string{" "}, "Single space handling failed");
static_assert(to_camel_case(basic_fixed_string{" a"}) == basic_fixed_string{" A"}, "Space then char failed");
static_assert(to_camel_case(basic_fixed_string{"a "}) == basic_fixed_string{"A "}, "Char then space failed");
static_assert(
  to_camel_case(basic_fixed_string{"hello world"}) != basic_fixed_string{"hello world"}, "Incorrect CamelCase equality"
);
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(!simple_enum::detail::error_category_name_specialized<test_error>);
#endif
enum class test_error_class_spec
  {
  success = 0,
  failed_other_reason,
  unknown
  };

consteval auto adl_enum_bounds(test_error_class_spec)
  {
  using enum test_error_class_spec;
  return simple_enum::adl_info{success, unknown};
  }

template<>
struct std::is_error_code_enum<test_error_class_spec> : true_type
  {
  static constexpr std::string_view category_name = "My Custom Error Category Name";
  };
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(simple_enum::detail::error_category_name_specialized<test_error_class_spec>);
#endif
namespace test_adl_decl_error_code
  {
enum class test_adl_decl_error_code
  {
  success = 0,
  failed_other_reason,
  unknown
  };

consteval auto adl_enum_bounds(test_adl_decl_error_code)
  {
  using enum test_adl_decl_error_code;
  return simple_enum::adl_info{success, unknown};
  }

consteval auto adl_decl_error_code(test_adl_decl_error_code) -> bool { return true; }

static_assert(simple_enum::concepts::declared_error_code<test_adl_decl_error_code>);
static_assert(std::is_error_code_enum<test_adl_decl_error_code>::value);
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(!simple_enum::detail::error_category_name_specialized<test_adl_decl_error_code>);
#endif
  }  // namespace test_adl_decl_error_code

namespace test_adl_decl_error_code_false
  {
enum class test_adl_decl_error_code_false
  {
  success = 0,
  unknown
  };

consteval auto adl_enum_bounds(test_adl_decl_error_code_false)
  {
  using enum test_adl_decl_error_code_false;
  return simple_enum::adl_info{success, unknown};
  }

// declared but returning false must not enable error code enum
consteval auto adl_decl_error_code(test_adl_decl_error_code_false) -> bool { return false; }

static_assert(!simple_enum::concepts::declared_error_code<test_adl_decl_error_code_false>);
static_assert(!std::is_error_code_enum<test_adl_decl_error_code_false>::value);
  }  // namespace test_adl_decl_error_code_false

namespace test_non_adl_decl_error_code
  {
enum class test_non_adl_decl_error_code
  {
  success = 0,
  failed_other_reason,
  unknown
  };

consteval auto adl_enum_bounds(test_non_adl_decl_error_code)
  {
  using enum test_non_adl_decl_error_code;
  return simple_enum::adl_info{success, unknown};
  }
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(!simple_enum::detail::error_category_name_specialized<test_non_adl_decl_error_code>);
#endif
static_assert(!std::is_error_code_enum<test_non_adl_decl_error_code>::value);

namespace test_adl_enum_bounds_error_code
  {
  // declare as error enum just using adl_enum_bounds
  enum struct strong_typed_as_error : uint8_t
    {
    v1 = 1,
    v2,
    v3
    };

  consteval auto adl_enum_bounds(strong_typed_as_error)
    {
    using enum strong_typed_as_error;
    return simple_enum::adl_info{v1, v3, true};
    }

  static_assert(adl_enum_bounds(strong_typed_as_error{}).error_code_enum);
#ifndef SIMPLE_ENUM_CXX_MODULE
  static_assert(simple_enum::detail::has_valid_adl_enum_bounds<strong_typed_as_error>);

  static_assert(simple_enum::detail::adl_info_error_declared_enum<strong_typed_as_error>);
#endif
  static_assert(simple_enum::concepts::declared_error_code<strong_typed_as_error>);
  static_assert(std::is_error_code_enum<strong_typed_as_error>::value);
  }  // namespace test_adl_enum_bounds_error_code
  }  // namespace test_non_adl_decl_error_code

namespace test_category_name
  {
// the texts of the names are followed by other characters, not by a zero
inline constexpr std::string_view longer_text{"adl.name and more"};

enum struct named_by_adl : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_by_adl)
  {
  using enum named_by_adl;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_by_adl) -> std::string_view { return "my.client"; }

// Takes the enumeration by a reference that is not const: only the concept checks it, a category is never made.
enum struct named_by_mutable_ref : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_by_mutable_ref)
  {
  using enum named_by_mutable_ref;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_by_mutable_ref &) -> std::string_view { return "by.mutable.ref"; }

enum struct named_by_rvalue_ref : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_by_rvalue_ref)
  {
  using enum named_by_rvalue_ref;
  return simple_enum::adl_info{failed, unknown, true};
  }

// The parameter && is the wrong declaration that the check of the name has to stop, so there is nothing to move.
// NOLINTNEXTLINE(cppcoreguidelines-rvalue-reference-param-not-moved)
consteval auto adl_error_category_name(named_by_rvalue_ref &&) -> std::string_view { return "by.rvalue.ref"; }

enum struct named_by_const_ref : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_by_const_ref)
  {
  using enum named_by_const_ref;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_by_const_ref const &) -> std::string_view { return "by.const.ref"; }

enum struct named_without_zero : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_without_zero)
  {
  using enum named_without_zero;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_without_zero) -> std::string_view
  { return longer_text.substr(0, longer_text.find(' ')); }

enum struct empty_name : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(empty_name)
  {
  using enum empty_name;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(empty_name) -> std::string_view { return {}; }

// the name does not make an enumeration of error codes
enum struct named_not_error : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_not_error)
  {
  using enum named_not_error;
  return simple_enum::adl_info{failed, unknown};
  }

consteval auto adl_error_category_name(named_not_error) -> std::string_view { return "not.error"; }

// a name of another type than std::string_view is an error when the category is used
// (compile_fail/category_name_wrong_type.cc)
enum struct named_as_pointer : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_as_pointer)
  {
  using enum named_as_pointer;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_as_pointer) -> char const * { return "pointer"; }

// a name known only at run time: its category does not compile, so only the concept is checked
enum struct named_at_run_time : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_at_run_time)
  {
  using enum named_at_run_time;
  return simple_enum::adl_info{failed, unknown, true};
  }

inline std::string_view const run_time_name{"run time"};

inline auto adl_error_category_name(named_at_run_time) -> std::string_view { return run_time_name; }

// marked as an enumeration of error codes by adl_decl_error_code
enum struct declared_by_function : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(declared_by_function)
  {
  using enum declared_by_function;
  return simple_enum::adl_info{failed, unknown};
  }

consteval auto adl_decl_error_code(declared_by_function) -> bool { return true; }

consteval auto adl_error_category_name(declared_by_function) -> std::string_view { return "by.function"; }

// a specialization of std::is_error_code_enum without category_name
enum struct specialized_without_name : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(specialized_without_name)
  {
  using enum specialized_without_name;
  return simple_enum::adl_info{failed, unknown};
  }

consteval auto adl_error_category_name(specialized_without_name) -> std::string_view { return "from.function"; }

// an enumeration without a scope is in the domain of the concept
enum plain_error : uint8_t
  {
  plain_failed = 1,
  plain_unknown
  };

consteval auto adl_enum_bounds(plain_error) { return simple_enum::adl_info{plain_failed, plain_unknown}; }

consteval auto adl_error_category_name(plain_error) -> std::string_view { return "plain"; }

// a type that is not an enumeration is outside of the domain
struct not_enumeration
  {
  };

consteval auto adl_error_category_name(not_enumeration) -> std::string_view { return "not.enumeration"; }

// the specialization comes before adl_error_category_name
enum struct named_twice : uint8_t
  {
  failed = 1,
  unknown
  };

consteval auto adl_enum_bounds(named_twice)
  {
  using enum named_twice;
  return simple_enum::adl_info{failed, unknown, true};
  }

consteval auto adl_error_category_name(named_twice) -> std::string_view { return "from adl"; }
  }  // namespace test_category_name

template<>
struct std::is_error_code_enum<test_category_name::named_twice> : true_type
  {
  static constexpr std::string_view category_name{std::string_view{"from specialization and more"}.substr(0, 19)};
  };

template<>
struct std::is_error_code_enum<test_category_name::specialized_without_name> : true_type
  {
  };

namespace test_category_name
  {
// adl_info is the same as before version 1.0.0: two and three arguments, a structural type, three fields
template<simple_enum::adl_info<named_by_adl> info>
struct takes_adl_info
  {
  static constexpr bool error_code_enum{info.error_code_enum};
  };

static_assert(not takes_adl_info<simple_enum::adl_info{named_by_adl::failed, named_by_adl::unknown}>::error_code_enum);
static_assert(takes_adl_info<adl_enum_bounds(named_by_adl::failed)>::error_code_enum);

consteval auto fields_of_adl_info() -> bool
  {
  auto const [first, last, error_code_enum]{adl_enum_bounds(named_by_adl::failed)};
  return first == named_by_adl::failed and last == named_by_adl::unknown and error_code_enum;
  }

static_assert(fields_of_adl_info());

static_assert(simple_enum::concepts::adl_error_category_named<named_by_adl>);
static_assert(simple_enum::concepts::adl_error_category_named<named_without_zero>);
static_assert(simple_enum::concepts::adl_error_category_named<named_twice>);
static_assert(simple_enum::concepts::adl_error_category_named<named_not_error>);
static_assert(not simple_enum::concepts::adl_error_category_named<empty_name>);
static_assert(not simple_enum::concepts::adl_error_category_named<named_as_pointer>);
#ifndef SIMPLE_ENUM_CXX_MODULE
static_assert(simple_enum::detail::adl_error_category_misdeclared<named_as_pointer>);
static_assert(not simple_enum::detail::adl_error_category_misdeclared<named_by_adl>);
static_assert(not simple_enum::detail::adl_error_category_misdeclared<test_error_modern>);
static_assert(not simple_enum::detail::adl_error_category_misdeclared<named_at_run_time>);
static_assert(simple_enum::detail::adl_error_category_not_constant<named_at_run_time>);
static_assert(not simple_enum::detail::adl_error_category_not_constant<named_by_adl>);
static_assert(not simple_enum::detail::adl_error_category_not_constant<named_as_pointer>);
static_assert(not simple_enum::detail::adl_error_category_not_constant<test_error_modern>);
static_assert(simple_enum::detail::adl_error_category_takes_mutable_reference<named_by_mutable_ref>);
static_assert(not simple_enum::detail::adl_error_category_takes_mutable_reference<named_by_adl>);
static_assert(not simple_enum::detail::adl_error_category_takes_mutable_reference<named_by_const_ref>);
static_assert(not simple_enum::detail::adl_error_category_takes_mutable_reference<test_error_modern>);
static_assert(not simple_enum::detail::adl_error_category_takes_mutable_reference<named_by_rvalue_ref>);
static_assert(simple_enum::detail::adl_error_category_takes_rvalue_reference<named_by_rvalue_ref>);
static_assert(not simple_enum::detail::adl_error_category_takes_rvalue_reference<named_by_mutable_ref>);
static_assert(not simple_enum::detail::adl_error_category_takes_rvalue_reference<named_by_adl>);
static_assert(not simple_enum::detail::adl_error_category_takes_rvalue_reference<named_by_const_ref>);
static_assert(not simple_enum::detail::adl_error_category_takes_rvalue_reference<test_error_modern>);
static_assert(not simple_enum::concepts::adl_error_category_named<named_by_rvalue_ref>);
static_assert(not simple_enum::detail::adl_error_category_not_constant<named_by_mutable_ref>);
#endif
static_assert(simple_enum::concepts::adl_error_category_named<named_by_const_ref>);
static_assert(simple_enum::concepts::adl_error_category_named<named_by_adl const>);
static_assert(simple_enum::concepts::adl_error_category_named<declared_by_function>);
static_assert(simple_enum::concepts::adl_error_category_named<specialized_without_name>);
static_assert(simple_enum::concepts::adl_error_category_named<plain_error>);
static_assert(not simple_enum::concepts::adl_error_category_named<not_enumeration>);
static_assert(simple_enum::concepts::error_enum<declared_by_function>);
static_assert(simple_enum::concepts::error_enum<specialized_without_name>);
static_assert(not simple_enum::concepts::adl_error_category_named<test_error_modern>);
static_assert(not simple_enum::concepts::adl_error_category_named<int>);

static_assert(not simple_enum::concepts::error_enum<named_not_error>);
static_assert(not std::is_error_code_enum_v<named_not_error>);

static_assert(noexcept(simple_enum::make_error_code(named_by_adl::failed)));
static_assert(noexcept(simple_enum::make_unexpected_ec(named_by_adl::failed)));
static_assert(noexcept(simple_enum::generic_error_category<named_by_adl>::instance()));
  }  // namespace test_category_name

namespace
  {
template<typename enumeration>
auto category_name_of() -> std::string_view
  { return simple_enum::generic_error_category<enumeration>::instance().name(); }

suite category_name_tests = []
{
  using namespace boost::ut;
  using namespace test_category_name;

  "name from adl_error_category_name"_test = []
  {
    expect(eq("my.client"sv, category_name_of<named_by_adl>())) << "the function gives the name";
    expect(eq("my.client"sv, std::string_view{make_error_code(named_by_adl::failed).category().name()}))
      << "an error code has the category with the name from the function";
  };

  "name from a text without a zero at the end"_test
    = [] { expect(eq("adl.name"sv, category_name_of<named_without_zero>())) << "the name ends where the view ends"; };

  "empty name from adl_error_category_name"_test
    = [] { expect(eq("Empty Name"sv, category_name_of<empty_name>())) << "an empty name gives the name of the type"; };

  "name from adl_error_category_name with adl_decl_error_code"_test = [] -> void
  {
    expect(eq("by.function"sv, category_name_of<declared_by_function>()))
      << "the name comes from the function also when adl_decl_error_code marks the error codes";
  };

  "name from adl_error_category_name with a specialization without category_name"_test = [] -> void
  {
    expect(eq("from.function"sv, category_name_of<specialized_without_name>()))
      << "a specialization without category_name leaves the name to the function";
  };

  "name from adl_error_category_name taking the enumeration by const &"_test = [] -> void
  {
    expect(eq("by.const.ref"sv, category_name_of<named_by_const_ref>()))
      << "a function that takes the enumeration by const & gives the name";
  };

  "specialization before adl_error_category_name"_test = []
  {
    expect(eq("from specialization"sv, category_name_of<named_twice>()))
      << "the specialization comes first and its name ends where the view ends";
  };
};

suite modern_error_category_tests = []
{
  using namespace boost::ut;

  "generic_error_category_instance"_test = []
  {
    auto const & instance = generic_error_category<test_error_modern>::instance();
    expect("Test Error Modern"sv == instance.name());
  };

  "make_error_code_success"_test = []
  {
    auto ec = make_error_code(test_error_modern::success);
    expect(eq(0, ec.value()));
    expect(eq("Success"sv, ec.message()));
  };

  "make_error_code_failed"_test = []
  {
    auto ec = make_error_code(test_error_modern::failed_other_reason);
    expect(eq(1, ec.value()));
    expect(eq("Failed Other Reason"sv, ec.message()));
  };

  "make_error_code_unknown"_test = []
  {
    auto ec = make_error_code(test_error_modern::unknown);
    expect(eq(2, ec.value()));
    expect(eq("Unknown"sv, ec.message()));
  };

  "make_unexpected_ec_unknown"_test = []
  {
    auto ec = make_unexpected_ec(test_error_modern::unknown);
    expect(eq(make_error_code(test_error_modern::unknown), ec.error()));
    expect(eq("Unknown"sv, ec.error().message()));
  };
};
suite error_category_tests = []
{
  using namespace boost::ut;

  "generic_error_category_instance"_test = []
  {
    auto const & instance = generic_error_category<test_error>::instance();
    expect("Test Error"sv == instance.name());
  };

  "generic_error_category_instance custom name"_test = []
  {
    auto const & instance = generic_error_category<test_error_class_spec>::instance();
    expect("My Custom Error Category Name"sv == instance.name());
  };

  "make_error_code_success"_test = []
  {
    auto ec = make_error_code(test_error::success);
    expect(eq(0, ec.value()));
    expect(eq("Success"sv, ec.message()));
  };

  "make_error_code_failed"_test = []
  {
    auto ec = make_error_code(test_error::failed_other_reason);
    expect(eq(1, ec.value()));
    expect(eq("Failed Other Reason"sv, ec.message()));
  };

  "make_error_code_unknown"_test = []
  {
    auto ec = make_error_code(test_error::unknown);
    expect(eq(2, ec.value()));
    expect(eq("Unknown"sv, ec.message()));
  };

  "make_unexpected_ec_unknown"_test = []
  {
    auto ec = make_unexpected_ec(test_error::unknown);
    expect(eq(make_error_code(test_error::unknown), ec.error()));
    expect(eq("Unknown"sv, ec.error().message()));
  };
};
  }  // namespace

int main() {}
