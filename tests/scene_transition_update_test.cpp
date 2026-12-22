#include "support/scene_transition_update_fixture.hpp"

int main() {
  const auto vectors = scene_transition_update_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/scene_transition_update.tsv");
  if (vectors.size() != 11U) return 1;
  for (const auto& vector : vectors) {
    (void)scene_transition_update_test_support::run(vector);
  }
  const auto& dependencies =
      caocao::native::scene_transition_update_dependencies();
  return dependencies.read_sentinel_word != nullptr &&
      dependencies.read_transition_state != nullptr &&
      dependencies.process_status != nullptr &&
      dependencies.set_status_and_process != nullptr ? 0 : 2;
}
