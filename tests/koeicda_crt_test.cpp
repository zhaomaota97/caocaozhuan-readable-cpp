#include "support/koeicda_crt_fixture.hpp"

#include <iostream>

int main() {
  using namespace koeicda_crt_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/koeicda_crt.tsv");
  if (vectors.empty()) return 2;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected) {
      std::cerr << "FAILED: " << vector.name << "\nactual:   " << actual
                << "\nexpected: " << vector.expected << '\n';
      return 1;
    }
  }
  std::cout << "Koeicda CRT wrapper tests passed\n";
  return 0;
}
