#include "support/action_form_animation_fixture.hpp"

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
  const auto vectors = action_form_animation_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_form_animation.tsv");
  if (vectors.size() != 7U) return 10;

  const auto mode0 = action_form_animation_test_support::run(vectors[0]);
  if (count(mode0, "refresh-map:object;") != 2U ||
      count(mode0, "refresh-forwarded-map:object;") != 2U ||
      count(mode0, "deadline:timing:amount=00000003;") != 4U ||
      !contains(mode0, "relative-tile:packed=00003412:result=00004731;") ||
      !contains(mode0, "destroy-resource:resource;")) return 11;

  const auto mode1 = action_form_animation_test_support::run(vectors[1]);
  if (!contains(mode1, "open-resource:resource:path=UNIT_SPC.E5;") ||
      !contains(mode1, "decode:resource:index=00000011:output=animation6900;") ||
      !contains(mode1, "render:x=000000f0:y=00000060:width=00000030:height=00000030:class=03:pixels=sprite3600;") ||
      count(mode1, "decode:resource:") != 1U ||
      count(mode1, "render:") != 13U ||
      !contains(mode1, "height=00000004:class=03:pixels=animation6900;") ||
      !contains(mode1, "sound:sound:sound=00000011:restart=00000001;")) return 12;

  const auto mode2 = action_form_animation_test_support::run(vectors[2]);
  if (!contains(mode2, "copy:source=animation6900:destination=sprite5100:bytes=00000900;") ||
      !contains(mode2, "set-bits:object:bits=20;") ||
      !contains(mode2, "clear-bits:object:bits=20;") ||
      count(mode2, "deadline:timing:amount=00000003;") != 8U ||
      count(mode2, "deadline:timing:amount=00000001;") != 44U ||
      count(mode2, "tint:pixels=animation6900:width=00000030:height=00000030:") != 16U ||
      count(mode2, "capture:x=00000002:y=00000001:width=00000030:height=00000030:bitmap=animation0;") != 16U ||
      count(mode2, "destination=animation900:amount=") != 16U) return 13;

  const auto invalid = action_form_animation_test_support::run(vectors[3]);
  if (contains(invalid, "refresh-map:") || contains(invalid, "lookup:") ||
      !contains(invalid, "destroy-resource:resource;")) return 14;

  const auto high = action_form_animation_test_support::run(vectors[4]);
  if (!contains(high, "relative-tile:packed=12341234:result=0000beef;")) {
    return 15;
  }

  for (std::size_t index = 0U; index < vectors.size(); ++index) {
    const auto output = action_form_animation_test_support::run(vectors[index]);
    if (!contains(output, "name=" + vectors[index].name + " events=")) {
      return 16;
    }
  }
  return 0;
}
