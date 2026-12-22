#include "support/action_sound_dispatch_fixture.hpp"

int main() {
  using namespace action_sound_dispatch_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_sound_dispatch.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_action_sound_dispatch_dependencies();
  const auto& dependencies =
      caocao::native::action_sound_dispatch_dependencies();
  return dependencies.notify_action_sound_dispatch_dependencies != nullptr &&
      dependencies.attack_action_sound_dispatch_dependencies != nullptr &&
      dependencies.movement_action_sound_dispatch_dependencies != nullptr &&
      dependencies.property != nullptr &&
      dependencies.class_change != nullptr &&
      dependencies.slot != nullptr &&
      dependencies.item != nullptr &&
      dependencies.decrement_action_sound_dispatch_dependencies != nullptr &&
      dependencies.class_reader != nullptr &&
      dependencies.toggle_dispatch_action_sound != nullptr ? 0 : 1;
}
