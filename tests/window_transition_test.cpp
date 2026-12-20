#include "support/window_transition_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_transition_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_transition.tsv");
  if (vectors.size() != 44U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_transition_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
