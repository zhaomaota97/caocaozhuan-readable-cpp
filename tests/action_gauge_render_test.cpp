#include "support/action_gauge_render_fixture.hpp"

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>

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
  using action_gauge_render_test_support::Vector;
  using action_gauge_render_test_support::run;
  const auto dual = run(Vector{"dual", "dual", 0U, 0x40U, 3, 0x20U, 8U,
                               0U, 500U, 250U});
  expect(dual.find("retain/fill=64:11:128:8:0:0000001f/") !=
         std::string::npos);
  expect(dual.find("score=500/") != std::string::npos);
  expect(dual.find("draw=%4u /%4u:00000020:000001f4/") != std::string::npos);
  const auto maximum = run(Vector{"max", "single", 2U, 0x40U, 3, 0xffU, 0U,
                                  0U, 500U, 250U});
  expect(maximum.find("draw=    MAX   :00000064/") != std::string::npos);
  const auto numeric = run(Vector{"numeric", "single", 2U, 0x40U, 3, 0x20U, 0U,
                                  0U, 500U, 250U});
  expect(numeric.find("draw=%4u /%4u:00000020:00000064/") != std::string::npos);
  std::cout << "O\n";
  return 0;
}
