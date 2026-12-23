#include "support/window_resource_setup_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = window_resource_setup_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_resource_setup.tsv");
    if (vectors.size() != 41U) {
      std::cerr << "unexpected window-resource vector count\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = window_resource_setup_test_support::run(vector);
      const auto expected = "name=" + vector.name + " " + vector.expected;
      if (actual != expected) {
        std::cerr << "vector mismatch: " << vector.name << "\nactual:   "
                  << actual << "\nexpected: " << expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
