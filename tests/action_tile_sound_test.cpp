#include "support/action_tile_sound_fixture.hpp"

#include <iostream>

int main() {
  using namespace action_tile_sound_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_tile_sound.tsv");
  if (vectors.size() != 31U) return 10;

  for (const auto& vector : vectors) {
    const auto row = run(vector);
    if (vector.expected_sound < 0) {
      if (row.find("action=") != std::string::npos ||
          row.find("sound=") != std::string::npos) {
        std::cerr << vector.name << ": expected early return\n";
        return 11;
      }
      continue;
    }

    const auto sound = hex(static_cast<std::uint32_t>(vector.expected_sound), 2);
    if (row.find("sound=004b69b0:" + sound + ":00000000;") ==
        std::string::npos) {
      std::cerr << vector.name << ": wrong sound trace\n";
      return 12;
    }
  }
  return 0;
}
