#include "support/surface_clipped_line_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_clipped_line_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_clipped_line.tsv");
    const auto vertical = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "vertical-basic"; });
    if (vertical == vectors.end()) return 10;
    const auto vertical_row = run(*vertical);
    if (vertical_row.find("rect=00000005,00000003,00000001,00000005") ==
        std::string::npos) {
      return 11;
    }

    const auto horizontal = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "horizontal-clipped"; });
    if (horizontal == vectors.end()) return 12;
    const auto horizontal_row = run(*horizontal);
    if (horizontal_row.find("rect=00000001,00000004,00000008,00000001") ==
        std::string::npos) {
      return 13;
    }

    const auto diagonal = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "diagonal-clipped"; });
    if (diagonal == vectors.end()) return 14;
    const auto diagonal_row = run(*diagonal);
    if (diagonal_row.find("rect=00000001,00000002,00000006,00000006") ==
        std::string::npos) {
      return 15;
    }
  } catch (const std::exception&) {
    return 16;
  }
  return 0;
}
