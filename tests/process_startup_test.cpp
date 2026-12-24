#include "support/process_startup_fixture.hpp"

#include <iostream>

int main() {
  using namespace process_startup_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/process_startup.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "Process startup tests passed\n";
  return 0;
}
