#include "support/action_unit_image_effect_fixture.hpp"

#include <string>

namespace {

bool contains(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

std::size_t count(const std::string& text, const std::string& part) {
  std::size_t result = 0U;
  for (std::size_t offset = 0U;
       (offset = text.find(part, offset)) != std::string::npos;
       offset += part.size()) {
    ++result;
  }
  return result;
}

}  // namespace

int main() {
  const auto vectors = action_unit_image_effect_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_image_effect.tsv");
  if (vectors.size() != 4U) return 10;

  const auto normal = action_unit_image_effect_test_support::run(vectors[0]);
  if (count(normal, "open:resource:path=UNIT_SPC.E5;") != 1U ||
      count(normal, "open:resource:path=ITEM.E5;") != 1U ||
      !contains(normal, "decode:resource:index=00000011:output=image6900;") ||
      !contains(normal, "decode:resource:index=00000001:output=image6900;") ||
      !contains(normal, "render:x=000000f0:y=00000060:width=00000030:height=00000030:class=03:pixels=sprite;") ||
      count(normal, "draw-tile:") != 3U ||
      count(normal, "capture:") != 16U ||
      count(normal, "blend:") != 16U ||
      count(normal, "deadline:timing:amount=00000001;") != 16U ||
      contains(normal, "path=MEFF.E5") ||
      !contains(normal, "sound:sound:sound=00000029:restart=00000001;") ||
      normal.substr(normal.size() - 10U) != "cc01000000") return 11;

  const auto effect = action_unit_image_effect_test_support::run(vectors[1]);
  if (!contains(effect, "load:effect-scene:path=MEFF.E5:index=1d:output=image0:limit=00044c00;") ||
      !contains(effect, "add:effect-scene:unit=09;") ||
      !contains(effect, "present:effect-scene:context=00000000:finalize=00000001;") ||
      !contains(effect, "destroy:effect-scene;")) return 12;

  const auto zero = action_unit_image_effect_test_support::run(vectors[2]);
  if (!contains(zero, "path=MEFF.E5:index=00:") ||
      count(zero, "copy-prefix:") != 1U ||
      !contains(zero, "copy-prefix:value=1234;")) return 13;

  const auto high = action_unit_image_effect_test_support::run(vectors[3]);
  if (!contains(high, "origin:coordinate=00003412:result=a1b2c3d412345678;") ||
      !contains(high, "render:x=12345678:y=a1b2c3d4:width=00000030:height=00000030:class=aa:")) {
    return 14;
  }
  return 0;
}
