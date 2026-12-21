#include "support/map_camera_alignment_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

bool ends_with(const std::string& text, const std::string& suffix) {
  return text.size() >= suffix.size() &&
      text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

}  // namespace

int main() {
  const auto vectors = map_camera_alignment_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_camera_alignment.tsv");
  if (vectors.size() != 20U) return 10;

  const auto unchanged = map_camera_alignment_test_support::run(vectors[0]);
  if (!ends_with(unchanged, "trace=")) return 11;

  const auto left = map_camera_alignment_test_support::run(vectors[1]);
  if (!contains(left, "origin:x=01:y=01;")) return 12;

  const auto right = map_camera_alignment_test_support::run(vectors[2]);
  if (!contains(right, "origin:x=03:y=03;")) return 13;

  const auto centered = map_camera_alignment_test_support::run(vectors[5]);
  if (!contains(centered, "origin:x=04:y=04;")) return 14;

  const auto clamp_x = map_camera_alignment_test_support::run(vectors[9]);
  if (!contains(clamp_x, "origin:x=02:y=00;")) return 15;

  const auto negative = map_camera_alignment_test_support::run(vectors[12]);
  if (!contains(negative, "origin:x=09:y=08;")) return 16;

  const auto follow_centered =
      map_camera_alignment_test_support::run(vectors[14]);
  if (!contains(follow_centered, "origin:x=05:y=04;")) return 17;

  const auto follow_left =
      map_camera_alignment_test_support::run(vectors[15]);
  if (!contains(follow_left, "origin:x=01:y=00;")) return 18;

  const auto follow_right =
      map_camera_alignment_test_support::run(vectors[16]);
  if (!contains(follow_right, "origin:x=06:y=05;")) return 19;

  const auto follow_negative =
      map_camera_alignment_test_support::run(vectors[17]);
  if (!contains(follow_negative, "origin:x=fe:y=fd;")) return 20;
  return 0;
}
