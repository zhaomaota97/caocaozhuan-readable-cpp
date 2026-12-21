#include "support/startup_window_text_fixture.hpp"

int main() {
  using namespace startup_window_text_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_window_text.tsv");
  if (vectors.size() != 10U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.empty()) return 11;
    if (output.find("name=" + vector.name) == std::string::npos) return 12;
    if (vector.editor_mode != 0U) {
      if (output.find("mode:00000001;") == std::string::npos ||
          output.find("surface:") != std::string::npos) {
        return 13;
      }
    } else {
      if (output.find("frame+;") == std::string::npos ||
          output.find("surface-mode:00000007;") == std::string::npos ||
          output.find("refresh:") == std::string::npos) {
        return 14;
      }
    }
  }
  return 0;
}
