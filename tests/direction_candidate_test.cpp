#include "support/direction_candidate_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = direction_candidate_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/direction_candidate.tsv");
    if (vectors.size() < 10U) {
      std::cerr << "direction-candidate vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = direction_candidate_test_support::run(vector);
      const auto expected = " result=" +
          direction_candidate_test_support::detail::hex8(
              vector.result_offset) + " byte=" +
          direction_candidate_test_support::detail::hex8(vector.result_byte);
      if (output.find(expected) == std::string::npos) {
        std::cerr << "direction-candidate mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
