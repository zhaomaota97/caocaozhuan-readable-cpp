#include "support/action_detail_hover_fixture.hpp"

#include <string>

int main() {
  const auto vectors = action_detail_hover_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_detail_hover.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output = action_detail_hover_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" events=") == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" state=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
