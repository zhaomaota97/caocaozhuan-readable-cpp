#include "support/environment_argument_table_fixture.hpp"

#include <iostream>

int main() {
  using namespace environment_argument_table_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/environment_argument_table.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: environment argument vectors are empty\n";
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
  std::cout << "Environment argument table tests passed\n";
  return 0;
}
