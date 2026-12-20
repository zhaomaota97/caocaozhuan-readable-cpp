#include "support/styled_text_renderer_fixture.hpp"

#include <string>

int main() {
  const auto vectors = styled_text_renderer_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/styled_text_renderer.tsv");
  if (vectors.size() != 16U) return 16;
  for (const auto& vector : vectors) {
    const auto output = styled_text_renderer_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find("draw=") == std::string::npos ||
        output.find("destroy-surface;") == std::string::npos ||
        output.find(" rect=") == std::string::npos) {
      return 17;
    }
  }
  return 0;
}
