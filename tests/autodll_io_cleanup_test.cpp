#include "support/autodll_io_cleanup_fixture.hpp"

#include <iostream>

int main() {
  using namespace autodll_io_cleanup_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/autodll_io_cleanup.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: AutoDLL I/O cleanup vectors are empty\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "AutoDLL I/O cleanup tests passed\n";
  return 0;
}
