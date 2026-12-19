#include "support/dialog_support_fixture.hpp"

#include <string>

int main() {
  const auto vectors = dialog_support_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_support.tsv");
  if (vectors.size() != 22U) return 10;
  for (const auto& vector : vectors) {
    const auto output = dialog_support_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" configs=") == std::string::npos ||
        output.find(" rectangles=") == std::string::npos ||
        output.find(" prepares=") == std::string::npos ||
        output.find(" windows=") == std::string::npos ||
        output.find(" reverses=") == std::string::npos ||
        output.find(" destination=") == std::string::npos ||
        output.find(" actionReads=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
