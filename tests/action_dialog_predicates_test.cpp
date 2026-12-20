#include "support/action_dialog_predicates_fixture.hpp"

#include <string>

int main() {
  const auto vectors = action_dialog_predicates_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_dialog_predicates.tsv");
  if (vectors.size() != 11U) return 10;
  for (const auto& vector : vectors) {
    const auto output = action_dialog_predicates_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" ret=") == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" record=") == std::string::npos ||
        output.find(" equipment=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
