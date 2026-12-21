#include "support/startup_ui_callbacks_fixture.hpp"

#include <string>

int main() {
  const auto vectors = startup_ui_callbacks_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_ui_callbacks.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto output = startup_ui_callbacks_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" completion=") == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
