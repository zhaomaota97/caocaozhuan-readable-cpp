#include "support/action_sound_result_fixture.hpp"

int main() {
  using namespace action_sound_result_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_sound_result.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_sound_result_dependencies();
  const auto& dependencies = caocao::native::action_sound_result_dependencies();
  return dependencies.dispatch_41dc43 != nullptr &&
      dependencies.set_bits_442718 != nullptr ? 0 : 1;
}
