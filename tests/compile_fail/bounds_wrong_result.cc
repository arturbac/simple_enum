// The function has to return adl_info of the same enumeration.
#include <simple_enum/simple_enum.hpp>

enum struct state_e
  {
  idle,
  busy
  };

consteval auto adl_enum_bounds(state_e) { return 2; }

auto main() -> int { return simple_enum::enum_name(state_e::idle).empty() ? 1 : 0; }
