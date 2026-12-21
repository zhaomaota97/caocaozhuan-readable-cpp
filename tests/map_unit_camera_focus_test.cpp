#include "support/map_unit_camera_focus_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = map_unit_camera_focus_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_unit_camera_focus.tsv");
  if (vectors.size() != 10U) return 10;

  const auto focus = map_unit_camera_focus_test_support::run(vectors[0]);
  if (focus !=
      "name=focus-idle trace=init;state:02;coordinates;copy:0c:34;"
      "prepare;center:0c:34;resolve:0c:34;reset; lock=00") return 11;

  const auto waits = map_unit_camera_focus_test_support::run(vectors[1]);
  if (!contains(waits, "state:02;wait;wait;coordinates;")) return 12;

  for (std::size_t index = 2; index <= 4; ++index) {
    const auto skipped = map_unit_camera_focus_test_support::run(vectors[index]);
    if (!contains(skipped, "init;state:") || contains(skipped, "coordinates") ||
        contains(skipped, "prepare") || contains(skipped, "resolve") ||
        contains(skipped, "reset")) return 13;
  }

  const auto zero = map_unit_camera_focus_test_support::run(vectors[5]);
  if (!contains(zero, "copy:00:00;") ||
      !contains(zero, "center:00:00;") ||
      !contains(zero, "resolve:00:00;")) return 14;

  const auto maximum = map_unit_camera_focus_test_support::run(vectors[6]);
  if (!contains(maximum, "copy:ff:ff;") ||
      !contains(maximum, "center:ff:ff;") ||
      !contains(maximum, "resolve:ff:ff;")) return 15;

  const auto many = map_unit_camera_focus_test_support::run(vectors[8]);
  if (many.find("wait;") == std::string::npos ||
      many.find("lock=00") == std::string::npos) return 16;
  return 0;
}
