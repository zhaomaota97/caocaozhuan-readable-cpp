#include "support/map_region_render_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

std::size_t count(const std::string& text, const char* fragment) {
  std::size_t result = 0U;
  std::size_t offset = 0U;
  while ((offset = text.find(fragment, offset)) != std::string::npos) {
    ++result;
    offset += std::char_traits<char>::length(fragment);
  }
  return result;
}

}  // namespace

int main() {
  using namespace map_region_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_region_render.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [&](const auto& row) {
      return row.name == name;
    });
  };

  const auto empty = run(*find("empty"));
  if (!has(empty, "trace=lookup=M:00000000;lookup=L:00000000;"
                  "lookup=L:00000000;lookup=L:00000000;"
                  "lookup=K:00000000;retain;pump;release;")) return 10;

  const auto clear = run(*find("clear-cell"));
  if (!has(clear, "pump;pump;occupy=00000000:00000000:00000000;bitmap=") ||
      has(clear, "marker=") || !has(clear, "selection=00000000:00000000;") ||
      has(clear, "lookup=T:")) return 11;

  const auto visible = run(*find("visible-marker"));
  if (!has(visible, "marker=00000100:00000200:00000028;")) return 12;
  if (!has(run(*find("enemy-marker")), "marker=00000100:00000200:0000003c;")) {
    return 13;
  }
  if (!has(run(*find("friendly-marker")), "marker=00000100:00000200:0000005a;")) {
    return 14;
  }
  if (!has(run(*find("overlay-and-fill")),
           "overlay=00000100:00000200:00000002;")) return 15;
  if (!has(run(*find("selected-matching")), "lookup=T:00001ec0;")) return 16;
  if (!has(run(*find("selected-other")), "lookup=T:000015c0;")) return 17;

  const auto occupied = run(*find("occupied-first"));
  if (count(occupied, "bitmap=") != 1U ||
      !has(occupied, "occupy=00000030:00000000:00000000;")) return 18;
  if (count(run(*find("two-by-two-padding")), "bitmap=") != 3U) return 19;
  if (!has(run(*find("unit-and-fill")), "unit=00000100:00000200:0000002a;")) {
    return 20;
  }
  return 0;
}
