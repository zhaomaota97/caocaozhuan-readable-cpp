#include "support/character_glyph_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace character_glyph_test_support;
  try {
    const auto surface = caocao::native::character_glyph_surface_parameters();
    if (surface.state != 4U || surface.color != 0xfU ||
        surface.tail_color != 0U ||
        caocao::native::character_glyph_masked_draw_enabled() != 1U) {
      return 9;
    }
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/character_glyph.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto ascii = find("ascii");
    if (ascii == vectors.end() || !has(run(*ascii), "events=glyph:00004142/"))
      return 10;

    const auto single = find("single-low");
    if (single == vectors.end() ||
        !has(run(*single), "events=glyph:0000005a/"))
      return 11;

    const auto mixed = find("mixed");
    if (mixed == vectors.end() || !has(run(*mixed), "events=glyph:00005678/"))
      return 12;

    const auto a1 = find("double-byte-a1a1");
    if (a1 == vectors.end() || !has(run(*a1), "events=glyph:0000a1a1/"))
      return 13;

    const auto high = find("high-bits");
    if (high == vectors.end() || !has(run(*high), "events=glyph:0000ccdd/"))
      return 14;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
