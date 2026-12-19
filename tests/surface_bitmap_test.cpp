#include "support/surface_bitmap_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& row, const char* text) {
  return row.find(text) != std::string::npos;
}

}  // namespace

int main() {
  using namespace surface_bitmap_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/surface_bitmap.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };
    const auto draw = find("draw-copy");
    if (draw == vectors.end() || !has(run(*draw),
        "rect=00000002,00000003,00000008,00000004")) return 10;
    const auto clipped = find("draw-clipped");
    if (clipped == vectors.end() || !has(run(*clipped),
        "rect=00000000,00000000,00000005,00000003")) return 11;
    const auto invalid = find("draw-invalid-state");
    if (invalid == vectors.end() || !has(run(*invalid),
        "rect=00000003,00000003,00000008,00000006")) return 12;
    const auto capture = find("capture-pack-basic");
    if (capture == vectors.end() || !has(run(*capture),
        "rect=00000000,00000000,00000000,00000000")) return 13;
    const auto disjoint = find("capture-no-intersection");
    if (disjoint == vectors.end() || !has(run(*disjoint),
        "rect=00000000,00000000,00000000,00000000")) return 14;
  } catch (const std::exception&) {
    return 20;
  }
  return 0;
}
