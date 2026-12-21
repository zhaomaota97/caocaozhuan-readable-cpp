#include "support/scene_surface_composition_fixture.hpp"

#include <string>

int main() {
  using namespace scene_surface_composition_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_surface_composition.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("name=" + vector.name) == std::string::npos) return 11;
    if (row.find(" dest=") == std::string::npos) return 12;
    if (row.find(" object=") == std::string::npos) return 13;
    if (row.find(" trace=") == std::string::npos) return 14;
    if (vector.operation == "layer" &&
        row.find("config=00000000,00000000,00000000;draw=") ==
            std::string::npos) {
      return 15;
    }
    if (vector.operation == "render" &&
        row.find("frame=00000000;") == std::string::npos) {
      return 16;
    }
  }
  return 0;
}
