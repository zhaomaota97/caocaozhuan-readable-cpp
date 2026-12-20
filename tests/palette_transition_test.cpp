#include "support/palette_transition_fixture.hpp"

#include <string>

int main() {
  const auto vectors = palette_transition_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/palette_transition.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto output = palette_transition_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" palette=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
