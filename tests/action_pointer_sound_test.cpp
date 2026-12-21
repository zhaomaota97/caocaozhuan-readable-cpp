#include "support/action_pointer_sound_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_pointer_sound_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_pointer_sound.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto expected = "dispatch=" + hex(vector.selector & 0xffU, 2) +
        ":ffff;";
    const auto row = run(vector);
    if (row.find(expected) == std::string::npos) {
      std::cerr << vector.name << ": wrong dispatch trace\n";
      return 11;
    }
  }
  return 0;
}
