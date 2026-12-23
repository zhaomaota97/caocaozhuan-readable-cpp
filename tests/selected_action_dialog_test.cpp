#include "support/selected_action_dialog_fixture.hpp"

#include <iostream>

int main() {
  using namespace selected_action_dialog_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/selected_action_dialog.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: selected action dialog vector file is empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    const auto expected = "name=" + vector.name + " events=" +
                          vector.expected_events;
    if (actual != expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << expected << '\n';
      return 1;
    }
  }
  std::cout << "Selected action dialog tests passed\n";
  return 0;
}
