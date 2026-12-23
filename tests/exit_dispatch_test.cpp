#include "support/exit_dispatch_fixture.hpp"

#include <iostream>

int main() {
  using namespace exit_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/exit_dispatch.tsv");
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
