// The number of values as the last enumerator is not a value of the enumeration.
#include <simple_enum/simple_enum.hpp>

enum struct state_e : unsigned char
  {
  idle,
  busy,
  count
  };

consteval auto adl_enum_bounds(state_e) { return simple_enum::adl_info{state_e::idle, state_e::busy}; }

auto main() -> int { return simple_enum::enum_name(state_e::idle).empty() ? 1 : 0; }
