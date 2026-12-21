#include "support/map_cursor_position_fixture.hpp"

#include <array>

int main() {
  using namespace map_cursor_position_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_cursor_position.tsv");
  if (vectors.size() < 14U) return 10;

  const auto first = run(vectors[0]);
  if (first.position != std::array<std::uint8_t, 2>{1, 2}) return 11;

  const auto unchanged = run(vectors[1]);
  if (unchanged.position != first.position) return 12;

  const auto outside = run(vectors[2]);
  if (outside.position != std::array<std::uint8_t, 2>{0xFF, 0xFF}) return 13;

  const auto inactive = run(vectors[8]);
  if (inactive.position != std::array<std::uint8_t, 2>{0xFF, 0xFF}) return 14;

  const auto negative = run(vectors[9]);
  if (negative.trace.empty()) return 15;
  return 0;
}
