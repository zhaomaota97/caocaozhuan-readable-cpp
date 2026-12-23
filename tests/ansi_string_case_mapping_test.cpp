#include "support/ansi_string_case_mapping_fixture.hpp"

#include <iostream>

int main() {
  const auto vectors = ansi_string_case_mapping_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/ansi_string_case_mapping.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) {
    const auto actual = ansi_string_case_mapping_test_support::run(vector);
    const auto expected = "name=" + vector.name + ' ' + vector.expected;
    if (actual != expected) return 1;
  }
  std::cout << "ANSI string-case snapshots verified";
  return 0;
}
