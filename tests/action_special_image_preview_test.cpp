#include "support/action_special_image_preview_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace action_special_image_preview_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_special_image_preview.tsv");
  if (vectors.size() != 11U) return 10;

  const auto normal0 = run(vectors[0]);
  if (!contains(normal0, "copy:20007200:20004000:00000900") ||
      !contains(normal0, "offsets=00000000:00000008")) return 11;
  const auto normal1 = run(vectors[1]);
  if (!contains(normal1, "reverse:00000030:00000030:20007b00:20004000") ||
      !contains(normal1, "offsets=fffffff8:00000000")) return 12;
  const auto normal2 = run(vectors[2]);
  if (!contains(normal2, "offsets=00000000:fffffff8")) return 13;
  const auto normal3 = run(vectors[3]);
  if (!contains(normal3, "copy:20007b00:20004000:00000900") ||
      !contains(normal3, "offsets=00000008:00000000")) return 14;
  const auto normal4 = run(vectors[4]);
  if (contains(normal4, "copy:") || contains(normal4, "reverse:")) return 15;
  const auto special84 = run(vectors[6]);
  if (!contains(special84, "copy:20008400:20004000:00000900") ||
      !contains(special84, "offsets=00000000:00000004")) return 16;
  const auto special254 = run(vectors[7]);
  if (!contains(special254, "offsets=fffffffc:00000000")) return 17;
  const auto flag2 = run(vectors[8]);
  if (!contains(flag2, "offsets=00000000:fffffff8")) return 18;
  const auto flag3 = run(vectors[9]);
  if (!contains(flag3, "offsets=00000008:00000000")) return 19;
  return 0;
}
