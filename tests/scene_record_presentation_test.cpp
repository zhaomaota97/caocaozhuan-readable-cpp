#include "support/scene_record_presentation_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

int main() {
  using namespace scene_record_presentation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_record_presentation.tsv");
  if (vectors.empty()) return 10;
  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    const auto suffix = " trace=" + vector.expected_trace;
    if (row.size() < suffix.size() ||
        row.compare(row.size() - suffix.size(), suffix.size(), suffix) != 0) {
      std::cerr << vector.name << ": unexpected trace\n";
      return 11;
    }
  }
  return 0;
}
