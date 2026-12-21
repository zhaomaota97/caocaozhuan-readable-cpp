#include "support/status_ui_toggle_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace status_ui_toggle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/status_ui_toggle.tsv");
  if (vectors.size() != 7U) return 5;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    std::string expected = "name=" + vector.name + " events=";
    std::uint32_t stored = 0;
    if (vector.enabled == 0U) {
      expected += "border:00000000:00000000;menu:00000000;";
    } else {
      auto value = vector.initial_value;
      expected += "read:" + hex32(value) + ";border:" + hex32(value) +
          ":00000000;";
      if (vector.border_mutation != 0xffffffffU) {
        value = vector.border_mutation;
      }
      expected += "read:" + hex32(value) + ";menu:" + hex32(value) + ";";
      if (vector.menu_mutation != 0xffffffffU) {
        value = vector.menu_mutation;
      }
      expected += "read:" + hex32(value) + ";";
      stored = value;
    }
    expected += "store:004b5f80:" + hex32(stored) + ";stored=" +
        hex32(stored);
    if (actual != expected) {
      std::cerr << "status UI trace mismatch for " << vector.name
                << ": expected " << expected << " actual " << actual
                << '\n';
      return 12;
    }
  }
  return 0;
}
