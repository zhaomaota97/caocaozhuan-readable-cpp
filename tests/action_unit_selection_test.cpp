#include "support/action_unit_selection_fixture.hpp"

int main() {
  using namespace action_unit_selection_test_support;
  const auto vectors = load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/action_unit_selection.tsv");
  if (vectors.empty()) return 1;
  for (const auto& vector : vectors) (void)run(vector);
  caocao::native::reset_unit_direction_dependencies();
  caocao::native::reset_unit_selection_dependencies();
  if (caocao::native::unit_direction_dependencies().state_43e320 == nullptr ||
      caocao::native::unit_direction_dependencies().coordinates_403360 ==
          nullptr ||
      caocao::native::unit_direction_dependencies().store_direction_406670 ==
          nullptr ||
      caocao::native::unit_selection_dependencies().relative_direction_4351da ==
          nullptr ||
      caocao::native::unit_selection_dependencies().refresh_image_43fd34 ==
          nullptr) {
    return 1;
  }
  return 0;
}
