#include "support/special_terrain_assembly_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = special_terrain_assembly_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/special_terrain_assembly.tsv");
    if (vectors.empty()) return 1;
    for (const auto& vector : vectors) {
      const auto actual = special_terrain_assembly_test_support::run(vector);
      if (actual.rfind("name=" + vector.name, 0U) != 0U) return 1;
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
