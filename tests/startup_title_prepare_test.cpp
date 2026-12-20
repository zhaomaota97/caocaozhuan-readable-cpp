#include "support/startup_title_prepare_fixture.hpp"

int main() {
  using namespace startup_title_prepare_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/startup_title_prepare.tsv");
  if (vectors.size() != 4U) return 10;
  for (const auto& vector : vectors) {
    if (run(vector).empty()) return 11;
  }
  return 0;
}
