// The test expected_ignored compiles this file: the compiler has to report both ignored results.
#include <simple_enum/expected.h>

auto save() -> cxx23::expected<int, int>;
auto store() -> cxx23::expected<void, int>;

void ignore_results()
  {
  save();
  store();
  }
