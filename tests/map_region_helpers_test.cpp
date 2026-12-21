#include "support/map_region_helpers_fixture.hpp"

#include <algorithm>
#include <string>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_region_helpers_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_region_helpers.tsv");
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(), [&](const auto& row) {
      return row.name == name;
    });
  };

  const auto changed = run(*find("marker-change"));
  if (!has(changed, "configure=00000004:0000001f:00000000;") ||
      !has(changed, "marker-bitmap=00000100:00000200:00000030:00000030:") ||
      !has(changed, " marker=00000028 ")) return 10;
  if (!has(run(*find("marker-same")),
           "marker-bitmap=00000100:00000200:00000030:00000030:") ||
      has(run(*find("marker-same")), "marker=00000005 pattern=") == false) {
    return 11;
  }
  if (!has(run(*find("selection-mode0-match")), " result=00000001")
      || !has(run(*find("selection-mode0-miss")), " result=00000000")
      || !has(run(*find("selection-mode1-arm")), " result=00000001")
      || !has(run(*find("selection-mode1-gap")), " result=00000000")
      || !has(run(*find("selection-mode2-diagonal")), " result=00000001")
      || !has(run(*find("selection-mode2-far")), " result=00000000")
      || !has(run(*find("selection-mode3-axis2")), " result=00000001")
      || !has(run(*find("selection-mode3-diagonal")), " result=00000001")) {
    return 12;
  }
  if (!has(run(*find("overlay-zero")), "lookup=00008bc0;") ||
      !has(run(*find("overlay-zero-mode3")), "lookup=0000a6c0;") ||
      !has(run(*find("overlay-one")), "lookup=0000b8c0;") ||
      !has(run(*find("overlay-two")), "lookup=0001b5e0;") ||
      !has(run(*find("overlay-three")), "lookup=00001ec0;") ||
      has(run(*find("overlay-invalid")), "lookup=")) return 13;
  return 0;
}
