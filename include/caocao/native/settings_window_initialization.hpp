#pragma once

#include <cstdint>

namespace caocao::native {

using SettingsWindowGetDlgItemEntry = void* (__stdcall*)(
    void* window, std::int32_t identifier) noexcept;
using SettingsWindowSendDlgItemMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::int32_t identifier, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept;
using SettingsWindowGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using SettingsWindowCreateDialogEntry = void* (__stdcall*)(
    void* instance, const void* resource, void* parent, void* procedure,
    void* parameter) noexcept;
using SettingsWindowInitializeObjectEntry = void* (__cdecl*)(
    void* object) noexcept;
using SettingsWindowAppendExitEntry = std::int32_t (__cdecl*)(
    std::uint32_t callback) noexcept;
using SettingsWindowInstallTrackerEntry = void (__fastcall*)(
    void* holder, void* unused_edx, void* window) noexcept;
using SettingsWindowCopyStringEntry = std::uint8_t* (__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using SettingsWindowSelectTabEntry = void (__cdecl*)(
    std::int32_t tab) noexcept;
using SettingsWindowRefreshPanelEntry = void (__fastcall*)(
    void* action_record, void* unused_edx, void* window) noexcept;

struct SettingsWindowInitializationState {
  std::uint8_t* initialization_flag;
  void* text_object;
  void** tab_windows;
  std::uint32_t* selected_tab;
  void** main_action_panel;
};

struct SettingsWindowInitializationDependencies {
  SettingsWindowGetDlgItemEntry get_dlg_item;
  SettingsWindowSendDlgItemMessageEntry send_dlg_item_message;
  SettingsWindowGetWindowLongEntry get_window_long;
  SettingsWindowCreateDialogEntry create_dialog;
  SettingsWindowInitializeObjectEntry initialize_text_object;
  SettingsWindowAppendExitEntry append_exit_callback;
  SettingsWindowInstallTrackerEntry install_window_tracker;
  SettingsWindowCopyStringEntry copy_string;
  SettingsWindowSelectTabEntry select_tab;
  SettingsWindowRefreshPanelEntry refresh_panel;
};

SettingsWindowInitializationState&
settings_window_initialization_state() noexcept;
SettingsWindowInitializationDependencies&
settings_window_initialization_dependencies() noexcept;
void reset_settings_window_initialization_state() noexcept;
void reset_settings_window_initialization_dependencies() noexcept;

// Native function 0x00478F7B. Lazily create the fixed text object and exit
// callback, attach its window tracker to control 0x405, create all five
// settings pages from the native resource/procedure tables, select the global
// page, synchronize the tab control on fixed dialog 0x004B6A90 and refresh the
// action panel. The shipped function is thiscall with `ret 4`.
void __fastcall initialize_settings_window_478f7b(
    void* action_record, void* unused_edx, void* window) noexcept;

}  // namespace caocao::native
