#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsTabVisibleEntry = int (__stdcall*)(const void* window) noexcept;
using SettingsTabShowEntry = int (__stdcall*)(void* window, int command) noexcept;
using SettingsTabSoundEntry = void (__fastcall*)(
    void* sound_state, void* unused_edx, std::int32_t sound) noexcept;
using SettingsTabModeEntry = std::uint32_t (__cdecl*)() noexcept;
using SettingsTabSetModeEntry = void (__cdecl*)(std::uint32_t mode) noexcept;

struct SettingsTabSwitchState {
  void** tab_windows;
  void* sound_state;
};

struct SettingsTabSwitchDependencies {
  SettingsTabVisibleEntry is_window_visible;
  SettingsTabShowEntry show_window;
  SettingsTabSoundEntry play_tab_sound;
  SettingsTabModeEntry get_selected_tab;
  SettingsTabSetModeEntry set_selected_tab;
};

SettingsTabSwitchState& settings_tab_switch_state() noexcept;
SettingsTabSwitchDependencies& settings_tab_switch_dependencies() noexcept;
void reset_settings_tab_switch_state() noexcept;
void reset_settings_tab_switch_dependencies() noexcept;

// Native function 0x004790DA. Hide the previous settings page, play the tab
// change sound only when that page was visible and differs from the request,
// normalize -1 to page zero, show the requested page with command five and
// publish the selected index through global 0x0048E9A8.
void __cdecl select_settings_tab_4790da(std::int32_t tab) noexcept;

}  // namespace caocao::native
