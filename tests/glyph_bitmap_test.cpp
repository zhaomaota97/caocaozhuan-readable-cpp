#include "support/glyph_bitmap_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace glyph_bitmap_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/glyph_bitmap.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto blank = find("blank-a1a1");
    if (blank == vectors.end() || !has(run(*blank),
        "output=00000000000000000000000000000000000000000000000000000000"
        "00000000 events="))
      return 10;

    const auto no_copy = find("no-copy");
    if (no_copy == vectors.end() || !has(run(*no_copy),
        "pat:12345678:00000000:00000000:00000010:00000010:00000042/") ||
        !has(run(*no_copy), "dib:12345678:23456789:00000000:00000010:"
                            "004b7580:00000000/"))
      return 11;

    const auto half = find("half-row");
    if (half == vectors.end() || !has(run(*half),
        "output=0000000000000000bcbdb8b9b4b5b0b1acada8a9a4a5a0a1"
        "0000000000000000"))
      return 12;

    const auto full = find("full-row");
    if (full == vectors.end() || !has(run(*full),
        "output=bcbdb8b9b4b5b0b1acada8a9a4a5a0a19c9d9899949590918c8d"
        "888984858081"))
      return 13;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
