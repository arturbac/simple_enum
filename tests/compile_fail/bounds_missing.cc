// An enumeration without bounds: the message has to name bounded_enum and adl_enum_bounds.
#include <simple_enum/simple_enum.hpp>

enum struct state_e
  {
  idle,
  busy
  };

auto main() -> int { return simple_enum::enum_name(state_e::idle).empty() ? 1 : 0; }
