#include "support/action_attack_image_preview_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_attack_image_preview_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_attack_image_preview.tsv");
  if (vectors.size() != 6U) return 10;

  const auto mode0 = run(vectors[0]);
  if (!contains(mode0, "copy:2000a900:20000000:00004000") ||
      contains(mode0, "reverse:")) return 11;
  const auto mode1 = run(vectors[1]);
  if (!contains(mode1, "reverse:00000040:00000100:2000e900:20000000") ||
      contains(mode1, "copy:")) return 12;
  const auto mode2 = run(vectors[2]);
  if (!contains(mode2, "copy:20006900:20000000:00004000")) return 13;
  const auto mode3 = run(vectors[3]);
  if (!contains(mode3, "copy:2000e900:20000000:00004000")) return 14;
  const auto default4 = run(vectors[4]);
  if (contains(default4, "copy:") || contains(default4, "reverse:")) return 15;
  if (!contains(default4, "destroy:a1b2c3d4")) return 16;
  return 0;
}
