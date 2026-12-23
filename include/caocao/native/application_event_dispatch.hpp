#pragma once

#include <cstdint>

namespace caocao::native {

using ApplicationEventNoArgumentEntry = void(__cdecl*)() noexcept;
using ApplicationEventWindowEntry =
    void(__cdecl*)(void* window) noexcept;
using ApplicationEventObjectEntry =
    void(__fastcall*)(void* object, void* unused_edx) noexcept;
using ApplicationEventObjectWindowEntry = void(__fastcall*)(
    void* object, void* unused_edx, void* window) noexcept;

struct ApplicationEventDispatchDependencies {
  ApplicationEventNoArgumentEntry save_state;
  ApplicationEventNoArgumentEntry finish_load_state;
  ApplicationEventNoArgumentEntry post_application_close;
  ApplicationEventWindowEntry open_action_panel;
  ApplicationEventNoArgumentEntry show_status_region;
  ApplicationEventNoArgumentEntry open_settings;
  ApplicationEventNoArgumentEntry toggle_popup;
  ApplicationEventNoArgumentEntry refresh_editor_condition;
  ApplicationEventNoArgumentEntry select_mode_seven;
  ApplicationEventWindowEntry run_configuration_dialog;
  ApplicationEventObjectEntry initialize_small_dialog_object;
  ApplicationEventObjectWindowEntry open_small_dialog_object;
  ApplicationEventObjectEntry construct_text_layout_object;
  ApplicationEventObjectEntry open_text_layout_object;
  ApplicationEventObjectEntry destroy_text_layout_object;
  ApplicationEventObjectEntry construct_nested_window_object;
  ApplicationEventObjectEntry open_nested_window_object;
  ApplicationEventObjectEntry destroy_nested_window_object;
};

ApplicationEventDispatchDependencies&
application_event_dispatch_dependencies() noexcept;
void reset_application_event_dispatch_dependencies() noexcept;

// Dispatch the native application command IDs. Event 0x65 saves state, 0x66
// finishes loading, 0x68 posts WM_CLOSE, 0x69 opens the action panel and 0x6A
// through 0x6E invoke the status, settings, popup, editor-refresh and mode
// operations. Events 0x9C89, 0x9CD3, 0x9CD6 and 0x9CD7 open their fixed
// dialogs with the exact stack-object construction and destruction order.
// Every path returns zero.
std::uint32_t __cdecl dispatch_application_event(
    void* window, std::uint32_t unused, std::uint32_t message) noexcept;

}  // namespace caocao::native
