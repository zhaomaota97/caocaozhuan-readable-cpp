#include "support/ansi_character_flags_fixture.hpp"

#include <exception>
#include <iostream>

int main() {
  try {
    const auto vectors = ansi_character_flags_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/ansi_character_flags.tsv");
    if (vectors.size() != 20U) {
      std::cerr << "unexpected ANSI character-flag vector count\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = ansi_character_flags_test_support::run(vector);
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
