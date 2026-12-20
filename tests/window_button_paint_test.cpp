#include "support/window_button_paint_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_button_paint_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_button_paint.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_button_paint_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" events=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
