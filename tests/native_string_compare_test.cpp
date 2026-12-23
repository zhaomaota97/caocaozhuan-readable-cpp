#include "support/native_string_compare_fixture.hpp"

#include <iostream>

int main() {
  using namespace native_string_compare_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/native_string_compare.tsv");
  if (vectors.size() != 15U) {
    std::cerr << "FAILED: expected fifteen string-comparison vectors\n";
    return 1;
  }

  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual != vector.expected_result) {
      std::cerr << "FAILED: " << vector.name << " expected "
                << vector.expected_result << " got " << actual << '\n';
      return 1;
    }
  }
  std::cout << "native string comparison tests passed\n";
  return 0;
}
