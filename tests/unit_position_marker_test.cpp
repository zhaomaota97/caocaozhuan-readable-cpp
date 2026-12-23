#include "unit_position_marker_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors =
        unit_position_marker_test_support::load_vectors(
            CAOCAO_SOURCE_DIR "/tests/vectors/unit_position_marker.tsv");
    if (vectors.empty()) {
      std::cerr << "no unit position marker vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = unit_position_marker_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "vector mismatch: " << vector.name << "\nactual:   "
                  << actual << "\nexpected: " << vector.expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
