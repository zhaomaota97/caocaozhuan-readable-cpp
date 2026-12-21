#include "support/map_camera_initialization_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors =
      map_camera_initialization_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/map_camera_initialization.tsv");
  if (vectors.size() != 12U) return 10;

  const auto maximum =
      map_camera_initialization_test_support::run(vectors[2]);
  if (!contains(maximum,
                "00000000\t00000000\t00002FD0\t00002FD0\t000000FF")) {
    return 11;
  }
  const auto wrapped =
      map_camera_initialization_test_support::run(vectors[9]);
  if (!contains(wrapped, "00000000\tFFFFFFE0\t00000000\t00000000")) {
    return 12;
  }
  const auto negative =
      map_camera_initialization_test_support::run(vectors[6]);
  if (!contains(negative, "FFFFFFFF\tFFFFFFFE\t00000030\t00000030")) {
    return 13;
  }
  return 0;
}
