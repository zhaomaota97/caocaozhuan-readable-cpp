#include "support/window_paint_tiled_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_paint_tiled_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_paint_tiled.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_paint_tiled_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" selector=") == std::string::npos ||
        output.find(" dc=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
