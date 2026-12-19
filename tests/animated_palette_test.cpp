#include "support/animated_palette_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace animated_palette_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/animated_palette.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto clamped = find("mode-seven-clamp");
    if (clamped == vectors.end() || !has(run(*clamped),
        "animate:21000000:000000f2:00000004:"))
      return 10;

    const auto legacy = find("legacy-three-surfaces");
    if (legacy == vectors.end() || !has(run(*legacy),
        "dib:30000000:00000000:00000100:") ||
        !has(run(*legacy), "dib:32000000:00000000:00000100:"))
      return 11;

    const auto skipped = find("below-ten-source-skip");
    if (skipped == vectors.end() || !has(run(*skipped),
        "animate:21000000:0000000a:00000004:"))
      return 12;

    const auto high_shift = find("high-shift-clears");
    if (high_shift == vectors.end() || !has(run(*high_shift),
        "caps:50000000:0000000c/releasedc:00000000:50000000/"))
      return 13;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
