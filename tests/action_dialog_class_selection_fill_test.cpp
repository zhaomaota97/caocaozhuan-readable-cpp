#include "support/action_dialog_class_selection_fill_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_dialog_class_selection_fill_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR
      "/tests/vectors/action_dialog_class_selection_fill.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto expected = "name=" + vector.name + " " + vector.expected;
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "expected=" << expected << "\nactual=" << actual << '\n';
      return 1;
    }
  }
  return 0;
}
