#include "support/startup_attract_loop_fixture.hpp"

int main() {
  using namespace startup_attract_loop_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_attract_loop.tsv");
  if (vectors.size() != 9U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
