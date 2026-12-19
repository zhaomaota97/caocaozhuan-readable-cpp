#include "support/window_layout_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_layout_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_layout.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };
    const auto constrain = find("constrain-grid");
    if (constrain == vectors.end() ||
        !has(run(*constrain),
             ":00000030:00000058:00000030:00000058:00000030:00000058 events=")) {
      return 10;
    }
    const auto reset = find("reset-iconic-zoomed");
    if (reset == vectors.end() ||
        !has(run(*reset), "iconic:40000000/") ||
        !has(run(*reset), "show:40000000:00000009/") ||
        !has(run(*reset), "zoomed:40000000/") ||
        !has(run(*reset), "send:40000000:00000112:0000f120:00000000/") ||
        !has(run(*reset), "setstyle:40000000:fffffff0:abcaef01/")) {
      return 11;
    }
    if (reset == vectors.end() ||
        !has(run(*reset), "resize:00000280:000001b8:00000000/") ||
        !has(run(*reset),
             "text:40000000:c8fdb9fad6beb2dcb2d9b4ab00/") ||
        !has(run(*reset), "repaint:40000000/")) {
      return 12;
    }
    const auto origin = find("origin-store");
    if (origin == vectors.end() ||
        !has(run(*origin),
             ":00000123:fffffffe:00000000:00000000 events=")) {
      return 13;
    }
    const auto bounds = find("frame-bounds-normal");
    if (bounds == vectors.end() ||
        !has(run(*bounds),
             "events=metric:00000037/metric:00000004/") ||
        !has(run(*bounds),
             "bounds=000000f0:0000010d:00000400:000002f3")) {
      return 14;
    }
    const auto auxiliary = find("auxiliary-bounds");
    if (auxiliary == vectors.end() ||
        !has(run(*auxiliary),
             "events=metric:00000037/metric:00000004/metric:00000001/") ||
        !has(run(*auxiliary),
             "bounds=fffffff8:ffffffe1:00000278:000001e7")) {
      return 15;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
