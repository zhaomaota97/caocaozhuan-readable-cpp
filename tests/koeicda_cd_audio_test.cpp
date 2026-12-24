#include "support/koeicda_cd_audio_fixture.hpp"

#include <iostream>

int main() {
  using namespace koeicda_cd_audio_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_cd_audio.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "Koeicda CD audio tests passed\n";
  return 0;
}
