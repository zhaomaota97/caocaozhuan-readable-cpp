#include "support/packed_effect_event_fixture.hpp"

#include <iostream>

int main() {
  using namespace packed_effect_event_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/packed_effect_event.tsv");
  if (vectors.size() != 15U) {
    std::cerr << "FAILED: expected fifteen effect-event vectors\n";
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
  std::cout << "packed effect event tests passed\n";
  return 0;
}
