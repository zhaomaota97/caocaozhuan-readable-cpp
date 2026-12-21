#include "support/action_detail_window_procedure_fixture.hpp"

#include <string>

int main() {
  const auto vectors =
      action_detail_window_procedure_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_detail_window_procedure.tsv");
  if (vectors.size() != 17U) return 17;
  for (const auto& vector : vectors) {
    const auto output =
        action_detail_window_procedure_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" lock=") == std::string::npos ||
        output.find(" state=") == std::string::npos) {
      return 18;
    }
  }
  return 0;
}
