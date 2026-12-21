#include "support/action_panel_text_render_fixture.hpp"

#include <iostream>

int main() {
  const auto vectors = action_panel_text_render_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_text_render.tsv");
  if (vectors.size() < 16U) {
    std::cerr << "action-panel-text-render coverage is too small\n";
    return 1;
  }
  for (const auto& vector : vectors) {
    const auto output = action_panel_text_render_test_support::run(vector);
    const auto expected = "name=" + vector.name + " events=" +
        vector.expected_events;
    if (output != expected) {
      std::cerr << "action-panel-text-render mismatch\nC++:    " << output
                << "\nexpected: " << expected << '\n';
      return 1;
    }
  }
  std::cout << "O\n";
  return 0;
}
