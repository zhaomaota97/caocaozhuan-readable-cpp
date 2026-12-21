#include "support/load_state_sequence_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace load_state_sequence_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/load_state_sequence.tsv");
  if (vectors.size() != 11U) return 5;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    std::string expected = "name=" + vector.name + " events=mode:" +
        hex32(vector.mode) + ";load;";
    if (vector.load_result != 0U) {
      expected += "menu:00000000;";
      const auto mode = static_cast<std::uint8_t>(vector.mode);
      if (mode == 2U) {
        expected += "clear:00496f38;fade;close:00496f38;";
      } else if (mode == 3U) {
        expected += "store:004b3d08:00000005;";
      }
    }
    expected += "result=" + hex32(vector.load_result);
    if (actual != expected) {
      std::cerr << "load-state trace mismatch for " << vector.name
                << ": expected " << expected << " actual " << actual
                << '\n';
      return 12;
    }
  }
  return 0;
}
