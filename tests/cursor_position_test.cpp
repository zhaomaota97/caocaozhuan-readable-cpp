#include "support/cursor_position_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace cursor_position_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/cursor_position.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto active = find("active-window");
    if (active == vectors.end() || !has(run(*active), "offset=00000018") ||
        !has(run(*active), "point=00000122:000000aa") ||
        !has(run(*active), "events=active:11111111/cursor:0000012c:00000096/"
                           "screen:11111111:0000012c:00000096/"))
      return 10;

    const auto inactive = find("inactive-window");
    if (inactive == vectors.end() || !has(run(*inactive), "offset=00000020") ||
        has(run(*inactive), "cursor:"))
      return 11;

    const auto negative = find("active-negative");
    if (negative == vectors.end() || !has(run(*negative),
        "point=00000000:00000000") ||
        !has(run(*negative), "screen:abcdef01:fffffff0:ffffff00/"))
      return 12;

    const auto zero = find("active-zero");
    if (zero == vectors.end() || !has(run(*zero),
        "events=active:00000000/") || !has(run(*zero), "offset=00000018"))
      return 13;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
