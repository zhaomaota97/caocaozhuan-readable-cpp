#include "support/combat_score_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = combat_score_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/combat_score.tsv");
    if (vectors.size() < 30U) {
      std::cerr << "combat-score vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = combat_score_test_support::run(vector);
      const auto expected = " result=" +
          combat_score_test_support::detail::hex8(vector.expected);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "combat-score mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
