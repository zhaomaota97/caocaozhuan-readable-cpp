#include "support/action_window_procedures_fixture.hpp"

#include <string>

int main() {
  const auto vectors =
      action_window_procedures_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_window_procedures.tsv");
  if (vectors.size() != 13U) return 13;
  for (const auto& vector : vectors) {
    const auto output =
        action_window_procedures_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" result=") == std::string::npos) {
      return 14;
    }
  }
  return 0;
}
