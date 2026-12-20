#include "support/startup_scene_sequences_fixture.hpp"

int main() {
  using namespace startup_scene_sequences_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_scene_sequences.tsv");
  if (vectors.size() != 15U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
