#include "unit_action_growth_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors =
        unit_action_growth_test_support::load_vectors(
            CAOCAO_SOURCE_DIR "/tests/vectors/unit_action_growth.tsv");
    if (vectors.empty()) {
      std::cerr << "no unit action growth vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = unit_action_growth_test_support::run(vector);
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
