// The view does not point into the temporary owner, only tied_to binds them: clang has to report the returned view.
#include <simple_enum/lifetime.hpp>
#include <string>
#include <string_view>

auto tied_to_temporary(char const * text) -> std::string_view
  {
  return simple_enum::tied_to(std::string{text}, std::string_view{text});
  }

auto main() -> int { return static_cast<int>(tied_to_temporary("text").size()); }
