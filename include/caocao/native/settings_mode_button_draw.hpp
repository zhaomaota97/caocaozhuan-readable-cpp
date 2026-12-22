#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsModeButtonControlIdEntry = std::int32_t (__stdcall*)(
    void* control) noexcept;
using SettingsModeButtonReadImageListEntry = std::uint32_t (__fastcall*)(
    const void* source, void* unused_edx) noexcept;
using SettingsModeButtonInitializeHolderEntry = void* (__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t image_list,
    std::uint32_t image_index) noexcept;
using SettingsModeButtonDrawEntry = void (__cdecl*)(
    void* device_context, void* control, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept;

struct SettingsModeButtonState {
  const void* image_list_source;
};

struct SettingsModeButtonDependencies {
  SettingsModeButtonControlIdEntry get_control_id;
  SettingsModeButtonReadImageListEntry read_image_list;
  SettingsModeButtonInitializeHolderEntry initialize_holder;
  SettingsModeButtonDrawEntry draw;
};

SettingsModeButtonState& settings_mode_button_state() noexcept;
SettingsModeButtonDependencies& settings_mode_button_dependencies() noexcept;
void reset_settings_mode_button_state() noexcept;
void reset_settings_mode_button_dependencies() noexcept;

// Native function 0x0045BD05. Owner-draw the settings mode controls: control
// 0x507/0x508/0x509/0x50B draws image-list entry 0/1/2/3, while the dialog
// default control 2 draws with no custom parameters.
void __fastcall draw_settings_mode_button(
    void* receiver, void* unused_edx, void* device_context,
    void* control) noexcept;

}  // namespace caocao::native
