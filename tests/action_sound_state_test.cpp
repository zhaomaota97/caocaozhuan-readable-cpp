#include "support/action_sound_state_fixture.hpp"

int main() {
  using namespace action_sound_state_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_sound_state.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_sound_state_dependencies();
  const auto& dependencies =
      caocao::native::action_sound_state_dependencies();
  return dependencies.definition_code_409540 != nullptr &&
      dependencies.class_45f670 != nullptr ? 0 : 1;
}
