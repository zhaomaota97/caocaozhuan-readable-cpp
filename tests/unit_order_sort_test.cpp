#include "support/unit_order_sort_fixture.hpp"

#include <iostream>

int main() {
  using namespace unit_order_sort_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_order_sort.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: unit-order vector file is empty\n";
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
  std::cout << "Unit-order sort tests passed\n";
  return 0;
}
