#include "support/turn_ratio_bar_fixture.hpp"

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
  using turn_ratio_bar_test_support::Vector;
  using turn_ratio_bar_test_support::run;

  const auto normal = run(Vector{"normal", 1U, 1U, 8U});
  expect(normal.find(
      "select=00000013/retain/mode=00000007/lookup=0001b4c0/") !=
      std::string::npos);
  expect(normal.find("rect=0:0:127:7:2/") != std::string::npos);
  expect(normal.find("rect=0:0:127:7:2/") != std::string::npos);
  expect(normal.find("configure=00000004:0000001f:00000000/") !=
         std::string::npos);
  expect(normal.find("state=00000004/move=00000001:00000001/") !=
         std::string::npos);
  expect(normal.find("draw=bbd8bacfca") != std::string::npos);
  expect(normal.find("release/select=00000000/") != std::string::npos);

  const auto high = run(Vector{"high", 0x12345601U, 0xABCDEF02U, 8U});
  expect(high.find("rect=0:0:63:7:2/") != std::string::npos);

  const auto zero = run(Vector{"zero", 0U, 10U, 8U});
  expect(zero.find("rect=0:0:-1:7:2/") != std::string::npos);

  const auto maximum = run(Vector{"maximum", 255U, 1U, 8U});
  expect(maximum.find("rect=0:0:32639:7:2/") != std::string::npos);

  const auto unit_height = run(Vector{"unit-height", 1U, 1U, 1U});
  expect(unit_height.find("rect=0:0:127:0:2/") != std::string::npos);

  const auto zero_denominator =
      run(Vector{"zero-denominator", 1U, 0U, 8U});
  expect(zero_denominator.find("rect=0:0:-2:7:2/") !=
         std::string::npos);

  std::cout << "O\n";
  return 0;
}
