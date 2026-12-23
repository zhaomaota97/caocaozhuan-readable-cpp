#include "support/action_effect_sequence_fixture.hpp"
#include <cstdlib>
#include <iostream>
int main() {
  const auto actual = action_effect_sequence_test_support::run();
  const std::string expected =
      "containers=8 loads=MEFF.E5:8,MEFF.E5:25,MEFF.E5:26,MEFF.E5:27,"
      "MEFF.E5:23,MEFF.E5:33,MEFF.E5:17,MEFF.E5:10 adds=1,2,3,4,5,6,7,8 "
      "presents=64,113,114,116,112,111,175,128 destroys=8 final=128";
  if (actual == expected) return 0;
  std::cerr << "expected: " << expected << "\nactual:   " << actual << '\n';
  return 1;
}
