#pragma once

#include <cstdint>

namespace caocao::native {

using WindowDialogFillMemoryEntry = void* (__cdecl*)(
    void* destination, std::int32_t value, std::uintptr_t byte_count) noexcept;
using WindowDialogDrawBackgroundEntry = std::uint32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept;
using WindowDialogSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using WindowDialogStringLengthEntry = std::int32_t (__cdecl*)(
    const char* text) noexcept;
using WindowDialogTextExtentEntry = std::int32_t (__stdcall*)(
    void* device_context, const char* text, std::int32_t length,
    std::int32_t* size) noexcept;
using WindowDialogImageHolderEntry = void* (__fastcall*)(
    void* holder, void* unused_edx, std::uint32_t image_list,
    std::uint32_t image_index) noexcept;
using WindowDialogGlobalPredicateEntry = bool (__fastcall*)(
    const void* state) noexcept;
using WindowDialogDrawTextEntry = std::int32_t (__cdecl*)(
    void* device_context, const char* text, std::int32_t length,
    std::uint32_t format, std::uint32_t color,
    const std::int32_t* rectangle, void* draw_text_parameters,
    std::int32_t highlight) noexcept;
using WindowDialogReadGlobalEntry = std::uint32_t (__fastcall*)(
    const void* state) noexcept;
using WindowDialogCopyStringEntry = void* (__cdecl*)(
    char* destination, const char* source) noexcept;
using WindowDialogClientRectangleEntry = std::int32_t (__cdecl*)(
    void* window, std::int32_t* rectangle) noexcept;
using WindowDialogBaseUnitsEntry = std::uint32_t (__stdcall*)() noexcept;
using WindowDialogIsWindowEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using WindowDialogSetWindowPositionEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using WindowDialogGetSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using WindowDialogCreateBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using WindowDialogFillRectangleEntry = std::int32_t (__stdcall*)(
    void* device_context, const void* rectangle, void* brush) noexcept;
using WindowDialogDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using WindowDialogDrawImageEntry = void (__cdecl*)(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept;

struct WindowDialogContentDependencies {
  WindowDialogGetSystemColorEntry get_system_color;
  WindowDialogCreateBrushEntry create_solid_brush;
  WindowDialogFillRectangleEntry fill_rectangle;
  WindowDialogDeleteObjectEntry delete_object;
  WindowDialogDrawImageEntry draw_image;
  WindowDialogTextExtentEntry get_text_extent;
  WindowDialogGlobalPredicateEntry global_predicate;
  WindowDialogDrawTextEntry draw_text;
  WindowDialogFillMemoryEntry fill_memory;
  WindowDialogDrawBackgroundEntry draw_background;
  WindowDialogSendMessageEntry send_message;
  WindowDialogStringLengthEntry string_length;
  WindowDialogImageHolderEntry initialize_image_holder;
  WindowDialogIsWindowEntry is_window_enabled;
  WindowDialogReadGlobalEntry read_global;
  WindowDialogCopyStringEntry copy_string;
  WindowDialogClientRectangleEntry get_client_rectangle;
  WindowDialogBaseUnitsEntry get_dialog_base_units;
  WindowDialogIsWindowEntry is_window;
  WindowDialogSetWindowPositionEntry set_window_position;
};

WindowDialogContentDependencies&
window_dialog_content_dependencies() noexcept;
void reset_window_dialog_content_dependencies() noexcept;

// Native function 0x00472000. Render one owner-drawn list item when its type
// field is 0x65: paint/reset the item background, retrieve text and image
// metadata through the native list messages, center and draw the optional image,
// compute the native text rectangle and invoke the shared text renderer.
std::uint32_t __cdecl draw_window_list_item_472000(
    void* item, std::uint32_t color, std::int32_t mode,
    std::int32_t* point) noexcept;

// Native function 0x00471FDE. Supply the native default background color and
// discard the owner-draw result when forwarding to 0x00472000.
void __cdecl draw_window_list_item_default_471fde(
    void* item, std::int32_t mode, std::int32_t* point) noexcept;

// Native function 0x00472281. Recreate the two-column list header from the
// caller's string pair, report its rectangle to the parent, derive placement
// from GetDialogBaseUnits and position both child windows when valid.
void __cdecl layout_window_columns_472281(
    void* window, const char* const* texts,
    const void* const* child_windows) noexcept;

}  // namespace caocao::native
