#include "support/startup_resource_helpers_fixture.hpp"

int main() {
  using namespace startup_resource_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_resource_helpers.tsv");
  if (vectors.size() != 13U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
