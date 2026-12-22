#include "support/action_dialog_list_window_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_dialog_list_window_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_list_window.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "case=" << vector.name << "\nexpected=" << vector.expected
                << "\nactual=" << actual << '\n';
      return 1;
    }
  }
  return 0;
}
