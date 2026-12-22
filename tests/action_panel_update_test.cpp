#include "support/action_panel_update_fixture.hpp"

int main() {
  using namespace action_panel_update_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_panel_update.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  return 0;
}
