#include "support/dialog_surface_blit_fixture.hpp"

int main() {
  const auto vectors = dialog_surface_blit_test_support::load_vectors(
      CAOCAO_SOURCE_DIR "/tests/vectors/dialog_surface_blit.tsv");
  if (vectors.size() != 16U) return 1;
  for (const auto& vector : vectors) {
    (void)dialog_surface_blit_test_support::run(vector);
  }
  const auto& hooks = caocao::native::dialog_surface_blit_dependencies();
  return hooks.configure_surface_47d1f1 != nullptr &&
      hooks.lookup_container_47fa40 != nullptr &&
      hooks.draw_bitmap_47e09b != nullptr &&
      hooks.copy_bytes_47fcfd != nullptr ? 0 : 2;
}
