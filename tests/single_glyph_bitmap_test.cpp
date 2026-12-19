#include "support/single_glyph_bitmap_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace single_glyph_bitmap_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/single_glyph_bitmap.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto blank = find("blank-space");
    if (blank == vectors.end() || !has(run(*blank),
        "output=00000000000000000000000000000000 events="))
      return 10;

    const auto full = find("full-row");
    if (full == vectors.end() || !has(run(*full),
        "output=bcb8b4b0aca8a4a09c9894908c888480"))
      return 11;

    const auto half = find("half-row");
    if (half == vectors.end() || !has(run(*half),
        "output=00000000bcb8b4b0aca8a4a000000000"))
      return 12;

    const auto odd = find("odd-clip");
    if (odd == vectors.end() || !has(run(*odd),
        "text:12345678:00000000:00000000:00000001:41/"))
      return 13;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
