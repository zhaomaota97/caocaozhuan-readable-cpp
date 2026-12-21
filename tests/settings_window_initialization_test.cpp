#include "support/settings_window_initialization_fixture.hpp"

#include <string>

int main() {
  const auto vectors = settings_window_initialization_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/settings_window_initialization.tsv");
  if (vectors.size() != 4U) return 4;
  for (const auto& vector : vectors) {
    const auto output = settings_window_initialization_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" flag=") == std::string::npos ||
        output.find(" tabs=") == std::string::npos ||
        output.find(" last-select=") == std::string::npos) {
      return 5;
    }
  }
  return 0;
}
