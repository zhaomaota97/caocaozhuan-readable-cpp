#include "support/tile_lookup_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  try {
    const auto vectors = tile_lookup_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/tile_lookup.tsv");
    if (vectors.size() < 15U) {
      std::cerr << "tile-lookup vector coverage is too small\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto output = tile_lookup_test_support::run(vector);
      const auto expected = "result=" +
          tile_lookup_test_support::detail::hex8(vector.expected);
      const auto occupant_expected = " occupant=" +
          tile_lookup_test_support::detail::hex8(vector.occupant_expected);
      if (output.find(expected) == std::string::npos ||
          output.find(occupant_expected) == std::string::npos) {
        std::cerr << "tile-lookup mismatch: " << output << '\n';
        return 1;
      }
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
  return 0;
}
