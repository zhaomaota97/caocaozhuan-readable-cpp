#include "support/unit_sprite_render_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace unit_sprite_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_sprite_render.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [&](const auto& row) {
      return row.name == name;
    });
  };

  if (!has(run(*find("select-predicate")), "lookup=0000b400:") ||
      !has(run(*find("select-double-class")), "lookup=0000ea00:") ||
      !has(run(*find("select-action-class")), "lookup=0001d400:")) return 10;
  if (!has(run(*find("render-water-48")), "lookup=000027c0:") ||
      !has(run(*find("render-water-64")), "lookup=00004bc0:") ||
      !has(run(*find("render-mountain-48")), "lookup=000039c0:") ||
      !has(run(*find("render-action13-class1-even")),
           "reverse=00000030:00000030:")) return 11;
  if (!has(run(*find("draw-all-status-even")),
           "bitmap=0000001c:00000010:00000010:00000010:00000004:") ||
      !has(run(*find("draw-bit4-only")),
           "bitmap=00000004:00000010:") ||
      !has(run(*find("draw-bit4-only-odd")),
           "bitmap=0000001c:00000010:") ||
      !has(run(*find("draw-tint")), "tint=00000030:00000030:00000004:")) {
    return 12;
  }
  return 0;
}
