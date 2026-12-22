#include <caocao/native/settings_mode_button_draw.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_paint_forwarders.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <array>
#include <cstdint>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kSettingsImageListSource = 0x00492E1CU;

std::int32_t __stdcall default_get_control_id(void* control) noexcept {
  return ::GetDlgCtrlID(static_cast<HWND>(control));
}

std::uint32_t __fastcall default_read_image_list(
    const void* source, void*) noexcept {
  return field_u32_add_available_actions(source);
}

void* __fastcall default_initialize_holder(
    void* holder, void*, std::uint32_t image_list,
    std::uint32_t image_index) noexcept {
  return initialize_u32_pair_initialize_window_image_object(holder, image_list, image_index);
}

void __cdecl default_draw(
    void* device_context, void* control, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  draw_window_owner_draw_default(
      device_context, control, mode, parameters, rectangle);
}

const SettingsModeButtonState kDefaultState = {
    reinterpret_cast<void*>(kSettingsImageListSource),
};

constexpr SettingsModeButtonDependencies kDefaultDependencies = {
    &default_get_control_id,
    &default_read_image_list,
    &default_initialize_holder,
    &default_draw,
};

SettingsModeButtonState current_state = kDefaultState;
SettingsModeButtonDependencies current_dependencies = kDefaultDependencies;

}  // namespace

SettingsModeButtonState& settings_mode_button_state() noexcept {
  return current_state;
}

SettingsModeButtonDependencies&
settings_mode_button_dependencies() noexcept {
  return current_dependencies;
}

void reset_settings_mode_button_state() noexcept {
  current_state = kDefaultState;
}

void reset_settings_mode_button_dependencies() noexcept {
  current_dependencies = kDefaultDependencies;
}

void __fastcall draw_settings_mode_button(
    void*, void*, void* device_context, void* control) noexcept {
  auto& hooks = current_dependencies;
  const auto identifier = hooks.get_control_id(control);

  std::uint32_t image_index = 0;
  switch (identifier) {
    case 0x0507:
      image_index = 0;
      break;
    case 0x0508:
      image_index = 1;
      break;
    case 0x0509:
      image_index = 2;
      break;
    case 0x050B:
      image_index = 3;
      break;
    case 2:
      hooks.draw(device_context, control, 1, nullptr, nullptr);
      return;
    default:
      // The native path reads its uninitialized local mode for unlisted
      // controls. No shipped settings dialog registers such a control.
      return;
  }

  std::array<std::uint32_t, 2> parameters{};
  (void)hooks.initialize_holder(
      parameters.data(), nullptr,
      hooks.read_image_list(current_state.image_list_source, nullptr),
      image_index);
  hooks.draw(device_context, control, 1, parameters.data(), nullptr);
}

}  // namespace caocao::native
