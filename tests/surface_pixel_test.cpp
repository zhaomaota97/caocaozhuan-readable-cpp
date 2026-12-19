#include "support/surface_pixel_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

}  // namespace

int main() {
  using namespace surface_pixel_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_pixel.tsv");
    const auto direct = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "state-zero-replace";
    });
    if (direct == vectors.end()) return 10;
    if (!contains(run(*direct), "rect=00000003,00000004,00000001,00000001")) {
      return 11;
    }

    const auto clip = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "clip-left";
    });
    if (clip == vectors.end()) return 12;
    if (!contains(run(*clip), "rect=00000000,00000000,00000000,00000000")) {
      return 13;
    }

    const auto oriented = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "state-three-positive-orientation";
    });
    if (oriented == vectors.end()) return 14;
    if (!contains(run(*oriented), "rect=00000003,00000004,00000001,00000001")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 16;
  }
  return 0;
}
