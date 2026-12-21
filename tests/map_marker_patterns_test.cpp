#include "support/map_marker_patterns_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors =
      map_marker_patterns_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/map_marker_patterns.tsv");
  if (vectors.size() != 12U) return 10;
  if (!contains(map_marker_patterns_test_support::run(vectors[0]),
                "\t3:2,4:3,3:4,2:3,\t0203")) {
    return 11;
  }
  if (!contains(map_marker_patterns_test_support::run(vectors[8]),
                "\t0:0,1:0,2:0,3:0,4:0,0:1,")) {
    return 12;
  }
  return 0;
}
