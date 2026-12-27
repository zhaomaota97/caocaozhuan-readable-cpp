#include "support/rich_edit_navigation_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace rich_edit_navigation_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/rich_edit_navigation.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto second = find("helper-second-line");
    if (second == vectors.end() || !has(run(*second),
        "result=00000001 first=00000014 second=00000002")) {
      return 10;
    }

    const auto blocked = find("helper-transform-blocked");
    if (blocked == vectors.end() || !has(run(*blocked),
        "result=ffffffff first=00000019") ||
        has(run(*blocked), "send:44444444:00001200:")) {
      return 11;
    }

    const auto close = find("wrapper-wm-close");
    if (close == vectors.end() || !has(run(*close), "result=00000000") ||
        has(run(*close), "send:") ||
        !has(run(*close), "calls=0,00000000,0,00000000,00000000,00000000")) {
      return 12;
    }

    const auto special = find("wrapper-command-special");
    if (special == vectors.end() || !has(run(*special),
        "result=11111111") || !has(run(*special),
        "calls=1,12345678,0,")) {
      return 13;
    }

    const auto left = find("wrapper-left-down-hit");
    if (left == vectors.end() || !has(run(*left),
        "calls=0,00000000,1,00000201,00000000,000a0014") ||
        !has(run(*left), "sound:00000000/")) {
      return 14;
    }

    const auto move = find("wrapper-mouse-move-hit");
    if (move == vectors.end() || !has(run(*move),
        "calls=0,00000000,1,00000200,00000000,000a0014") ||
        has(run(*move), "sound:")) {
      return 15;
    }

    const auto outside = find("wrapper-right-up-passthrough");
    if (outside == vectors.end() || !has(run(*outside),
        "calls=0,00000000,1,00000204,00000000,000a0019") ||
        has(run(*outside), "send:")) {
      return 16;
    }

    const auto other_draw = find("draw-other-identifier");
    if (other_draw == vectors.end() || !has(run(*other_draw),
        "result=00000000") || has(run(*other_draw), "send:")) {
      return 17;
    }

    const auto style_one = find("draw-style-one-mode-one");
    if (style_one == vectors.end() || !has(run(*style_one),
        "result=00000001") || !has(run(*style_one), "frame:11111111:") ||
        !has(run(*style_one), ":00018126:00000010:") ||
        !has(run(*style_one), ":00000001/")) {
      return 18;
    }

    const auto style_two = find("draw-style-two-mode-one");
    if (style_two == vectors.end() || !has(run(*style_two),
        ":00018125:00000010:") || !has(run(*style_two),
        "mode:00000001/color:00000008:")) {
      return 19;
    }

    const auto style_three = find("draw-style-three-mode-zero");
    if (style_three == vectors.end() || !has(run(*style_three),
        ":00018124:00000010:") || !has(run(*style_three),
        "text:11111111:native rich edit line:ffffffff:00018124:")) {
      return 20;
    }
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
