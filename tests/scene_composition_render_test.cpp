#include "support/scene_composition_render_fixture.hpp"

#include <string>

int main() {
  using namespace scene_composition_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_composition_render.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (row.find("name=" + vector.name) == std::string::npos) return 11;
    if (row.find(" object=") == std::string::npos) return 12;
    if (row.find("trace=thread=") == std::string::npos) return 13;
    if (vector.state != 2U &&
        row.find("trace=thread=") + 6U == row.size()) return 14;
    if (vector.state == 2U &&
        row.find("reset:wait=00000001;") == std::string::npos) return 15;
  }
  return 0;
}
