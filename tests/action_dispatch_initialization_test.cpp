#include "support/action_dispatch_initialization_fixture.hpp"
#include <cstdlib>
#include <iostream>
#include <string>
namespace {
void expect_equal(const std::string& actual, const std::string& expected) {
  if (actual == expected) return;
  std::cerr << "expected: " << expected << "\nactual:   " << actual << '\n';
  std::exit(1);
}
}  // namespace
int main() {
  namespace support = action_dispatch_initialization_test_support;
  expect_equal(
      support::run(7U, 3U, 2U, 0U, 7U, 0x21U, 0x82U),
      "linked=2 flag=1 class=33 branch=130 trace=unit=3;record=2;"
      "fill=728,116,0;fill=13,116,255;fill=132,116,0;fill=597,116,0;"
      "record=2;");
  expect_equal(
      support::run(0U, 0x12U, 4U, 1U, 7U, 0x31U, 0x90U),
      "linked=4 flag=1 class=49 branch=144 trace=unit=18;record=4;"
      "fill=728,116,0;fill=13,116,255;fill=132,116,0;fill=597,116,0;"
      "record=4;");
  return 0;
}
