#include "packed_scene_effect_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = packed_scene_effect_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/packed_scene_effect.tsv");
    if (vectors.size() != 16U) {
      std::cerr << "expected sixteen packed scene effect vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = packed_scene_effect_test_support::run(vector);
      const auto expected = "name=" + vector.name + " " + vector.expected;
      if (actual != expected) {
        std::cerr << "vector mismatch: " << vector.name << "\nactual:   " <<
            actual << "\nexpected: " << expected << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
