#include "support/window_object_drag_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_object_drag_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_object_drag.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto inactive = find("inactive");
    if (inactive == vectors.end() || !has(run(*inactive), "trace= fields=")) {
      return 10;
    }

    const auto unchanged = find("unchanged");
    if (unchanged == vectors.end() ||
        !has(run(*unchanged), "trace=select=00000000;")) return 11;

    const auto moved = find("move-inside");
    if (moved == vectors.end()) return 12;
    const auto moved_row = run(*moved);
    if (!has(moved_row,
        "trace=select=00000003;border=00000014:0000001e:00000028:00000032:00000001;border=0000001a:0000001e:0000002e:00000032:00000000;select=00000000;")) {
      return 13;
    }

    const auto left = find("left-clamp-inside");
    if (left == vectors.end() || !has(run(*left),
        "border=0000000a:00000014:00000014:00000028:00000000;")) return 14;

    const auto right = find("right-clamp-inside");
    if (right == vectors.end() || !has(run(*right),
        "border=00000032:00000014:0000003c:00000028:00000000;")) return 15;

    const auto released = find("out-left-release");
    if (released == vectors.end() || !has(run(*released),
        "reset;border=0000000a:00000000:0000003c:00000064:00000000;getcapture;release;")) return 16;

    const auto other = find("out-right-other-capture");
    if (other == vectors.end() || has(run(*other), "release;")) return 17;

    const auto wrapped = find("wrapped-old-x");
    if (wrapped == vectors.end() || !has(run(*wrapped),
        "border=0000002c:0000001e:00000040:00000032:00000000;")) return 18;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
