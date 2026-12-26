#include "active_battle_round_fixture.hpp"

#include <caocao/native/battle_unit_selection.hpp>
#include <caocao/native/inactive_unit_cleanup.hpp>
#include <caocao/native/map_camera.hpp>
#include <caocao/native/map_camera_origin_motion.hpp>
#include <caocao/native/map_selection_interaction.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/selected_unit_action.hpp>
#include <caocao/native/simple_dialog_forwarders.hpp>
#include <caocao/native/startup_notice_control.hpp>
#include <caocao/native/status_ui_toggle.hpp>
#include <caocao/native/tile_lookup.hpp>

#include <exception>
#include <iostream>

int main() {
  try {
    caocao::native::reset_active_battle_round_dependencies();
    const auto& defaults =
        caocao::native::active_battle_round_dependencies();
    const bool defaults_are_wired =
        defaults.action_occupant_at_tile ==
            &caocao::native::action_occupant_at_tile &&
        defaults.refresh_map_region ==
            &caocao::native::refresh_map_region_default_refresh_map &&
        defaults.refresh_map_state == &caocao::native::refresh_map_state &&
        defaults.reset_unit_action ==
            &caocao::native::reset_forwarded_object &&
        defaults.enable_game_menu == &caocao::native::enable_game_menu &&
        defaults.execute_selected_unit_action ==
            &caocao::native::execute_selected_unit_action &&
        defaults.toggle_status_ui == &caocao::native::toggle_status_ui &&
        defaults.prepare_map_origin_motion ==
            &caocao::native::prepare_map_origin_motion &&
        defaults.cleanup_inactive_units ==
            &caocao::native::cleanup_inactive_units &&
        defaults.poll_fixed_scene_count ==
            &caocao::native::poll_fixed_scene_count &&
        defaults.rotate_available_unit_selection ==
            &caocao::native::rotate_available_unit_selection &&
        reinterpret_cast<const void*>(defaults.read_action_gate) !=
            reinterpret_cast<const void*>(defaults.read_cursor_interaction);
    if (!defaults_are_wired) {
      std::cerr << "active battle round production defaults are disconnected\n";
      return 1;
    }

    const auto vectors = active_battle_round_test_support::load_vectors(
        CAOCAO_SOURCE_DIR "/tests/vectors/active_battle_round.tsv");
    if (vectors.empty()) {
      std::cerr << "no active battle round vectors\n";
      return 1;
    }
    for (const auto& vector : vectors) {
      const auto actual = active_battle_round_test_support::run(vector);
      if (!vector.expected.empty() && actual != vector.expected) {
        std::cerr << "active battle round mismatch: " << vector.name << '\n'
                  << "actual:   " << actual << '\n'
                  << "expected: " << vector.expected << '\n';
        return 1;
      }
    }
    std::cout << "PASS: " << vectors.size()
              << " active battle round snapshots\n";
    return 0;
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
