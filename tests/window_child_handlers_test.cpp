#include "support/window_child_handlers_fixture.hpp"

#include <string>

int main() {
  const auto vectors = window_child_handlers_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_child_handlers.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto output = window_child_handlers_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" ret=") == std::string::npos ||
        output.find(" trace=") == std::string::npos ||
        output.find(" object=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
