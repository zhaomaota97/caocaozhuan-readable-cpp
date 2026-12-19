#include "support/surface_horizontal_line_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool contains(const std::string& value, const std::string& needle) noexcept {
  return value.find(needle) != std::string::npos;
}

}  // namespace

int main() {
  using namespace surface_horizontal_line_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_horizontal_line.tsv");
    const auto replace = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "replace";
    });
    if (replace == vectors.end()) return 10;
    const auto replace_row = run(*replace);
    if (!contains(replace_row, "rect=a1b2c3d4,e5f60718,293a4b5c,6d7e8f90")) {
      return 11;
    }

    const auto negative = std::find_if(vectors.begin(), vectors.end(), [](const auto& vector) {
      return vector.name == "negative-span";
    });
    if (negative == vectors.end()) return 12;
    if (!contains(run(*negative), "buffer=")) return 13;
  } catch (const std::exception&) {
    return 14;
  }
  return 0;
}
