#include <caocao/native/scene_main_loop.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_status.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/mouse_input.hpp>
#include <caocao/native/render_frame_counter.hpp>
#include <caocao/native/scene_resource_refresh.hpp>
#include <caocao/native/scene_status_selection_update.hpp>
#include <caocao/native/scene_transition_update.hpp>
#include <caocao/native/status_record_cursor_selection.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/status_render.hpp>
#include <caocao/native/timing_wait.hpp>
#include <caocao/native/window_scrollbar.hpp>

namespace caocao::native {
namespace {

auto* const kNativeSceneMode = reinterpret_cast<volatile std::uint32_t*>(
    static_cast<std::uintptr_t>(0x004af4bcu));
auto* const kNativeTransitionState =
    reinterpret_cast<volatile std::uint32_t*>(
        static_cast<std::uintptr_t>(0x004abf9cu));

const SceneMainLoopDependencies kDefaultDependencies = {
    &update_selected_game_menu_state_menu_state_slot_1,
    &read_native_scene_input,
    &submit_native_scene_input,
    &prepare_native_scene_frame,
    &cursor_interaction_code,
    &refresh_status_record_under_cursor,
    &refresh_scene_resource,
    &update_native_scene_frame,
    &maintain_status_records,
    &reduce_status_word_table,
    &retain_render_frame,
    &draw_status_map_layer,
    &release_render_frame,
    &apply_native_scene_window_transition,
    &wait_for_timing,
    kNativeSceneMode,
    kNativeTransitionState,
};

SceneMainLoopDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneMainLoopDependencies& scene_main_loop_dependencies() noexcept {
  return dependencies;
}

void reset_scene_main_loop_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall read_native_scene_input(
    void* object, void* unused_edx) noexcept {
  (void)unused_edx;
  return field_u8_default_source_target_index(object);
}

void __fastcall submit_native_scene_input(
    void* timing, void* unused_edx, std::uint32_t amount) noexcept {
  (void)unused_edx;
  set_timing_deadline_default_set_deadline(timing, nullptr, amount);
}

void __fastcall prepare_native_scene_frame(
    void* tracker, void* unused_edx) noexcept {
  poll_scrollbar_cursor(tracker, unused_edx);
}

std::uint32_t __cdecl update_native_scene_frame() noexcept {
  refresh_scene_status_selection();
  return 0U;
}

void __cdecl apply_native_scene_window_transition(
    std::uint32_t mode, std::uint32_t value) noexcept {
  (void)dispatch_scene_transition_update(
      static_cast<std::uint16_t>(mode),
      static_cast<std::uint16_t>(value));
}

std::uint32_t __cdecl run_scene_main_loop() noexcept {
  auto& hooks = scene_main_loop_dependencies();
  hooks.initialize();
  for (;;) {
    const auto input = hooks.read_input(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b0770U)),
        nullptr);
    hooks.submit_input(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x004b1b18U)),
        nullptr, static_cast<std::uint32_t>(input));

    *hooks.transition_state = 0U;
    hooks.prepare_scene(
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(0x00497fb0U)),
        nullptr);
    *hooks.scene_mode = hooks.query_mode();
    hooks.maintain_status_records();
    hooks.refresh_resource();
    const auto update_result = hooks.update_scene();
    if ((*hooks.transition_state & 0x6eU) != 0U) {
      return (update_result & 0xffff0000U) |
             (*hooks.transition_state & 0xffffU);
    }

    hooks.update_status();
    hooks.render_front();
    hooks.retain_frame();
    hooks.render_back();
    hooks.release_frame();
    hooks.set_window_state(0U, 0xffU);
    hooks.update_environment();
    if ((*hooks.transition_state & 0x6eU) != 0U) {
      return *hooks.transition_state & 0xffffU;
    }
  }
}

}  // namespace caocao::native
