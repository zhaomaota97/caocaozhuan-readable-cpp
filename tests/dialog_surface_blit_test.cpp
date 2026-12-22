#include "support/dialog_surface_blit_fixture.hpp"

int main() {
  const auto vectors = dialog_surface_blit_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_surface_blit.tsv");
  if (vectors.size() != 16U) return 1;
  for (const auto& vector : vectors) {
    (void)dialog_surface_blit_test_support::run(vector);
  }
  const auto& hooks = caocao::native::dialog_surface_blit_dependencies();
  return hooks.configure_surface_render_title_list_row != nullptr &&
      hooks.lookup_container_render_map_region != nullptr &&
      hooks.draw_bitmap_draw_map_viewport_border != nullptr &&
      hooks.copy_bytes != nullptr ? 0 : 2;
}
