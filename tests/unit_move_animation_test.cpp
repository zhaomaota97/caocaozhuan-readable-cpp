#include "support/unit_move_animation_fixture.hpp"

int main() {
  const auto vectors = unit_move_animation_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/unit_move_animation.tsv");
  if (vectors.size() != 12U) return 1;
  for (const auto& vector : vectors) {
    (void)unit_move_animation_test_support::run(vector);
  }
  const auto& dependencies =
      caocao::native::unit_move_animation_dependencies();
  return dependencies.unit_identity != nullptr &&
      dependencies.unit_class != nullptr ? 0 : 2;
}
