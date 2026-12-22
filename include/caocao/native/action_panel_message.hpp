#pragma once

#include <cstddef>
#include <cstdint>

namespace caocao::native {

using ActionPanelGetDialogItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionPanelFindChildEntry = void* (__cdecl*)(
    void* parent) noexcept;
using ActionPanelSetControlWindowEntry = void (__fastcall*)(
    void* object, void* unused_edx, void* window) noexcept;
using ActionPanelPaletteEntry = void (__cdecl*)(
    void* device_context) noexcept;
using ActionPanelPaintUnmatchedEntry = std::uint32_t (__cdecl*)(
    void* rectangle, std::uint32_t mode, void* clip) noexcept;
using ActionPanelFormatSelectionEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionPanelWindowActionEntry = void (__cdecl*)(void* window) noexcept;
using ActionPanelDraw135Entry = void (__cdecl*)(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* parameters, void* clip) noexcept;
using ActionPanelDrawEntry = void (__cdecl*)(
    void* device_context, void* rectangle, std::uint32_t mode,
    void* clip) noexcept;
using ActionPanelVirtualNoArgsEntry = void (*)(void* object) noexcept;
using ActionPanelVirtualPointerEntry = void (*)(
    void* object, void* argument) noexcept;
using ActionPanelVirtualWordEntry = void (*)(
    void* object, std::uint32_t argument) noexcept;
using ActionPanelSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ActionPanelMessageDependencies {
  ActionPanelGetDialogItemEntry get_dialog_item;
  ActionPanelFindChildEntry find_child_at_origin;
  ActionPanelSetControlWindowEntry set_control_window;
  ActionPanelPaletteEntry install_palette;
  ActionPanelPaintUnmatchedEntry paint_unmatched_row;
  ActionPanelFormatSelectionEntry format_action_selection;
  ActionPanelWindowActionEntry activate_window;
  ActionPanelWindowActionEntry refresh_window;
  ActionPanelDraw135Entry draw_control_135;
  ActionPanelDrawEntry draw_control_136;
  ActionPanelDrawEntry draw_control_138;
  ActionPanelVirtualNoArgsEntry virtual_28;
  ActionPanelVirtualPointerEntry virtual_2c;
  ActionPanelVirtualWordEntry virtual_30;
  ActionPanelVirtualWordEntry virtual_3c;
  ActionPanelVirtualNoArgsEntry virtual_40;
  ActionPanelVirtualNoArgsEntry virtual_44;
  ActionPanelSendMessageEntry send_message;
};

ActionPanelMessageDependencies& action_panel_message_dependencies() noexcept;
void reset_action_panel_message_dependencies() noexcept;

// Native action-panel window procedure at vtable 0x00487700 + 0x24 and image
// address dispatch_action_panel_message. Preserve the native control-registration, owner-draw,
// notification, palette, row-render and default-branch ordering.
std::uint32_t __fastcall dispatch_action_panel_message(
    void* object, void* unused_edx, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::uintptr_t lparam) noexcept;

}  // namespace caocao::native
