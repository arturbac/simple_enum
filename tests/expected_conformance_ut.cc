// The class against the C++23 standard: the same cases pass with std::expected.
#include <simple_enum/expected.h>
#include <boost/ut.hpp>
#include <concepts>
#include <functional>
#include <memory>
#include <new>
#include <string>
#include <string_view>
#include <system_error>
#include <type_traits>
#include <utility>
#include <vector>

using namespace boost::ut;
using cxx23::expected;
using cxx23::unexpect;
using cxx23::unexpected;

// Not in an anonymous namespace: there the compiler reports the functions that only the traits use.
namespace expected_conformance
  {
inline void fail_when(bool fails)
  {
  if(fails)
    throw std::bad_alloc{};
  }

// A copy fails like the copy of a string without memory; a move never fails.
struct copy_fails_t
  {
  bool fails{true};

  copy_fails_t() = default;

  copy_fails_t(copy_fails_t const & other) : fails{other.fails} { fail_when(fails); }

  copy_fails_t(copy_fails_t &&) = default;

  auto operator=(copy_fails_t const & other) -> copy_fails_t &
    {
    fail_when(other.fails);
    fails = other.fails;
    return *this;
    }

  auto operator=(copy_fails_t &&) -> copy_fails_t & = default;

  ~copy_fails_t() = default;
  };

struct construction_fails_t
  {
  explicit construction_fails_t(int value) { fail_when(value != 0); }
  };

struct move_only_t
  {
  std::unique_ptr<int> value;
  };
  }  // namespace expected_conformance

