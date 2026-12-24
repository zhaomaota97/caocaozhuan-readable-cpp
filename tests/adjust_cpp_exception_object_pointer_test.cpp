#include "support/adjust_cpp_exception_object_pointer_fixture.hpp"

int main() {
  using namespace adjust_cpp_exception_object_pointer_test_support;
  const Vector direct{"direct", 0x10U, -1, 6, 7, 0x10U};
  if (run(direct) != "name=direct delta=00000010") return 1;

  const Vector virtual_base{"virtual", 0U, 4, -8, -0x20, 0xFFFFFFE4U};
  if (run(virtual_base) != "name=virtual delta=FFFFFFE4") return 2;
  return 0;
}
