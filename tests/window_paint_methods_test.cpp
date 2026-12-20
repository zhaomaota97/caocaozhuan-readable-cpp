#include "support/window_paint_methods_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_paint_methods_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_paint_methods.tsv");
  if (vectors.size() != 4U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_paint_methods_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
