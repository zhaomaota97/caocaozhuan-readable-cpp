#include "support/surface_rectangle_intersection_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_rectangle_intersection_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_rectangle_intersection.tsv");
    const auto overlap = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "overlap";
    });
    if (overlap == vectors.end()) return 10;
    if (run(*overlap) != "name=overlap result=1 output=00000005,00000006,0000000a,0000000b") {
      return 11;
    }

    const auto disjoint = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "disjoint-x";
    });
    if (disjoint == vectors.end()) return 12;
    if (run(*disjoint).find("result=0") == std::string::npos) return 13;
  } catch (const std::exception&) {
    return 14;
  }
  return 0;
}
