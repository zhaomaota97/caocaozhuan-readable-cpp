#include "support/window_scrollbar_primitive_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_scrollbar_primitive_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_scrollbar_primitive.tsv");
  if (vectors.size() != 6U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_scrollbar_primitive_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos) return 11;
  }
  return 0;
}
