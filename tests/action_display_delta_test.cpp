#include "support/action_display_delta_fixture.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>

namespace {
std::uint32_t checks = 0;
void expect(bool condition) {
  ++checks;
  if (condition) return;
  std::cerr << checks << '\n';
  std::exit(1);
}
}  // namespace

int main() {
  using action_display_delta_test_support::Vector;
  using action_display_delta_test_support::run;
  expect(run(Vector{"attack", 0x3fU, 0x40U, 500U, 250U, 0x1c0U, 0U}) ==
         "name=attack result=00000034 events=condition=0000003f/"
         "item=00000040/limit=500/limit=500/");
  expect(run(Vector{"spirit", 0x40U, 0xffU, 500U, 250U, 0U, 0x40U}) ==
         "name=spirit result=000000ba events=condition=00000040/"
         "item=000000ff/limit=250/");
  expect(run(Vector{"other", 0x41U, 0x77U, 500U, 250U, 0U, 0U}) ==
         "name=other result=00000077 events=condition=00000041/"
         "item=00000077/");
  std::cout << "O\n";
  return 0;
}
