#include "support/surface_pattern_pixel_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_pattern_pixel_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_pattern_pixel.tsv");
    const auto direct = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "replace";
    });
    if (direct == vectors.end()) return 10;
    const auto row = run(*direct);
    if (row.find("rect=a1b2c3d4,e5f60718,293a4b5c,6d7e8f90") == std::string::npos) {
      return 11;
    }

    const auto clipped = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "clip-left";
    });
    if (clipped == vectors.end()) return 12;
  } catch (const std::exception&) {
    return 13;
  }
  return 0;
}
