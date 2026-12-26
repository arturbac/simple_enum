// A name of the error category of another type than std::string_view is an error, not a silent name of the type.
#include <simple_enum/generic_error_category_impl.hpp>

namespace app
  {
enum struct failure_e
  {
  timeout = 1,
  refused
  };

consteval auto adl_enum_bounds(failure_e)
  { return simple_enum::adl_info{failure_e::timeout, failure_e::refused, true}; }

consteval auto adl_error_category_name(failure_e) { return "app.failure"; }
  }  // namespace app

auto main() -> int { return simple_enum::make_error_code(app::failure_e::timeout).category().name()[0] == 'a' ? 0 : 1; }
