#include "support/dialog_display_fixture.hpp"

#include <iostream>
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
  caocao::native::reset_dialog_display_global_state();
  const auto& initial_state = caocao::native::dialog_display_global_state();
  if (initial_state.special_flip != 1U || initial_state.record_flip != 1U) {
    std::cerr << "native dialog flip defaults were not preserved\n";
    return 9;
  }

  const auto vectors = dialog_display_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_display.tsv");
  if (vectors.size() != 17U) return 10;

  const auto narrator = dialog_display_test_support::run(vectors[7]);
  if (!contains(narrator, "camera-height:") ||
      !contains(narrator, "camera-width:") ||
      !contains(narrator, "dialog:dialog:x=000000a0:y=000000b3") ||
      count(narrator, "render:") != 2U) {
    std::cerr << narrator << '\n';
    return 11;
  }

  const auto paginated = dialog_display_test_support::run(vectors[8]);
  if (count(paginated, "render:") != 5U ||
      count(paginated, "send:") != 4U ||
      !contains(paginated, "background:dialog:")) {
    std::cerr << paginated << '\n';
    return 12;
  }

  const auto unit = dialog_display_test_support::run(vectors[9]);
  if (count(unit, "status-coordinates:") != 3U ||
      !contains(unit, "capture:x=0000008c:y=00000180:width=00000018") ||
      contains(unit, "capture-overlaps-text;") ||
      !contains(unit, "cached-name:x=00000018:y=00000040:index=00000007")) {
    std::cerr << unit << '\n';
    return 13;
  }

  const auto map = dialog_display_test_support::run(vectors[0]);
  if (!contains(map, "unit-index:identity:result=01;") ||
      !contains(map, "reverse-vertical:arrow:00000010:00000010;") ||
      count(map, "render:") != 3U) {
    std::cerr << map << '\n';
    return 14;
  }
  return 0;
}
