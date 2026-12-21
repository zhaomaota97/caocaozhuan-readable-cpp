#include "support/runtime_abort_bridge_fixture.hpp"

int main() {
  using namespace runtime_abort_bridge_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/runtime_abort_bridge.tsv");
  if (vectors.size() != 5U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto expected = "name=" + vector.name + ' ' + vector.expected;
    if (output != expected) return 11;
  }
  return 0;
}
