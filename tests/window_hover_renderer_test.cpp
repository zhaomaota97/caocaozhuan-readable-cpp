#include "support/window_hover_renderer_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_hover_renderer_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_hover_renderer.tsv");
  if (vectors.size() != 11U) return 11;
  for (const auto& vector : vectors) {
    const auto output = window_hover_renderer_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" block=") == std::string::npos ||
        output.find(" client=") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
