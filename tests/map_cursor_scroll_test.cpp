#include "support/map_cursor_scroll_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = map_cursor_scroll_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_cursor_scroll.tsv");
  if (vectors.size() != 7U) return 10;

  const auto immediate = map_cursor_scroll_test_support::run(vectors[0]);
  if (immediate !=
      "name=immediate-break trace=cursor:10;state:1;delay:4;query:1;"
      "state:0;cursor:0; record=00") return 11;

  const auto toggle = map_cursor_scroll_test_support::run(vectors[1]);
  if (!contains(toggle,
      "query:0;timing:1;cursor:11;refresh-cursor;increment;refresh-map;"
      "delay:4;query:1;")) return 12;
  if (!contains(toggle, "record=06")) return 13;

  const auto wrap = map_cursor_scroll_test_support::run(vectors[2]);
  if (!contains(wrap, "record=00")) return 14;

  const auto idle = map_cursor_scroll_test_support::run(vectors[3]);
  if (!contains(idle, "query:0;timing:0;query:0;timing:1;")) return 15;

  const auto twice = map_cursor_scroll_test_support::run(vectors[4]);
  if (twice.find("increment;") == std::string::npos) return 16;
  if (twice.find("increment;", twice.find("increment;") + 1U) ==
      std::string::npos) return 17;

  const auto zero_timing = map_cursor_scroll_test_support::run(vectors[5]);
  if (!contains(zero_timing,
      "query:0;timing:0;query:0;timing:0;query:0;timing:1;"
      "cursor:11;refresh-cursor;increment;refresh-map;delay:4;query:1;")) {
    return 18;
  }
  if (!contains(zero_timing, "record=03")) return 19;

  const auto delayed = map_cursor_scroll_test_support::run(vectors[6]);
  if (!contains(delayed,
      "query:0;timing:0;query:0;timing:0;query:0;timing:0;"
      "query:0;timing:0;query:0;timing:1;cursor:11;")) return 20;
  if (!contains(delayed, "record=07")) return 21;
  return 0;
}
