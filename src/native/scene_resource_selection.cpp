#include <caocao/native/scene_resource_selection.hpp>

namespace caocao::native {
namespace {

std::uint32_t scene_mode_storage = 0U;
std::uint16_t resource_word_storage = 0U;
std::uint16_t selected_word_storage = 0U;
std::uint16_t selection_flag_storage = 0U;

std::uint32_t __cdecl default_query_status() noexcept {
  return 0U;
}

std::uint32_t __cdecl default_update_menu(std::uint32_t) noexcept {
  return 0U;
}

void* __cdecl default_look_up_record(std::uint32_t) noexcept {
  return nullptr;
}

std::uint32_t __fastcall default_read_record_field(void*) noexcept {
  return 0U;
}

std::uint32_t __cdecl default_mask_record_field(
    std::uint32_t value) noexcept {
  return value & 0xffff0fffU;
}

std::uint32_t __cdecl default_perform_selection(std::uint32_t) noexcept {
  return 0U;
}

const SceneResourceSelectionDependencies kDefaultDependencies = {
    &default_query_status,
    &default_update_menu,
    &default_look_up_record,
    &default_read_record_field,
    &default_mask_record_field,
    &default_perform_selection,
    &scene_mode_storage,
    &resource_word_storage,
    &selected_word_storage,
    &selection_flag_storage,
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
