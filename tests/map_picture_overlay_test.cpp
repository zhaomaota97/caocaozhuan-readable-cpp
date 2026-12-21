#include "support/map_picture_overlay_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_picture_overlay_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_picture_overlay.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto frame_zero = find("draw-active-frame0");
    if (frame_zero == vectors.end()) return 10;
    const auto frame_zero_row = run(*frame_zero);
    if (!has(frame_zero_row,
             "trace=construct;pump;select=00000004;mode=00000007;"
             "configure=00000000:0000001f:00000000;"
             "lookup=0001c7e0:00000000:00000004;"
             "bitmap=00000000:00000000:000000d8:00000032:50000000;"
             "select=00000000;destroy;") ||
        !has(frame_zero_row,
             "state=a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a50100000001")) {
      return 11;
    }

    const auto frame_three = find("draw-active-frame3");
    if (frame_three == vectors.end() || !has(run(*frame_three),
        "lookup=00024670:00000000:00000004;")) {
      return 12;
    }

    const auto wrapped = find("draw-active-frame-wrap");
    if (wrapped == vectors.end() || !has(run(*wrapped),
        "lookup=002bcdb0:00000000:00000004;")) {
      return 13;
    }

    const auto inactive = find("draw-inactive");
    if (inactive == vectors.end()) return 14;
    const auto inactive_row = run(*inactive);
    if (!has(inactive_row, "trace=construct;destroy;") ||
        has(inactive_row, "bitmap=") || has(inactive_row, "pump;")) {
      return 15;
    }

    const auto enable = find("enable-resets-frame");
    if (enable == vectors.end() || !has(run(*enable),
        "trace=show=40000000:00000000;")) {
      return 16;
    }

    const auto disable = find("disable-preserves-frame");
    if (disable == vectors.end() || !has(run(*disable),
        "trace= state=a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a5a50000000007")) {
      return 17;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
