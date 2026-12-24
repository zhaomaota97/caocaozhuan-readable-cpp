#include "support/scene_character_overlay_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

}  // namespace

int main() {
  using namespace scene_character_overlay_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_character_overlay.tsv");
  if (vectors.size() != 12U) return 10;
  if (!contains(run(vectors[0]), "events=")) return 11;

  const auto state0 = run(vectors[1]);
  if (!contains(state0, ";decode:00000005:frame+00000000;") ||
      !contains(state0, "render:00004120:00008240:00000030:00000030:00000008:frame+00000900;") ||
      !contains(state0, "label:00000008:00000005:00000012:00000018;")) return 12;

  const auto state1 = run(vectors[2]);
  if (!contains(state1, "reverse:00000030:00000030:frame+00001200:frame+00001b00;") ||
      !contains(state1, ":frame+00001b00;")) return 13;
  if (!contains(run(vectors[3]), ":frame+00000000;")) return 14;
  if (!contains(run(vectors[4]), ":frame+00001200;")) return 15;
  if (!contains(run(vectors[5]), ":frame+00000001;")) return 16;

  const auto selected40 = run(vectors[6]);
  if (!contains(selected40, ":frame+00001b00;") ||
      !contains(selected40, "label:0000000d:00000005:00000045:00000018;")) return 17;
  const auto selected80 = run(vectors[7]);
  if (!contains(selected80, ":frame+00002400;") ||
      !contains(selected80, "label:0000000e:00000005:00000045:00000018;")) return 18;

  const auto mismatch = run(vectors[8]);
  if (contains(mismatch, "render:") || contains(mismatch, "label:") ||
      !contains(mismatch, "close-resource;release-resource;")) return 19;
  const auto unsupported = run(vectors[9]);
  if (contains(unsupported, "render:") || contains(unsupported, "label:")) return 20;
  if (!contains(run(vectors[10]), "shade:frame+00000900:00000030:00000030:00000004;")) return 21;
  const auto multi = run(vectors[11]);
  if (!contains(multi, ":frame+00002400;") ||
      !contains(multi, ":frame+00001200;") ||
      !contains(multi, "icon:00000002:0000000d:00000014;")) return 22;
  return 0;
}
