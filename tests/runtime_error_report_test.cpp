#include "support/runtime_error_report_fixture.hpp"

#include <iostream>

int main() {
  using namespace runtime_error_report_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/runtime_error_report.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: runtime error report vectors are empty\n";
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
  std::cout << "Runtime error report tests passed\n";
  return 0;
}
