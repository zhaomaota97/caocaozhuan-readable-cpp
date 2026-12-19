#include "support/bitmap_surface_fixture.hpp"

#include <iostream>

int main() {
  const auto vectors = bitmap_surface_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/bitmap_surface.tsv");
  for (const auto& vector : vectors) {
    std::cout << bitmap_surface_test_support::run(vector) << '\n';
  }
  return 0;
}
