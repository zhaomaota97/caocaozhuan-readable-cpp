#include "support/scene_object_table_lifecycle_fixture.hpp"

#include <string>

int main() {
  using namespace scene_object_table_lifecycle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_object_table_lifecycle.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.operation == 0x004034B0U) {
      if (row.find(" result=void") == std::string::npos) return 11;
    } else if (row.find(" result=object") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
