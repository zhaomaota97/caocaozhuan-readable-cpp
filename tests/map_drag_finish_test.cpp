#include "support/map_drag_finish_fixture.hpp"

int main() {
  const auto vectors = map_drag_finish_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/map_drag_finish.tsv");
  if (vectors.size() != 7U) return 1;
  for (const auto& vector : vectors) {
    (void)map_drag_finish_test_support::run(vector);
  }
  const auto& hooks = caocao::native::map_camera_drag_finish_dependencies();
  return hooks.prepare_origin_motion != nullptr &&
      hooks.set_pane_borders_44a842 != nullptr &&
      hooks.map_dimensions != nullptr &&
      hooks.store_origin_x != nullptr &&
      hooks.store_origin_y != nullptr &&
      hooks.reset_map_drag != nullptr &&
      hooks.release_capture != nullptr &&
      hooks.select_surface_47cae3 != nullptr ? 0 : 2;
}
