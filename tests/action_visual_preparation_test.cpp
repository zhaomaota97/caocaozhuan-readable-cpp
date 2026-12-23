#include "support/action_visual_preparation_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = action_visual_preparation_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/action_visual_preparation.tsv");
    if (vectors.size() != 12U) return 1;
    for (const auto& vector : vectors) {
      const auto actual = action_visual_preparation_test_support::run(vector);
      const std::string expected = std::string{'n', 'a', 'm', 'e', '='} +
          vector.name + std::string{' '} + vector.expected;
      if (actual != expected) {
        std::cerr << actual << '\n' << expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
