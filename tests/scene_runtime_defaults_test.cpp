#include <caocao/native/scene_main_loop.hpp>
#include <caocao/native/scene_state_dispatch.hpp>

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

  if (!loop_wired || !dispatch_wired) {
    std::cerr << "scene runtime production defaults are disconnected\n";
    return 1;
  }
  std::cout << "PASS: scene runtime production defaults\n";
  return 0;
}
