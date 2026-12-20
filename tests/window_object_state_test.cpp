#include "support/window_object_state_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_object_state_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_object_state.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto hide = find("hide-unmarked");
    if (hide == vectors.end() || !has(run(*hide),
        "show=11111111:00000000;")) return 10;

    const auto marked = find("hide-already-marked");
    if (marked == vectors.end() || has(run(*marked), "show=")) return 11;

    const auto reset = find("reset-normal");
    if (reset == vectors.end()) return 12;
    const auto reset_row = run(*reset);
    if (!has(reset_row, "ret=00000000 trace=")) return 13;

    const auto signed_extents = find("reset-signed-extents");
    if (signed_extents == vectors.end()) return 14;
    const auto signed_row = run(*signed_extents);
    if (!has(signed_row, "ret=00000000 trace=")) return 15;

    const auto initialize = find("initialize-distance");
    if (initialize == vectors.end() || !has(run(*initialize), "ret=self")) {
      return 16;
    }

    const auto flags = find("clear-flags");
    if (flags == vectors.end() || !has(run(*flags), "ret=self")) return 17;

    const auto offset_508 = find("condition-offset-508");
    if (offset_508 == vectors.end() ||
        !has(run(*offset_508), "ret=global+00000508")) return 18;

    const auto offset_50c = find("condition-offset-50c");
    if (offset_50c == vectors.end() ||
        !has(run(*offset_50c), "ret=global+0000050c")) return 19;

    const auto width = find("geometry-width");
    if (width == vectors.end() || !has(run(*width), "ret=89abcdef")) return 20;

    const auto height = find("geometry-height");
    if (height == vectors.end() || !has(run(*height), "ret=10203040")) {
      return 21;
    }

    const auto draw_frame = find("draw-frame");
    if (draw_frame == vectors.end() || !has(run(*draw_frame),
        "select=00000009;fill=0000000a:00000014:0000001e:00000028:"
        "00000000:00000012;select=00000000;")) {
      return 22;
    }

    const auto capture_inside = find("capture-inside");
    if (capture_inside == vectors.end() || !has(run(*capture_inside),
        "capture=dddddddd;")) {
      return 23;
    }

    for (const char* name : {"capture-left-out", "capture-right-out",
                             "capture-top-out", "capture-bottom-out"}) {
      const auto outside = find(name);
      if (outside == vectors.end() || has(run(*outside), "capture=")) {
        return 24;
      }
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
