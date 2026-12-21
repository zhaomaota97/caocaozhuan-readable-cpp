#include "support/configuration_dialog_sequence_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace configuration_dialog_sequence_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/configuration_dialog_sequence.tsv");
  if (vectors.size() != 3U) return 5;
  for (const auto& vector : vectors) {
    const std::string expected = "name=" + vector.name +
        " events=construct;open:" + hex32(vector.instance) + ':' +
        hex32(vector.parent) + ";destroy;coherent=1";
    const auto actual = run(vector);
    if (actual != expected) {
      std::cerr << "configuration dialog trace mismatch for " << vector.name
                << ": expected " << expected << " actual " << actual
                << '\n';
      return 12;
    }
  }
  return 0;
}
