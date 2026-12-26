// Only one of the two enumerators is not enough.
#include <simple_enum/simple_enum.hpp>

enum struct state_e
  {
  idle,
  busy,
  last = busy
  };

auto main() -> int { return simple_enum::enum_name(state_e::idle).empty() ? 1 : 0; }
