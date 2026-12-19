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
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
