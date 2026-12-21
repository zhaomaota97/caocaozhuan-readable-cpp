#include <caocao/native/settings_tab_switch.hpp>

#include <caocao/native/action_summary_panel.hpp>
#include <caocao/native/direct_sound.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kTabs4b6ba8 = 0x004B6BA8U;
constexpr std::uintptr_t kSound4b69b0 = 0x004B69B0U;

int __stdcall system_is_window_visible(const void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(const_cast<void*>(window)));
}

int __stdcall system_show_window(void* window, int command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __fastcall default_play_tab_sound(void* state, void*, std::int32_t sound) noexcept {
  play_direct_sound_forced_4746ad(
      static_cast<DirectSoundState*>(state), nullptr, sound);
}

std::uint32_t __cdecl default_get_selected_tab() noexcept {
  return differential_action_summary_mode_48e9a8();
}

void __cdecl default_set_selected_tab(std::uint32_t tab) noexcept {
  set_differential_action_summary_mode_48e9a8(tab);
}

SettingsTabSwitchState current_state = {
    reinterpret_cast<void**>(kTabs4b6ba8),
    reinterpret_cast<void*>(kSound4b69b0),
};

SettingsTabSwitchDependencies current_dependencies = {
    &system_is_window_visible,
    &system_show_window,
    &default_play_tab_sound,
    &default_get_selected_tab,
    &default_set_selected_tab,
};

}  // namespace

SettingsTabSwitchState& settings_tab_switch_state() noexcept {
  return current_state;
}

SettingsTabSwitchDependencies& settings_tab_switch_dependencies() noexcept {
  return current_dependencies;
}

void reset_settings_tab_switch_state() noexcept {
  current_state = {
      reinterpret_cast<void**>(kTabs4b6ba8),
      reinterpret_cast<void*>(kSound4b69b0),
  };
}

void reset_settings_tab_switch_dependencies() noexcept {
  current_dependencies = {
      &system_is_window_visible,
      &system_show_window,
      &default_play_tab_sound,
      &default_get_selected_tab,
      &default_set_selected_tab,
  };
}

void __cdecl select_settings_tab_4790da(std::int32_t tab) noexcept {
  auto& hooks = current_dependencies;
  auto& state = current_state;
  const auto previous = static_cast<std::int32_t>(hooks.get_selected_tab());
  if (previous != -1) {
    if (tab != previous && hooks.is_window_visible(state.tab_windows[previous]) != 0) {
      hooks.play_tab_sound(state.sound_state, nullptr, 0);
    }
    (void)hooks.show_window(state.tab_windows[previous], 0);
  }
  if (tab == -1) tab = 0;
  (void)hooks.show_window(state.tab_windows[tab], 5);
  hooks.set_selected_tab(static_cast<std::uint32_t>(tab));
}

}  // namespace caocao::native
