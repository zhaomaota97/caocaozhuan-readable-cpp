#include "support/action_class_row_render_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_class_row_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_class_row_render.tsv");
  if (vectors.size() < 16U) return 2;
  for (const auto& vector : vectors) {
    if (vector.columns.empty()) return 3;
    const auto result = run(vector);
    if (result.find("name=" + vector.name) == std::string::npos) return 1;
  }
  return 0;
}
