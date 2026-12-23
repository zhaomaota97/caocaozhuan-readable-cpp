#include "support/display_format_state_fixture.hpp"

#include <iostream>

int main() {
  using namespace display_format_state_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/display_format_state.tsv");
  if (vectors.size() != 8U) return 10;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    if (actual.rfind(vector.name + '|', 0U) != 0U) return 11;
  }

  const auto standard = run(vectors[0]);
  const auto surfaces = standard.find("surfaces;");
  const auto dimensions = standard.find("dimensions=00000280:000001e0;");
  const auto pair = standard.find("pair=00000000;");
  const auto mode = standard.find("mode=00000003;");
  if (surfaces == std::string::npos || dimensions == std::string::npos ||
      pair == std::string::npos || mode == std::string::npos ||
      !(surfaces < dimensions && dimensions < pair && pair < mode)) return 12;

  const auto nonzero = run(vectors[2]);
  if (nonzero.find(
          "004bcc20:12345678;004bcc24:12345678;") ==
      std::string::npos) return 13;

  const auto high = run(vectors[4]);
  if (high.find("004bcc28:ffffffff;004bcc2c:80000000;") ==
      std::string::npos) return 14;
  return 0;
}
