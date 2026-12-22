#pragma once

#include <cstdint>

namespace caocao::native {

using ConfigurationWindowGetItemEntry = void* (__stdcall*)(
    void* parent, std::int32_t identifier) noexcept;
using ConfigurationWindowSendEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ConfigurationWindowMaskEntry = std::uint32_t (__cdecl*)(
    const void* state, std::uint32_t mask) noexcept;
using ConfigurationWindowByteEntry = std::uint8_t (__fastcall*)(
    const void* state, void* unused_edx) noexcept;
using ConfigurationWindowSessionEntry = void (__cdecl*)(
    void* item, std::int32_t ending) noexcept;
using ConfigurationWindowParentEntry = void (__cdecl*)(void* parent) noexcept;
using ConfigurationWindowRepaintEntry = void (__cdecl*)(
    void* window, std::uintptr_t ignored) noexcept;
using ConfigurationWindowApplyModeEntry = std::uint8_t (__fastcall*)(
    void* state, void* unused_edx, std::uint8_t value,
    std::uint32_t mode) noexcept;
using ConfigurationWindowBorderEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept;
using ConfigurationWindowOwnerDrawEntry = void (__cdecl*)(
    void* device_context, void* window, std::int32_t mode,
    void* parameters, std::int32_t* rectangle) noexcept;
using ConfigurationWindowListDrawEntry = void (__cdecl*)(
    void* item, std::int32_t mode, std::int32_t* point) noexcept;
using ConfigurationWindowEndDialogEntry = std::intptr_t (__stdcall*)(
    void* window, std::intptr_t result) noexcept;
using ConfigurationWindowInvalidateEntry = std::int32_t (__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase) noexcept;
using ConfigurationWindowUpdateEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using ConfigurationWindowCountEntry = std::uint8_t (__cdecl*)() noexcept;
using ConfigurationWindowDescriptorEntry = std::intptr_t (__cdecl*)(
    std::uint32_t selector) noexcept;

struct ConfigurationWindowDependencies {
  ConfigurationWindowGetItemEntry get_item;
  ConfigurationWindowSendEntry send_message;
  ConfigurationWindowMaskEntry query_state_mask;
  ConfigurationWindowByteEntry read_choice_41c330;
  ConfigurationWindowByteEntry read_type_41c310;
  ConfigurationWindowByteEntry read_resource_mode_40b8b0;
  ConfigurationWindowSessionEntry set_session_end;
  ConfigurationWindowParentEntry apply_selection_41b92d;
  ConfigurationWindowParentEntry initialize_controls_41bdb1;
  ConfigurationWindowEndDialogEntry end_dialog;
  ConfigurationWindowInvalidateEntry invalidate_rect;
  ConfigurationWindowUpdateEntry update_window;
  ConfigurationWindowParentEntry reparent_47252b;
  ConfigurationWindowRepaintEntry repaint_47257e;
  ConfigurationWindowApplyModeEntry apply_mode_40af77;
  ConfigurationWindowBorderEntry draw_border_7128b;
  ConfigurationWindowBorderEntry draw_styled_border_7158b;
  ConfigurationWindowOwnerDrawEntry draw_owner_button_71981;
  ConfigurationWindowListDrawEntry draw_list_item_71fde;
  ConfigurationWindowCountEntry item_count_41c3b0;
  ConfigurationWindowDescriptorEntry item_descriptor_40af14;
};

ConfigurationWindowDependencies&
configuration_window_dependencies() noexcept;
void reset_configuration_window_dependencies() noexcept;

// Native function 0x0041BADD. Dispatch the configuration dialog's fixed
// WM_INITDIALOG, WM_COMMAND, WM_DRAWITEM, WM_CTLCOLOR*, and IME messages. The
// three CTLCOLOR paths temporarily apply the selected resource mode while
// drawing and restore the previous mode afterward. Only WM_INITDIALOG returns
// one; every other path returns zero.
std::intptr_t __stdcall configuration_window_procedure_41badd(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

// Native function 0x0041BDB1. Synchronize the five state-mask checks, three
// choice buttons, three type buttons, mode list contents and selected mode.
void __cdecl initialize_configuration_window_controls_41bdb1(
    void* parent) noexcept;

std::intptr_t __stdcall configuration_window_procedure_41badd_with_dependencies(
    void* parent, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam,
    const ConfigurationWindowDependencies& dependencies) noexcept;
void __cdecl initialize_configuration_window_controls_41bdb1_with_dependencies(
    void* parent,
    const ConfigurationWindowDependencies& dependencies) noexcept;

}  // namespace caocao::native
