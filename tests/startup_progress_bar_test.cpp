#include "support/startup_progress_bar_fixture.hpp"

int main() {
  using namespace startup_progress_bar_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_progress_bar.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    if (output.find("name=" + vector.name) == std::string::npos) return 11;
    if (vector.editor_mode) {
      if (output.find("mode:00000001;") == std::string::npos ||
          output.find("surface:") != std::string::npos) {
        return 12;
      }
    } else if (output.find("frame+;") == std::string::npos ||
               output.find("refresh:004b6a98:00000002;") ==
                   std::string::npos) {
      return 13;
    }
  }
  return 0;
}
