#include "support/map_camera_move_fixture.hpp"

#include <algorithm>
#include <exception>

namespace {

bool has(const std::string& text, const char* fragment) {
  return text.find(fragment) != std::string::npos;
}

}  // namespace

int main() {
  using namespace map_camera_move_test_support;
  try {
    const auto vectors = load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/map_camera_move.tsv");
    const auto find = [&](const char* name) {
      return std::find_if(vectors.begin(), vectors.end(),
                          [name](const auto& vector) {
                            return vector.name == name;
                          });
    };

    const auto unchanged = find("unchanged-hidden");
    if (unchanged == vectors.end() || !has(run(*unchanged),
        "trace=visible/ fields=00000060:000000c0")) return 10;

    const auto moved = find("move-hidden");
    if (moved == vectors.end() || !has(run(*moved),
        "trace=frame+/region/frame-/visible/ fields=00000090:000000f0")) {
      return 11;
    }

    const auto visible = find("unchanged-visible");
    if (visible == vectors.end() || !has(run(*visible),
        "trace=visible/viewport/ fields=00000060:000000c0")) return 12;

    const auto relative = find("relative-positive");
    if (relative == vectors.end() || !has(run(*relative),
        "trace=frame+/region/frame-/visible/ fields=000000c0:00000030")) {
      return 13;
    }

    const auto high_mode = find("mode-high-byte");
    if (high_mode == vectors.end() || !has(run(*high_mode),
        "fields=00000060:000000c0")) return 14;
  } catch (const std::exception&) {
    return 40;
  }
  return 0;
}
