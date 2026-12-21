#include "support/dialog_format_render_fixture.hpp"

#include <cstdint>
#include <iostream>
#include <string>

int main() {
  using namespace dialog_format_render_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_format_render.tsv");
  if (vectors.size() != 7U) return 10;
  for (std::size_t index = 0; index < vectors.size(); ++index) {
    std::string expected = "name=" + vectors[index].name +
        " events=render:object=" + hex32(vectors[index].receiver) + ":text=";
    switch (vectors[index].kind) {
      case 0U: expected += "414243"; break;
      case 1U: expected += "2d313030"; break;
      case 2U: expected += "34323934393637313936"; break;
      case 3U: expected += "6465616462656566"; break;
      case 4U: expected += "73616d706c65"; break;
      case 5U: expected += "2d372f34322f5825"; break;
      case 6U: break;
      default: return 11;
    }
    expected += ";";
    const auto actual = run(vectors[index]);
    if (actual == expected) continue;
    std::cerr << "mismatch at row " << index + 2U << '\n';
    std::cerr << "expected: " << expected << '\n';
    std::cerr << "actual:   " << actual << '\n';
    return 12;
  }
  return 0;
}
