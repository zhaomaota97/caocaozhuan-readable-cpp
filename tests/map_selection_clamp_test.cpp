#include "support/map_selection_clamp_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace map_selection_clamp_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_selection_clamp.tsv");
  if (vectors.size() != 20U) return 5;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    const auto actual = run(vectors[index]);
    if (actual.find("result=00000000") == std::string::npos) {
      std::cerr << "returned output pointer mismatch at row " << index + 2U
                << '\n';
      return 12;
    }
    const bool expected_record_call = vectors[index].selected != 0xFFU;
    if ((actual.find("record;") != std::string::npos) != expected_record_call) {
      std::cerr << "record call mismatch at row " << index + 2U << '\n';
      return 13;
    }
    if (actual.find("camera-x;camera-y;extent-x;extent-y;") ==
        std::string::npos) {
      std::cerr << "camera read order mismatch at row " << index + 2U << '\n';
      return 14;
    }
  }
  return 0;
}
