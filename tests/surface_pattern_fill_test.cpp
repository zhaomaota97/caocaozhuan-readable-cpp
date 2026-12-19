#include "support/surface_pattern_fill_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_pattern_fill_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_pattern_fill.tsv");
    const auto basic = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "fill-basic"; });
    if (basic == vectors.end()) return 10;
    const auto basic_row = run(*basic);
    if (basic_row.find("rect=00000002,00000003,00000005,00000003") ==
        std::string::npos) {
      return 11;
    }

    const auto clipped = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "fill-clipped"; });
    if (clipped == vectors.end()) return 12;
    const auto clipped_row = run(*clipped);
    if (clipped_row.find("rect=00000001,00000002,00000007,00000005") ==
        std::string::npos) {
      return 13;
    }

    const auto disjoint = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "fill-disjoint"; });
    if (disjoint == vectors.end()) return 14;
    const auto disjoint_row = run(*disjoint);
    if (disjoint_row.find("rect=00000000,00000000,00000000,00000000") ==
        std::string::npos) {
      return 15;
    }
  } catch (const std::exception&) {
    return 16;
  }
  return 0;
}
