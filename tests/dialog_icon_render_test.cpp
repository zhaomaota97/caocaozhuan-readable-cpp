#include <support/dialog_icon_render_fixture.hpp>

int main(int argc, char** argv) {
  if (argc != 2) return 2;
  const auto vectors = dialog_icon_render_test_support::load_vectors(argv[1]);
  if (vectors.size() != 35U) return 1;
  for (const auto& vector : vectors) {
    (void)dialog_icon_render_test_support::run(vector);
  }
  const auto& hooks = caocao::native::dialog_icon_render_dependencies();
  return hooks.lookup_container != nullptr && hooks.clear_buffer != nullptr &&
      hooks.magnify_bitmap != nullptr && hooks.play_sound != nullptr &&
      hooks.retain_frame != nullptr && hooks.release_frame != nullptr &&
      hooks.draw_bitmap != nullptr && hooks.blit_bitmap != nullptr ? 0 : 2;
}
