// A name of the error category that is not known at compile time is an error.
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

inline std::string_view runtime_name{"app.failure"};

inline auto adl_error_category_name(failure_e) -> std::string_view { return runtime_name; }
  }  // namespace app

auto main() -> int { return simple_enum::make_error_code(app::failure_e::timeout).category().name()[0] == 'a' ? 0 : 1; }
