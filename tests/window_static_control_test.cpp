#include "support/window_static_control_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_static_control_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_static_control.tsv");
  if (vectors.size() != 7U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_static_control_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" events=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
