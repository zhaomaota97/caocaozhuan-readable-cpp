#include "fresh_game_session_fixture.hpp"

#include <caocao/native/action_dialog_lifecycle.hpp>
#include <caocao/native/action_image_refresh.hpp>
#include <caocao/native/battle_unit_record_build.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/palette_transition.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/status_ui_toggle.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_object_state.hpp>

#include <exception>
#include <iostream>

int main() {
  try {
    auto& dependencies = caocao::native::fresh_game_session_dependencies();
    caocao::native::reset_fresh_game_session_dependencies();
    if (dependencies.toggle_status_ui != &caocao::native::toggle_status_ui ||
        dependencies.close_action_dialog !=
            &caocao::native::close_action_dialog ||
        dependencies.refresh_surface_rectangle !=
            &caocao::native::refresh_surface_rectangle ||
        dependencies.restore_loaded_palette !=
            &caocao::native::restore_loaded_palette ||
        dependencies.release_and_fade_loaded_palette !=
            &caocao::native::release_and_fade_loaded_palette ||
        dependencies.wait_for_timing != &caocao::native::wait_for_timing) {
      return 1;
    }
    if (dependencies.restore_window_frame !=
            &caocao::native::restore_window_frame ||
        dependencies.maximize_game_window !=
            &caocao::native::maximize_game_window ||
        dependencies.enable_game_menu != &caocao::native::enable_game_menu ||
        dependencies.build_battle_unit_records !=
            &caocao::native::build_battle_unit_records ||
        dependencies.prepare_action_movement_image !=
            &caocao::native::prepare_action_movement_image) {
      return 1;
    }
    if (dependencies.refresh_map_region !=
            &caocao::native::refresh_map_region_default_refresh_map ||
        dependencies.release_render_frame !=
            &caocao::native::release_render_frame ||
        dependencies.drain_renderer_messages !=
            &caocao::native::drain_renderer_messages_before_delay ||
        dependencies.set_timing_deadline !=
            &caocao::native::set_timing_deadline_default_set_deadline) {
      return 1;
    }

    const auto vectors = fresh_game_session_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/fresh_game_session.tsv");
    if (vectors.empty()) {
      std::cerr << "no fresh game session vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = fresh_game_session_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "fresh game session mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " fresh game session snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
