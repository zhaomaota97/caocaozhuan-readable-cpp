#include "support/startup_command_line_fixture.hpp"

#include <iostream>

int main() {
  using namespace startup_command_line_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_command_line.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: startup command-line vectors are empty\n";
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
  std::cout << "Startup command-line tests passed\n";
  return 0;
}
