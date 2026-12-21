#include "support/window_hide_sequence_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_hide_sequence_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_hide_sequence.tsv");
  if (vectors.size() != 2U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_hide_sequence_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
