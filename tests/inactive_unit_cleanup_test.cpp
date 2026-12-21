#include "support/inactive_unit_cleanup_fixture.hpp"

int main() {
  using namespace inactive_unit_cleanup_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/inactive_unit_cleanup.tsv");
  if (vectors.size() != 12U) return 10;
  for (const auto& vector : vectors) {
    const auto output = run(vector);
    const auto expected = "name=" + vector.name +
                          " events=" + vector.expected_events;
    if (output != expected) return 11;
  }
  return 0;
}
