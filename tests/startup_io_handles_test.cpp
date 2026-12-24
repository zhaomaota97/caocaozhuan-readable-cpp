#include "support/startup_io_handles_fixture.hpp"

#include <iostream>

int main() {
  using namespace startup_io_handles_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_io_handles.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: startup ioinfo vectors are empty\n";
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
  std::cout << "Startup ioinfo tests passed\n";
  return 0;
}
