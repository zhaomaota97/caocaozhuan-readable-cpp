#include <action_attack_effect_presentation_fixture.hpp>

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
  const auto vectors =
      action_attack_effect_presentation_test_support::load_vectors(
          CAOCAO_SOURCE_DIR "/tests/vectors/action_attack_effect_presentation.tsv");
  if (vectors.size() != 8U) return 10;

  const auto baseline =
      action_attack_effect_presentation_test_support::run(vectors[0]);
  if (!contains(baseline, "open:resource:path=UNIT_ATK.E5;") ||
      !contains(baseline, "icon:record=03:source=03:result=11;") ||
      !contains(baseline, "select-image:unit=03:image=07;") ||
      !contains(baseline, "title-action:mode=00000002:format=attack-format:") ||
      count(baseline, "sound:state=sound:sound=") != 2U ||
      count(baseline, "wait-frame;") != 2U ||
      !contains(baseline, "destroy:resource;")) return 11;

  const auto skipped_camera =
      action_attack_effect_presentation_test_support::run(vectors[1]);
  if (contains(skipped_camera, "copy:") ||
      contains(skipped_camera, "origin:camera=")) return 12;

  const auto special =
      action_attack_effect_presentation_test_support::run(vectors[2]);
  if (!contains(special, "store-0f:record=03:value=02;") ||
      contains(special, "select-image:") || !contains(special, "source-0f=02")) {
    return 13;
  }

  const auto reversed =
      action_attack_effect_presentation_test_support::run(vectors[3]);
  if (!contains(reversed, "reverse:width=00000040:rows=00000040:") ||
      !contains(reversed, "source=00009909:destination=00008808")) return 14;

  const auto state_zero =
      action_attack_effect_presentation_test_support::run(vectors[4]);
  if (!contains(state_zero, "capture:x=00000018:y=00000008:") ||
      !contains(state_zero, "render:x=00000018:y=00000008:width=00000040:height=00000040:unit=05:bitmap=00003333") ||
      !contains(state_zero, "draw-tile:x=00000003:y=00000012")) return 15;

  const auto elapsed =
      action_attack_effect_presentation_test_support::run(vectors[5]);
  if (!contains(elapsed, "deadline:timing=timing:amount=0000000b;")) return 16;

  for (const auto& vector : vectors) {
    const auto output =
        action_attack_effect_presentation_test_support::run(vector);
    if (!contains(output, "name=" + vector.name + " events=")) return 17;
  }
  return 0;
}
