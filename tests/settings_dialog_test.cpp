#include "support/settings_dialog_fixture.hpp"

#include <string>

int main() {
  const auto vectors = settings_dialog_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_dialog.tsv");
  if (vectors.size() != 27U) return 27;
  for (const auto& vector : vectors) {
    const auto output = settings_dialog_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos) {
      return 28;
    }
  }
  return 0;
}
