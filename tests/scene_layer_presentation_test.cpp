#include "support/scene_layer_presentation_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

int main() {
  using namespace scene_layer_presentation_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_layer_presentation.tsv");
  if (vectors.empty()) return 10;

  for (const auto& vector : vectors) {
    Buffer buffer{};
    const auto row = run(vector, buffer);
    const auto marker = row.find(" result=");
    if (marker == std::string::npos ||
        parse_hex(row.substr(marker + 8U, 8U)) !=
            parse_hex(vector.expected_result)) {
      std::cerr << vector.name << ": unexpected result\n";
      return 11;
    }
    const auto suffix = " trace=" + vector.expected_trace;
    if (row.size() < suffix.size() ||
        row.compare(row.size() - suffix.size(), suffix.size(), suffix) != 0) {
      std::cerr << vector.name << ": unexpected trace\n";
      return 12;
    }
  }
  return 0;
}
