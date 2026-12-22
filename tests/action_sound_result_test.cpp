#include "support/action_sound_result_fixture.hpp"

int main() {
  using namespace action_sound_result_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_sound_result.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_sound_result_dependencies();
  const auto& dependencies = caocao::native::action_sound_result_dependencies();
  return dependencies.dispatch_action_sound_result_dependencies != nullptr &&
      dependencies.set_bits_action_restore_unit_dependencies != nullptr ? 0 : 1;
}
