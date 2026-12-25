#include "support/startup_frame_render_fixture.hpp"

#include <string>

int main() {
  using namespace startup_frame_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_frame_render.tsv");
  if (vectors.size() != 12U) return 12;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name) == std::string::npos) return 13;
    if (output.find(" trace=") == std::string::npos) return 14;
  }

  return 0;
}
