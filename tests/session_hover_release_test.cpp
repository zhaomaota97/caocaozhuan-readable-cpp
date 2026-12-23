#include "support/session_hover_release_fixture.hpp"

#include <iostream>

int main() {
  using namespace session_hover_release_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/session_hover_release.tsv");
  if (vectors.size() != 12U) {
    std::cerr << "FAILED: expected twelve session-hover vectors\n";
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
  std::cout << "session hover release tests passed\n";
  return 0;
}
