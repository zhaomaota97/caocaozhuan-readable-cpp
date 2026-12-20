#include "support/window_scroll_layout_fixture.hpp"

#include <algorithm>
#include <string>

int main() {
  using namespace window_scroll_layout_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/window_scroll_layout.tsv");
  if (vectors.size() != 9U) return 10;
  const auto find = [&](const char* name) {
    return std::find_if(vectors.begin(), vectors.end(),
                        [name](const auto& vector) {
                          return vector.name == name;
                        });
  };
  const auto layout = find("layout-normal");
  if (layout == vectors.end() ||
      run(*layout).find("state=0000000b:00000007") == std::string::npos) {
    return 11;
  }
  const auto zero = find("layout-zero-item");
  if (zero == vectors.end() ||
      run(*zero).find("lock_update=") != std::string::npos) {
    return 12;
  }
  const auto scroll = find("scroll-end-clamp");
  if (scroll == vectors.end() ||
      run(*scroll).find("set_scroll_pos=00004444:00000001:00000010:") ==
          std::string::npos) {
    return 13;
  }
  const auto action = find("action-position-signed");
  if (action == vectors.end() ||
      run(*action).find("set_scroll_pos=00005555:00000001:ffffffff:") ==
          std::string::npos) {
    return 14;
  }
  return 0;
}
