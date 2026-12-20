#include "support/dialog_window_fixture.hpp"

#include <string>

int main() {
  const auto vectors = dialog_window_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_window.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output = dialog_window_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
