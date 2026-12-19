#include "support/dialog_text_fixture.hpp"

#include <string>

int main() {
  const auto vectors = dialog_text_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_text.tsv");
  if (vectors.size() != 13U) return 10;
  for (const auto& vector : vectors) {
    const auto output = dialog_text_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" word=") == std::string::npos ||
        output.find(" interactions=") == std::string::npos ||
        output.find(" modeActions=") == std::string::npos ||
        output.find(" ticks=") == std::string::npos ||
        output.find(" pumps=") == std::string::npos ||
        output.find(" draws=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
