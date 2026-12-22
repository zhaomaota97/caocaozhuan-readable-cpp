#pragma once

#include <cstdint>

namespace caocao::native {

using ActionVisualGetDlgItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionVisualRedrawEntry = std::int32_t(__stdcall*)(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept;
using ActionVisualApplyEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, const std::uint8_t* record) noexcept;
using ActionVisualSystemColorEntry = std::uint32_t(__stdcall*)(
    std::int32_t index) noexcept;
using ActionVisualControlIdEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionVisualStyledControlEntry = void(__cdecl*)(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* point) noexcept;
using ActionVisualDetailEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

struct ActionDialogSelectionVisualDependencies {
  ActionVisualGetDlgItemEntry get_dialog_item;
  ActionVisualRedrawEntry redraw_window;
  ActionVisualApplyEntry apply_delta_468ebe;
  ActionVisualSystemColorEntry get_system_color;
  ActionVisualControlIdEntry get_control_id;
  ActionVisualStyledControlEntry draw_styled_control_4715ba;
  ActionVisualDetailEntry draw_selection_detail_46a6ae;
};

ActionDialogSelectionVisualDependencies&
action_dialog_selection_visual_dependencies() noexcept;
void reset_action_dialog_selection_visual_dependencies() noexcept;

// Native function 0x0046BE3B. Redraw the old and new active controls with the
// native selection identifiers when their byte state is below three, store the
// wrapped byte state, then clear the selected action record through 0x00468EBE.
void __fastcall update_action_dialog_selection_46be3b(
    void* receiver, void* unused_edx, std::uint32_t state) noexcept;

// Native function 0x0046BDAC. Choose system colours 15/8 for the default
// control, override to 13/14 when its id matches the active selection table,
// then draw the styled control and the selection-specific detail surface.
void __fastcall draw_action_dialog_selection_46bdac(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

}  // namespace caocao::native
