#include <caocao/native/scene_resource_selection.hpp>

#include <caocao/native/action_list.hpp>
#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_record.hpp>
#include <caocao/native/menu_state.hpp>
#include <caocao/native/scene_resource_refresh.hpp>

namespace caocao::native {
namespace {

auto* const kNativeSceneMode = reinterpret_cast<volatile std::uint32_t*>(
    static_cast<std::uintptr_t>(0x004af4bcu));
auto* const kNativeResourceWord = reinterpret_cast<volatile std::uint16_t*>(
    static_cast<std::uintptr_t>(0x00498078u));
auto* const kNativeSelectedWord = reinterpret_cast<volatile std::uint16_t*>(
    static_cast<std::uintptr_t>(0x0049cee4u));
auto* const kNativeSelectionFlag = reinterpret_cast<volatile std::uint16_t*>(
    static_cast<std::uintptr_t>(0x0049cee0u));

const SceneResourceSelectionDependencies kDefaultDependencies = {
    &query_native_scene_resource_status,
    &update_native_scene_resource_menu,
    &look_up_native_scene_resource_record,
    &read_native_scene_resource_record_field,
    &clear_record_selector_bits,
    &select_native_scene_resource_action,
    kNativeSceneMode,
    kNativeResourceWord,
    kNativeSelectedWord,
    kNativeSelectionFlag,
};

SceneResourceSelectionDependencies dependencies = kDefaultDependencies;

}  // namespace

SceneResourceSelectionDependencies&
scene_resource_selection_dependencies() noexcept {
  return dependencies;
}

void reset_scene_resource_selection_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void* __cdecl look_up_native_scene_resource_record(
    std::uint32_t index) noexcept {
  return reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(record_address(index)));
}

std::uint32_t __fastcall read_native_scene_resource_record_field(
    void* object) noexcept {
  return field_u16_lookup_status_record(object);
}

std::uint32_t __cdecl update_native_scene_resource_menu(
    std::uint32_t selected) noexcept {
  update_checked_game_menu_state(selected);
  return 0U;
}

std::uint32_t __cdecl select_native_scene_resource_action(
    std::uint32_t action_index) noexcept {
  ensure_action_index_selected(action_index);
  return 0U;
}

std::uint32_t __cdecl update_scene_resource_selection() noexcept {
  auto& hooks = scene_resource_selection_dependencies();
  auto eax = hooks.query_status();
  if (eax == 0U) return 0U;

  if (*hooks.scene_mode == 1U) {
    const auto current = *hooks.resource_word;
    const auto masked = static_cast<std::uint16_t>(current & 0x7fffU);
    (void)masked;
    if (current != 0xffffU && current != *hooks.selected_word) {
      *hooks.selection_flag = 0U;
      eax = hooks.update_menu(0U);
      return (eax & 0xffff0000U) | 2U;
    }
    return 0U;
  }

  if (*hooks.scene_mode == 2U) {
    const auto current = *hooks.resource_word;
    const auto masked = static_cast<std::uint16_t>(current & 0x7fffU);
    if (masked >= 0x80U) return 0U;

    auto* record = hooks.look_up_record(masked);
    if (record == nullptr) return 0U;

    eax = hooks.read_record_field(record);
    eax &= 0xffffU;
    eax = hooks.mask_record_field(eax);
    const auto field = static_cast<std::uint16_t>(eax);
    if (field < 0xffU) {
      eax = hooks.perform_selection(field);
    }
    return eax & 0xffff0000U;
  }

  return eax & 0xffff0000U;
}

}  // namespace caocao::native
