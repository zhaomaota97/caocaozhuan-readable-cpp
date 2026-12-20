#include "support/scene_lifecycle_reset_fixture.hpp"

#include <string>

int main() {
  using namespace scene_lifecycle_reset_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_lifecycle_reset.tsv");
  if (vectors.size() != 9U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find(" object=") == std::string::npos) return 11;
    if (vector.operation != 0x0040284FU &&
        row.find("18fcffff18fcffff") == std::string::npos) return 12;
  }
  return 0;
}
