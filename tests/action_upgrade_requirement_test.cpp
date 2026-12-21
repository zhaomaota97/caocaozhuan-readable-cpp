#include "support/action_upgrade_requirement_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  const auto vectors =
      action_upgrade_requirement_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_upgrade_requirement.tsv");
  if (vectors.size() < 20U) {
    std::cerr << "action-upgrade-requirement coverage is too small\n";
    return 1;
  }

  for (const auto& vector : vectors) {
    const auto output = action_upgrade_requirement_test_support::run(vector);
    const auto expected = "name=" + vector.name + " result=" +
        action_upgrade_requirement_test_support::hex8(vector.expected) +
        " events=" + vector.expected_events;
    if (output != expected) {
      std::cerr << "action-upgrade-requirement mismatch\nC++:    " << output
                << "\nexpected: " << expected << '\n';
      return 1;
    }
  }
  std::cout << "O\n";
  return 0;
}
