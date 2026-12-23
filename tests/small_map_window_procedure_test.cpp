#include "support/small_map_window_procedure_fixture.hpp"

#include <iostream>

int main() {
  using namespace small_map_window_procedure_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/small_map_window_procedure.tsv");
  if (vectors.size() != 15U) {
    std::cerr << "FAILED: expected fifteen SmallMap message vectors\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected_trace) {
      std::cerr << "FAILED: " << vector.name << "\nC++:    " << actual
                << "\nexpected: " << vector.expected_trace << '\n';
      return 1;
    }
  }
  std::cout << "SmallMap window procedure tests passed\n";
  return 0;
}
