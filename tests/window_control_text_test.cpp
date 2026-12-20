#include "support/window_control_text_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_control_text_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_control_text.tsv");
  if (vectors.size() != 4U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_control_text_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" events=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
