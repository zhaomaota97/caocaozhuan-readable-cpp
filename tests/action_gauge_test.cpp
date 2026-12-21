#include "support/action_gauge_fixture.hpp"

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
  using action_gauge_test_support::Vector;
  using action_gauge_test_support::run;
  expect(run(Vector{"zero", 0U, 500U, 250U}) ==
         "name=zero result=00000040 events=limit=500/");
  expect(run(Vector{"one", 1U, 250U, 100U}) ==
         "name=one result=00000033 events=limit=250/");
  expect(run(Vector{"two-sentinel", 2U, 1U, 0xffU}) ==
         "name=two-sentinel result=00000080 events=");
  expect(run(Vector{"three", 3U, 1U, 0xffU}) ==
         "name=three result=00000146 events=");
  expect(run(Vector{"high-low-byte", 2U, 1U, 0x1ffU}) ==
         "name=high-low-byte result=00000080 events=");
  std::cout << "O\n";
  return 0;
}
