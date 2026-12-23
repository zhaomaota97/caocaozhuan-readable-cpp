#include "support/packed_configuration_override_fixture.hpp"

#include <iostream>

int main() {
  using namespace packed_configuration_override_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/packed_configuration_override.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: packed configuration vector file is empty\n";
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
  std::cout << "Packed configuration override tests passed\n";
  return 0;
}
