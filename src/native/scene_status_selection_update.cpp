#include <caocao/native/scene_status_selection_update.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/scene_resource_selection.hpp>
#include <caocao/native/scene_resource_refresh.hpp>
#include <caocao/native/scene_transition_update.hpp>
#include <caocao/native/status_occupancy.hpp>
#include <caocao/native/status_records.hpp>
#include <caocao/native/status_render.hpp>
#include <caocao/native/window_object_state.hpp>

#include <cstdint>

namespace caocao::native {
namespace {

auto* const kNativeSceneStatus = reinterpret_cast<volatile std::uint32_t*>(
    static_cast<std::uintptr_t>(0x004af4bcu));
auto* const kNativePreviousSceneStatus =
    reinterpret_cast<volatile std::uint32_t*>(
        static_cast<std::uintptr_t>(0x004abf98u));
auto* const kNativeSelectionTrigger =
    reinterpret_cast<volatile std::uint16_t*>(
        static_cast<std::uintptr_t>(0x0049cee0u));
auto* const kNativeSelectedIndex =
    reinterpret_cast<volatile std::uint16_t*>(
        static_cast<std::uintptr_t>(0x00498078u));
auto* const kNativeSelectedRecord =
    reinterpret_cast<volatile std::uint16_t*>(
        static_cast<std::uintptr_t>(0x0049cee4u));

void* __cdecl default_resolve_record(std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address(index)));
}

std::uint16_t __cdecl default_classify_pair(
    void* first, void* second) noexcept {
  return classify_status_pair_direction(first, second);
}

std::uint16_t __fastcall default_read_pair_word(
    const void* object, void*) noexcept {
  return field_u16_default_read_word_slot_2(object);
}

void __fastcall default_store_pair_word(
    void* object, void*, std::uint32_t value) noexcept {
  store_u16_reset_game_status_objects(object, value);
}

void __cdecl default_render_map_frame() noexcept {
  render_status_map_frame();
}

std::uint16_t __fastcall default_read_status_word(
    const void* object, void*) noexcept {
  return field_u16_lookup_status_record(object);
}

std::uint16_t __cdecl default_mask_status_word(
    std::uint16_t value) noexcept {
  return static_cast<std::uint16_t>(low_twelve_bits(value));
}

void __fastcall default_hide_main_window(void* object, void*) noexcept {
  hide_main_window_if_unmarked(object, nullptr);
}

std::uint32_t __cdecl default_dispatch_transition(
    std::uint16_t mode, std::uint16_t value) noexcept {
  return dispatch_scene_transition_update(mode, value);
}

const SceneStatusSelectionUpdateDependencies kDefaultDependencies = {
    &default_resolve_record,
    &query_native_scene_resource_status,
    &update_scene_resource_selection,
    &update_selected_game_menu_state_menu_state_slot_1,
    &resolve_native_selected_status_record,
    &default_classify_pair,
    &default_read_pair_word,
    &default_store_pair_word,
    &default_render_map_frame,
    &default_read_status_word,
    &default_mask_status_word,
    &default_hide_main_window,
    &default_dispatch_transition,
    kNativeSceneStatus,
    kNativePreviousSceneStatus,
    kNativeSelectionTrigger,
    kNativeSelectedIndex,
    kNativeSelectedRecord,
    0x004b6028U,
};

SceneStatusSelectionUpdateDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneStatusSelectionUpdateDependencies&
scene_status_selection_update_dependencies() noexcept {
  return dependencies;
}

void reset_scene_status_selection_update_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __cdecl resolve_native_selected_status_record() noexcept {
  return reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      finish_status_record_selection()));
}

void __cdecl refresh_scene_status_selection() noexcept {
  auto& hooks = scene_status_selection_update_dependencies();

  (void)hooks.resolve_record(0x80U);
  if (hooks.query_scene_status() == 0U) return;

  if (*hooks.scene_status != *hooks.previous_scene_status) {
    *hooks.previous_scene_status = *hooks.scene_status;
    if ((hooks.update_resource_selection() & 0xffffU) == 1U) {
      hooks.update_menu_state();
    }
  }

  if (*hooks.selection_trigger != 0U) return;
  if (static_cast<std::int32_t>(*hooks.selected_index) >= 0x80) return;

  void* const first = hooks.resolve_record(*hooks.selected_index);
  void* const second = *hooks.selected_record == 0xffffU
                           ? hooks.resolve_record(0U)
                           : hooks.resolve_selected_record();

  const auto pair_word = hooks.classify_pair(first, second);
  const auto saved_pair_word = hooks.read_pair_word(first, nullptr);
  hooks.store_pair_word(first, nullptr, pair_word);
  hooks.render_map_frame();

  const auto status_word = hooks.mask_status_word(
      hooks.read_status_word(first, nullptr));
  hooks.hide_main_window(
      reinterpret_cast<void*>(hooks.main_window_object), nullptr);
  (void)hooks.dispatch_transition(1U, status_word);

  hooks.store_pair_word(first, nullptr, saved_pair_word);
  hooks.render_map_frame();
  hooks.update_menu_state();
  *hooks.selection_trigger = 0xffffU;
}

}  // namespace caocao::native
