#include <caocao/native/scene_main_loop.hpp>
#include <caocao/native/scene_resource_refresh.hpp>
#include <caocao/native/scene_resource_selection.hpp>
#include <caocao/native/scene_status_selection_update.hpp>
#include <caocao/native/scene_state_dispatch.hpp>
#include <caocao/native/runtime_world_reset.hpp>

#include <cstdint>
#include <iostream>

namespace caocao::native {

void __cdecl update_selected_game_menu_state_menu_state_slot_1() noexcept;
std::uint32_t __cdecl cursor_interaction_code() noexcept;
void __cdecl refresh_status_record_under_cursor() noexcept;
void __cdecl refresh_scene_resource() noexcept;
void __cdecl maintain_status_records() noexcept;
void __cdecl reduce_status_word_table() noexcept;
void __cdecl retain_render_frame() noexcept;
void __cdecl draw_status_map_layer() noexcept;
void __cdecl release_render_frame() noexcept;
void __cdecl wait_for_timing() noexcept;
void __cdecl reset_runtime_world() noexcept;
void __fastcall hide_main_window_if_unmarked(void* object,
                                             void* unused_edx) noexcept;
void __cdecl update_game_window_cursor(std::int32_t cursor_index) noexcept;
std::uint32_t __cdecl clear_record_selector_bits(
    std::uint32_t value) noexcept;
void __cdecl finish_status_world_transition() noexcept;

}  // namespace caocao::native

namespace {

template <typename Left, typename Right>
bool same_function(Left left, Right right) noexcept {
  return reinterpret_cast<const void*>(left) ==
         reinterpret_cast<const void*>(right);
}

}  // namespace