namespace
  {
using expected_conformance::construction_fails_t;
using expected_conformance::copy_fails_t;
using expected_conformance::move_only_t;

using text_t = expected<std::string, int>;
using number_t = expected<int, int>;
using nothing_t = expected<void, int>;
using copied_text_t = expected<std::string, std::error_code>;
using copied_number_t = expected<int, std::error_code>;

static_assert(std::is_trivially_copy_constructible_v<copied_number_t>);
static_assert(std::is_trivially_destructible_v<copied_number_t>);
static_assert(not std::is_nothrow_copy_constructible_v<copied_text_t>);
static_assert(std::is_nothrow_move_constructible_v<copied_text_t>);
static_assert(std::is_copy_assignable_v<copied_text_t>);
static_assert(not std::is_copy_constructible_v<expected<move_only_t, int>>);
static_assert(not std::is_copy_assignable_v<expected<move_only_t, int>>);

static_assert(
  []
  {
    number_t result{1};
    result = unexpected{2};
    return result.error() == 2;
  }()
);

suite<"expected: exceptions reach the caller"> const exceptions_suite{
  []
  {
    "copy of a value"_test = []
    {
      expected<copy_fails_t, int> const source;
      expect(throws<std::bad_alloc>([&source] { expected<copy_fails_t, int> const copy{source}; })) << "no exception";
    };

    "copy of an error"_test = []
    {
      expected<int, copy_fails_t> const source{unexpect};
      expect(throws<std::bad_alloc>([&source] { expected<int, copy_fails_t> const copy{source}; })) << "no exception";
    };

    "copy of an error without a value type"_test = []
    {
      expected<void, copy_fails_t> const source{unexpect};
      expect(throws<std::bad_alloc>([&source] { expected<void, copy_fails_t> const copy{source}; })) << "no exception";
    };

    "construction in place"_test = []
    {
      expect(throws<std::bad_alloc>([] { expected<construction_fails_t, int> const result{std::in_place, 1}; }))
        << "no exception of the value";
      expect(throws<std::bad_alloc>([] { expected<int, construction_fails_t> const result{unexpect, 1}; }))
        << "no exception of the error";
      expect(throws<std::bad_alloc>([] { expected<void, construction_fails_t> const result{unexpect, 1}; }))
        << "no exception of the error without a value type";
    };

    "construction of unexpected"_test = []
    {
      expect(throws<std::bad_alloc>([] { unexpected<construction_fails_t> const error{1}; })) << "no exception";
      expect(throws<std::bad_alloc>([] { unexpected<construction_fails_t> const error{std::in_place, 1}; }))
        << "no exception in place";
    };

    "a failed assignment keeps the old error"_test = []
    {
      expected<copy_fails_t, int> target{unexpect, 1};
      expected<copy_fails_t, int> const source;
      expect(throws<std::bad_alloc>([&target, &source] { target = source; })) << "no exception";
      expect(fatal(not target.has_value())) << "the error is lost";
      expect(target.error() == 1_i) << "error" << target.error();
    };

    "value() without a value"_test = []
    {
      expect(
        throws<cxx23::bad_expected_access<int>>(
          []
          {
            number_t const result{unexpect, 3};
            static_cast<void>(result.value());
          }
        )
      ) << "no exception of the class";
      expect(
        throws<std::exception>(
          []
          {
            nothing_t const result{unexpect, 3};
            result.value();
          }
        )
      ) << "no std::exception";
    };
  }
};

suite<"expected: construction and assignment"> const construction_suite{
  []
  {
    "in place with any number of arguments"_test = []
    {
      expect(text_t{std::in_place}.value().empty()) << "no arguments";
      expect(text_t{std::in_place, 3U, 'A'}.value() == "AAA") << "two arguments";
      expect(expected<int, std::string>{unexpect, 3U, 'A'}.error() == "AAA") << "two arguments of the error";
      expect(expected<std::vector<int>, int>{std::in_place, {1, 2}}.value().size() == 2_ul) << "a list";
    };

    "unexpected in place takes a constructor and not a list"_test = []
    {
      unexpected<std::string> const error{std::in_place, 3U, 'A'};
      expect(error.error() == "AAA") << error.error();
    };

    "conversion of another expected"_test = []
    {
      expect(expected<long, long>{number_t{1}}.value() == 1_l) << "a value";
      expect(expected<long, long>{number_t{unexpect, 4}}.error() == 4_l) << "an error";
      expect(expected<void, long>{nothing_t{unexpect, 4}}.error() == 4_l) << "an error without a value type";
    };

    "conversion to bool takes the value and not has_value()"_test = []
    {
      expected<bool, int> const result{number_t{0}};
      expect(fatal(result.has_value())) << "no value";
      expect(not result.value()) << "has_value() was taken";
    };

    "return of a value and of an error"_test = []
    {
      auto const find{
        [](bool found) -> copied_text_t
        {
          if(found)
            return "text";
          return unexpected{std::make_error_code(std::errc::io_error)};
        }
      };
      expect(find(true).value() == "text") << "no value";
      expect(find(false).error() == std::errc::io_error) << "no error";
    };

    "a value that only moves"_test = []
    {
      expected<std::unique_ptr<int>, int> source{std::make_unique<int>(3)};
      expected<std::unique_ptr<int>, int> const target{std::move(source)};
      expect(*target.value() == 3_i) << "value" << *target.value();
    };

    "assignment changes between a value and an error"_test = []
    {
      text_t target{"first"};
      target = unexpected{3};
      expect(target.error() == 3_i) << "error" << target.error();
      target = "second";
      expect(target.value() == "second") << "no value";
      text_t const source{unexpect, 4};
      target = source;
      expect(target.error() == 4_i) << "error" << target.error();
    };

    "emplace after an error"_test = []
    {
      expected<std::unique_ptr<int>, int> target{unexpect, 1};
      target.emplace(std::make_unique<int>(3));
      expect(*target.value() == 3_i) << "value" << *target.value();
    };

    "swap of a value and an error"_test = []
    {
      text_t left{"text"};
      text_t right{unexpect, 3};
      swap(left, right);
      expect(left.error() == 3_i and right.value() == "text") << "not swapped";
      nothing_t empty;
      nothing_t failed{unexpect, 3};
      empty.swap(failed);
      expect(empty.error() == 3_i and failed.has_value()) << "not swapped without a value type";
    };

    "comparison of a function whose type names expected"_test = []
    {
      using callback_t = std::function<int(expected<std::string_view, int>)>;
      callback_t const callback{[](expected<std::string_view, int> const & text) { return text.error_or(0); }};
      expect(callback != nullptr) << "an empty function";
      expect(callback(unexpected{3}) == 3_i) << "a wrong error";
    };

    "comparison with an error that only moves"_test = []
    {
      expected<int, move_only_t> const result{1};
      expect(result == 1) << "a value and a number";
    };

    "comparison"_test = []
    {
      expect(number_t{1} == number_t{1}) << "equal values";
      expect(number_t{1} == 1) << "a value and a number";
      expect(number_t{1} != unexpected{1}) << "a value and an error";
      expect(nothing_t{} == nothing_t{}) << "without a value type";
    };
  }
};

suite<"expected: other results from a result"> const monadic_suite{
  []
  {
    "value_or and error_or"_test = []
    {
      text_t const failed{unexpect, 1};
      expect(failed.value_or("other") == "other") << "value_or";
      expect(failed.value_or({}).empty()) << "value_or of braces";
      expect(failed.error_or(5) == 1_i) << "error_or of an error";
      expect(number_t{1}.error_or(5) == 5_i) << "error_or of a value";
      expect(nothing_t{}.error_or(5) == 5_i) << "error_or without a value type";
      expect(nothing_t{unexpect, 1}.error_or(5) == 1_i) << "error_or of an error without a value type";
    };

    "or_else of a variable and of a temporary"_test = []
    {
      auto const recover{[](int error) -> expected<int, long> { return error + 1; }};
      number_t failed{unexpect, 1};
      number_t const constant{unexpect, 1};
      expect(failed.or_else(recover).value() == 2_i) << "a variable";
      expect(constant.or_else(recover).value() == 2_i) << "a constant";
      expect(number_t{unexpect, 1}.or_else(recover).value() == 2_i) << "a temporary";
      nothing_t const nothing;
      expect(nothing.or_else([](int) -> nothing_t { return {}; }).has_value()) << "without a value type";
    };

    "transform"_test = []
    {
      number_t const one{1};
      int seen{};
      expect(one.transform([](int value) { return value + 1; }).value() == 2_i) << "to a value";
      expect(one.transform([&seen](int value) { seen = value; }).has_value()) << "to void";
      expect(seen == 1_i) << "the function was not called" << seen;
    };

    "transform_error"_test = []
    {
      number_t const failed{unexpect, 1};
      expect(failed.transform_error([](int error) { return error + 1; }).error() == 2_i) << "a copy";
      auto const moved{failed.transform_error([](int error) { return move_only_t{std::make_unique<int>(error)}; })};
      expect(*moved.error().value == 1_i) << "an error that only moves";
    };

    "and_then"_test = []
    {
      expect(
        number_t{1}
          .and_then([](int value) -> expected<long, int> { return value + 1; })
          .value()
        == 2_l
      ) << "a value";
      expect(
        nothing_t{}
          .and_then([]() -> expected<long, int> { return 7; })
          .value()
        == 7_l
      ) << "without a value type";
    };
  }
};
  }  // namespace

auto main() -> int {}
