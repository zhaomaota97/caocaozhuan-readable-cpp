#include "support/autodll_runtime_heap_fixture.hpp"

#include <iostream>

int main() {
  using namespace autodll_runtime_heap_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/autodll_runtime_heap.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: AutoDLL heap vectors are empty\n";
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
  std::cout << "AutoDLL runtime heap tests passed\n";
  return 0;
}
