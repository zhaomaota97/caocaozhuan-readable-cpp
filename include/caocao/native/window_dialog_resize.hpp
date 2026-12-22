#pragma once

#include <caocao/native/window_item_layout.hpp>

#include <cstdarg>
#include <cstdint>

namespace caocao::native {

using WindowDialogCreateEntry = std::intptr_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t resource,
    void* parent) noexcept;
using WindowDialogFieldEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using WindowDialogBaseUnitsEntry = std::uint32_t (__stdcall*)() noexcept;
using WindowDialogItemEntry = void* (__stdcall*)(
    void* window, std::int32_t identifier) noexcept;
using WindowDialogRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeLayoutRectangle* rectangle) noexcept;
using WindowDialogClientInParentEntry = std::int32_t (__cdecl*)(
    void* window, NativeLayoutRectangle* rectangle) noexcept;
using WindowDialogCenterEntry = void (__cdecl*)(void* window, void* anchor) noexcept;
using WindowDialogTextEntry = void (__cdecl*)(
    void* window, const char* text, ...) noexcept;
using WindowDialogVFormatEntry = int (__cdecl*)(
    char* destination, const char* format, va_list arguments) noexcept;
using WindowDialogSetTextEntry = int (__stdcall*)(
    void* window, const char* text) noexcept;
using WindowDialogShowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using WindowDialogMainWindowEntry = void* (__stdcall*)() noexcept;

struct WindowDialogResizeDependencies {
  WindowDialogCreateEntry create_dialog;
  WindowDialogFieldEntry field_resize_help_dialog_slot_1;
  WindowDialogFieldEntry field_resize_help_dialog_slot_2;
  WindowDialogFieldEntry field_resize_help_dialog_slot_3;
  WindowDialogBaseUnitsEntry get_dialog_base_units;
  WindowDialogItemEntry get_dialog_item;
  WindowLayoutSetPositionEntry set_window_position;
  WindowDialogRectangleEntry get_window_rectangle;
  WindowDialogRectangleEntry get_client_rectangle;
  WindowDialogClientInParentEntry get_client_rectangle_in_parent;
  WindowDialogCenterEntry center_window;
  WindowDialogTextEntry format_window_text;
  WindowDialogVFormatEntry vformat;
  WindowDialogSetTextEntry set_window_text;
  WindowDialogShowEntry show_window;
  WindowDialogMainWindowEntry main_game_window;
};

WindowDialogResizeDependencies& window_dialog_resize_dependencies() noexcept;
void reset_window_dialog_resize_dependencies() noexcept;

// Native function 461DDC. Format the cdecl variable arguments into the
// native 256-byte stack buffer, then replace the target window text.
void __cdecl format_window_text(
    void* window, const char* format, ...) noexcept;

// Native function 0x00470E93. Create resource 0x15B, resize and reposition the
// two dialog controls from the native client rectangles and dialog base units,
// resize the parent by the recovered deltas, center it, refresh the two object
// fields, set the fixed control text and show the created dialog.
void __fastcall resize_help_dialog(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
