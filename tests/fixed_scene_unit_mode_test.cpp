#include "support/fixed_scene_unit_mode_fixture.hpp"

int main() {
  using namespace fixed_scene_unit_mode_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/fixed_scene_unit_mode.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name) == std::string::npos) return 11;
    if (vector.receiver_state != 0U &&
        output.find("return=00000001 events=") == std::string::npos) return 12;
  }
  return 0;
}
