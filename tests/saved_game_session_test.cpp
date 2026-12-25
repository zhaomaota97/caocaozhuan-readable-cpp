#include "saved_game_session_fixture.hpp"

#include <caocao/native/session_initialization.hpp>

#include <exception>
#include <iostream>

int main() {
  try {
    auto& dependencies = caocao::native::saved_game_session_dependencies();
    caocao::native::reset_saved_game_session_dependencies();
    const auto fresh =
        caocao::native::fresh_game_session_default_dependencies();
    if (dependencies.clear_action_record != fresh.clear_action_record ||
        dependencies.toggle_status_ui != fresh.toggle_status_ui ||
        dependencies.update_game_window_cursor !=
            fresh.update_game_window_cursor ||
        dependencies.initialize_direct_sound_receiver !=
            fresh.initialize_direct_sound_receiver ||
        dependencies.prepare_direct_sound_receiver !=
            fresh.prepare_direct_sound_receiver ||
        dependencies.set_direct_sound_mode != fresh.set_direct_sound_mode ||
        dependencies.close_action_dialog != fresh.close_action_dialog ||
        dependencies.set_notice_text_from_record !=
            fresh.set_notice_text_from_record) {
      return 1;
    }
    if (dependencies.refresh_surface_rectangle !=
            fresh.refresh_surface_rectangle ||
        dependencies.load_palette_resource != fresh.load_palette_resource ||
        dependencies.draw_menu_bar != fresh.draw_menu_bar ||
        dependencies.set_text_surface_state != fresh.set_text_surface_state ||
        dependencies.set_text_surface_color != fresh.set_text_surface_color ||
        dependencies.draw_splash_text != fresh.draw_splash_text ||
        dependencies.restore_loaded_palette != fresh.restore_loaded_palette ||
        dependencies.set_session_resource_mode !=
            fresh.set_session_resource_mode) {
      return 1;
    }
    if (dependencies.open_logo_resource != fresh.open_logo_resource ||
        dependencies.decode_logo_resource != fresh.decode_logo_resource ||
        dependencies.close_logo_resource != fresh.close_logo_resource ||
        dependencies.draw_surface_bitmap != fresh.draw_surface_bitmap ||
        dependencies.wait_map_resource_thread !=
            fresh.wait_map_resource_thread ||
        dependencies.initialize_hex_map_surface !=
            fresh.initialize_hex_map_surface ||
        dependencies.initialize_map_camera != fresh.initialize_map_camera ||
        dependencies.prepare_action_movement_image !=
            fresh.prepare_action_movement_image) {
      return 1;
    }

    const auto vectors = saved_game_session_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/saved_game_session.tsv");
    if (vectors.empty()) {
      std::cerr << "no saved game session vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = saved_game_session_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "saved game session mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " saved game session snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
