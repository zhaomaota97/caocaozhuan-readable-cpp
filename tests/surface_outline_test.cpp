#include "support/surface_outline_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_outline_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_outline.tsv");
    const auto basic = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "outline-basic"; });
    if (basic == vectors.end()) return 10;
    const auto basic_row = run(*basic);
    if (basic_row.find("rect=00000002,00000003,00000005,00000005") ==
        std::string::npos) {
      return 11;
    }

    const auto clipped = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "outline-left-clipped"; });
    if (clipped == vectors.end()) return 12;
    const auto clipped_row = run(*clipped);
    if (clipped_row.find("rect=00000000,00000003,00000007,00000005") ==
        std::string::npos) {
      return 13;
    }

    const auto encompassing = std::find_if(
        vectors.begin(), vectors.end(),
        [](const auto& vector) { return vector.name == "outline-encompassing"; });
    if (encompassing == vectors.end()) return 14;
    const auto encompassing_row = run(*encompassing);
    if (encompassing_row.find("rect=00000000,00000000,00000000,00000000") ==
        std::string::npos) {
      return 15;
    }
  } catch (const std::exception&) {
    return 16;
  }
  return 0;
}
