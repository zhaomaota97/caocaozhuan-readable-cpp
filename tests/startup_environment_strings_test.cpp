#include "support/startup_environment_strings_fixture.hpp"

#include <iostream>

int main() {
  using namespace startup_environment_strings_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_environment_strings.tsv");
  if (vectors.empty()) {
    std::cerr << "FAILED: startup environment vectors are empty\n";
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
  std::cout << "Startup environment-string tests passed\n";
  return 0;
}
