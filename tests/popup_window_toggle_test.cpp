#include "support/popup_window_toggle_fixture.hpp"

#include <iostream>
#include <string>

int main() {
  using namespace popup_window_toggle_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/popup_window_toggle.tsv");
  if (vectors.size() != 5U) return 5;
  for (const auto& vector : vectors) {
    const auto actual = run(vector);
    std::string expected = "name=" + vector.name + " events=mode:" +
        hex32(vector.mode) + ";";
    if (vector.mode != 0U) {
      expected += "window:" + hex32(vector.window) + ";visible:" +
          hex32(vector.window) + ";";
      if (vector.visible != 0U) {
        expected += "window:" +
            hex32(vector.mutation != 0U ? vector.mutation : vector.window) +
            ";";
        expected += "bring:" +
            hex32(vector.mutation != 0U ? vector.mutation : vector.window) +
            ";";
      } else {
        expected += "render:004b3d08;window:" +
            hex32(vector.mutation != 0U ? vector.mutation : vector.window) +
            ";show:" +
            hex32(vector.mutation != 0U ? vector.mutation : vector.window) +
            ":00000005;render:004b3d08;";
      }
    }
    if (actual != expected) {
      std::cerr << "popup toggle trace mismatch for " << vector.name
                << ": expected " << expected << " actual " << actual
                << '\n';
      return 12;
    }
  }
  return 0;
}
