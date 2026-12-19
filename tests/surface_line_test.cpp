#include "support/surface_line_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace surface_line_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_line.tsv");
    const auto reversed = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "horizontal-reversed";
    });
    if (reversed == vectors.end()) return 10;
    const auto row = run(*reversed);
    if (row.find("line=0000000d,00000004,0000000c,00000004") == std::string::npos) {
      return 11;
    }
    if (row.find("rect=a1b2c3d4,e5f60718,293a4b5c,6d7e8f90") == std::string::npos) {
      return 12;
    }
  } catch (const std::exception&) {
    return 13;
  }
  return 0;
}
