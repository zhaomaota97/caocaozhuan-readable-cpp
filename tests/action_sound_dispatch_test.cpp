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
  return dependencies.notify_41dbbc != nullptr &&
      dependencies.attack_41ccdf != nullptr &&
      dependencies.movement_41ce3d != nullptr &&
      dependencies.property_41cf61 != nullptr &&
      dependencies.class_change_41d080 != nullptr &&
      dependencies.slot_41d3d9 != nullptr &&
      dependencies.item_41d4db != nullptr &&
      dependencies.decrement_40d955 != nullptr &&
      dependencies.class_45f670 != nullptr &&
      dependencies.toggle_479a01 != nullptr ? 0 : 1;
}
