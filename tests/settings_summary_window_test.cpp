#include "support/settings_summary_window_fixture.hpp"

#include <string>

int main() {
  const auto vectors = settings_summary_window_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_summary_window.tsv");
  if (vectors.size() != 11U) return 11;
  for (const auto& vector : vectors) {
    const auto output = settings_summary_window_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 12;
    }
  }
  return 0;
}
