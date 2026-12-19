#include "support/neighbor_coordinates_fixture.hpp"

#include <iostream>

int main() {
  try {
    const auto vectors = neighbor_coordinates_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/neighbor_coordinates.tsv");
    if (vectors.size() < 10U) {
      std::cerr << "neighbor-coordinates vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      (void)neighbor_coordinates_test_support::run(vector);
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
