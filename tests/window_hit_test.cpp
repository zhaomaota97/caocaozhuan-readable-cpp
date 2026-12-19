#include "support/window_hit_fixture.hpp"

#include <algorithm>
#include <exception>
#include <string>

namespace {

bool has(const std::string& row, const char* fragment) {
  return row.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace window_hit_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/window_hit.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto outside = find("outside-main");
    if (outside == vectors.end() || !has(run(*outside), "result=00000000") ||
        has(run(*outside), "visible:"))
      return 10;

    const auto boundary = find("main-boundary-no-popup");
    if (boundary == vectors.end() || !has(run(*boundary), "result=00000000") ||
        !has(run(*boundary), "visible:22222222:00000000/") ||
        !has(run(*boundary), "visible:33333333:00000000/"))
      return 11;

    const auto popup = find("popup-inside");
    if (popup == vectors.end() || !has(run(*popup), "result=00000001") ||
        !has(run(*popup), "rect:22222222:00000028:00000028:"
                          "0000003c:0000003c/") ||
        !has(run(*popup), "visible:33333333:00000000/"))
      return 12;

    const auto secondary = find("secondary-inside");
    if (secondary == vectors.end() || !has(run(*secondary),
        "result=00000001") || !has(run(*secondary),
        "rect:33333333:00000028:00000028:0000003c:0000003c/"))
      return 13;

    const auto both = find("both-inside");
    if (both == vectors.end() || !has(run(*both),
        "visible:22222222:00000001/rect:22222222:") ||
        !has(run(*both), "visible:33333333:00000001/rect:33333333:"))
      return 14;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
