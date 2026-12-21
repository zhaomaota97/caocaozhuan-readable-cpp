#include "support/map_camera_origin_motion_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  const auto vectors = map_camera_origin_motion_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_camera_origin_motion.tsv");
  if (vectors.size() != 17U) return 10;

  const auto zero = map_camera_origin_motion_test_support::run(vectors[0]);
  if (!contains(zero, "refresh:x=10:y=20:w=01:h=01;wait;") ||
      !contains(zero, "old=ff:ff")) return 11;

  const auto three = map_camera_origin_motion_test_support::run(vectors[3]);
  if (!contains(three, "refresh:x=0e:y=1e:w=05:h=05;wait;")) return 12;

  const auto unchanged = map_camera_origin_motion_test_support::run(vectors[7]);
  if (!contains(unchanged, "wait;") || contains(unchanged, "move:")) return 13;

  const auto x_move = map_camera_origin_motion_test_support::run(vectors[8]);
  if (!contains(x_move, "move:x=03:y=00:mode=00;") ||
      !contains(x_move, "move:x=0a:y=00:mode=00;")) return 14;

  const auto one_cell = map_camera_origin_motion_test_support::run(vectors[11]);
  if (!contains(one_cell, "move:x=00:y=00:mode=00;")) return 15;

  const auto recenter = map_camera_origin_motion_test_support::run(vectors[13]);
  if (!contains(recenter, "animate:x=06:y=02;")) return 16;

  const auto negative = map_camera_origin_motion_test_support::run(vectors[14]);
  if (!contains(negative, "animate:x=ff:y=ff;")) return 17;
  return 0;
}
