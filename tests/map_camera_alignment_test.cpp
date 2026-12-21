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
  if (vectors.size() != 14U) return 10;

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
  return 0;
}