int main() {
  using namespace caocao::native;

  reset_scene_main_loop_dependencies();
  const auto& loop = scene_main_loop_dependencies();
  const bool loop_wired =
      same_function(loop.initialize,
                    &update_selected_game_menu_state_menu_state_slot_1) &&
      same_function(loop.read_input, &read_native_scene_input) &&
      same_function(loop.submit_input, &submit_native_scene_input) &&
      same_function(loop.prepare_scene, &prepare_native_scene_frame) &&
      loop.query_mode == &cursor_interaction_code &&
      loop.maintain_status_records == &refresh_status_record_under_cursor &&
      loop.refresh_resource == &refresh_scene_resource &&
      loop.update_scene == &update_native_scene_frame &&
      loop.update_status == &maintain_status_records &&
      loop.render_front == &reduce_status_word_table &&
      loop.retain_frame == &retain_render_frame &&
      loop.render_back == &draw_status_map_layer &&
      loop.release_frame == &release_render_frame &&
      loop.set_window_state == &apply_native_scene_window_transition &&
      loop.update_environment == &wait_for_timing &&
      loop.scene_mode == reinterpret_cast<volatile std::uint32_t*>(
                              static_cast<std::uintptr_t>(0x004af4bcu)) &&
      loop.transition_state == reinterpret_cast<volatile std::uint32_t*>(
                                   static_cast<std::uintptr_t>(0x004abf9cu));

  reset_scene_state_dispatch_dependencies();
  const auto& dispatch = scene_state_dispatch_dependencies();
  const bool dispatch_wired =
      dispatch.query_mode == &query_native_scene_state_mode &&
      dispatch.prepare_scene == &reset_runtime_world &&
      dispatch.update_scene == &run_scene_main_loop &&
      dispatch.show_window == &show_native_scene_state_window &&
      dispatch.scene_flags == reinterpret_cast<std::uint32_t*>(
                                  static_cast<std::uintptr_t>(0x004abf9cu)) &&
      dispatch.window == reinterpret_cast<std::uint32_t*>(
                             static_cast<std::uintptr_t>(0x004b7508u));

  reset_scene_resource_refresh_dependencies();
  const auto& resource = scene_resource_refresh_dependencies();
  const bool resource_wired =
      resource.retain_frame == &retain_render_frame &&
      resource.unload_resource == &hide_main_window_if_unmarked &&
      resource.load_resource == &load_native_scene_resource_popup &&
      resource.query_status == &query_native_scene_resource_status &&
      resource.select_menu == &update_game_window_cursor &&
      resource.release_frame == &release_render_frame &&
      resource.resource_word ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x00498078u)) &&
      resource.source_pointer ==
          reinterpret_cast<const void* volatile*>(
              static_cast<std::uintptr_t>(0x004a1108u)) &&
      resource.compared_resource_word ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x0049cee4u)) &&
      resource.resource == reinterpret_cast<void*>(
                               static_cast<std::uintptr_t>(0x004b6028u));

  reset_scene_resource_selection_dependencies();
  const auto& selection = scene_resource_selection_dependencies();
  const bool selection_wired =
      selection.query_status == &query_native_scene_resource_status &&
      selection.update_menu == &update_native_scene_resource_menu &&
      selection.look_up_record == &look_up_native_scene_resource_record &&
      selection.read_record_field ==
          &read_native_scene_resource_record_field &&
      selection.mask_record_field == &clear_record_selector_bits &&
      selection.perform_selection == &select_native_scene_resource_action &&
      selection.scene_mode ==
          reinterpret_cast<volatile std::uint32_t*>(
              static_cast<std::uintptr_t>(0x004af4bcu)) &&
      selection.resource_word ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x00498078u)) &&
      selection.selected_word ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x0049cee4u)) &&
      selection.selection_flag ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x0049cee0u));

  reset_scene_status_selection_update_dependencies();
  const auto& status_selection =
      scene_status_selection_update_dependencies();
  const bool status_selection_wired =
      status_selection.query_scene_status ==
          &query_native_scene_resource_status &&
      status_selection.update_resource_selection ==
          &update_scene_resource_selection &&
      status_selection.resolve_selected_record ==
          &resolve_native_selected_status_record &&
      status_selection.scene_status ==
          reinterpret_cast<volatile std::uint32_t*>(
              static_cast<std::uintptr_t>(0x004af4bcu)) &&
      status_selection.previous_scene_status ==
          reinterpret_cast<volatile std::uint32_t*>(
              static_cast<std::uintptr_t>(0x004abf98u)) &&
      status_selection.selection_trigger ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x0049cee0u)) &&
      status_selection.selected_index ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x00498078u)) &&
      status_selection.selected_record ==
          reinterpret_cast<volatile std::uint16_t*>(
              static_cast<std::uintptr_t>(0x0049cee4u)) &&
      status_selection.main_window_object == 0x004b6028U;

  reset_runtime_world_reset_dependencies();
  const bool transition_wired =
      runtime_world_reset_dependencies().finish_status_transition ==
      &finish_status_world_transition;

  if (!loop_wired || !dispatch_wired || !resource_wired ||
      !selection_wired || !status_selection_wired || !transition_wired) {
    if (!loop_wired) std::cerr << "main loop defaults disconnected\n";
    if (!dispatch_wired) std::cerr << "state dispatch defaults disconnected\n";
    if (!resource_wired) std::cerr << "resource refresh defaults disconnected\n";
    if (!selection_wired) {
      std::cerr << "resource selection defaults disconnected\n";
    }
    if (!status_selection_wired) {
      std::cerr << "status selection defaults disconnected\n";
      if (status_selection.query_scene_status !=
          &query_native_scene_resource_status) {
        std::cerr << "  query mismatch\n";
      }
      if (status_selection.update_resource_selection !=
          &update_scene_resource_selection) {
        std::cerr << "  resource update mismatch\n";
      }
      if (status_selection.resolve_selected_record !=
          &resolve_native_selected_status_record) {
        std::cerr << "  selected record mismatch\n";
      }
      if (status_selection.main_window_object != 0x004b6028U) {
        std::cerr << "  main window mismatch\n";
      }
    }
    if (!transition_wired) {
      std::cerr << "world transition defaults disconnected\n";
    }
    std::cerr << "scene runtime production defaults are disconnected\n";
    return 1;
  }
  std::cout << "PASS: scene runtime production defaults\n";
  return 0;
}
