#include "support/timing_wait_fixture.hpp"

#include <string>

int main() {
  const auto vectors = timing_wait_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/timing_wait.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output = timing_wait_test_support::run(vector);
    if (output.find("name=" + vector.name) == std::string::npos ||
        output.find(" result=") == std::string::npos ||
        output.find(" deadline=") == std::string::npos ||
        output.find(" epoch=") == std::string::npos ||
        output.find(" ticks=") == std::string::npos ||
        output.find(" pumps=") == std::string::npos) {
      return 11;
    }
  }
  return 0;
}
