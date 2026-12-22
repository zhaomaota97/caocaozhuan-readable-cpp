#pragma once

#include <caocao/native/character_glyph.hpp>

#include <cstdint>

namespace caocao::native {

struct ActionDialogPaintPoint {
  std::int32_t x;
  std::int32_t y;
};

struct ActionDialogPaintSize {
  std::int32_t width;
  std::int32_t height;
};

struct ActionDialogDrawItem {
  std::uint32_t control_type;
  std::uint32_t control_id;
  std::uint32_t item_id;
  std::uint32_t item_action;
  std::uint32_t item_state;
  void* item_window;
  void* device_context;
  NativeTextRectangle rectangle;
};

using ActionDialogPaintInitializeEntry = void*(__fastcall*)(
    void* resource, void* unused_edx, std::uint32_t width,
    std::uint32_t height) noexcept;
using ActionDialogPaintGlobalModeEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionDialogPaintExitEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionDialogPaintGetItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t control) noexcept;
using ActionDialogPaintMessageEntry = std::int32_t(__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uintptr_t lparam) noexcept;
using ActionDialogPaintCursorEntry = std::int32_t(__stdcall*)(
    ActionDialogPaintPoint* point) noexcept;
using ActionDialogPaintContainsEntry = std::int32_t(__stdcall*)(
    const NativeTextRectangle* rectangle, std::int32_t x,
    std::int32_t y) noexcept;
using ActionDialogPaintEnabledEntry = std::int32_t(__stdcall*)(
    void* window) noexcept;
using ActionDialogPaintPaletteEntry = void(__cdecl*)(
    void* palette, void* device_context, std::int32_t foreground) noexcept;
using ActionDialogPaintRegionEntry = void*(__stdcall*)(
    const NativeTextRectangle* rectangle) noexcept;
using ActionDialogPaintSelectClipEntry = std::int32_t(__stdcall*)(
    void* device_context, void* region) noexcept;
using ActionDialogPaintTiledEntry = std::uint32_t(__cdecl*)(
    void* resource, void* device_context, std::uint32_t color,
    const std::int32_t* rectangle, const std::int32_t* point,
    std::int32_t mode) noexcept;
using ActionDialogPaintBrushEntry = void*(__stdcall*)(
    std::uint32_t color) noexcept;
using ActionDialogPaintFillEntry = std::int32_t(__stdcall*)(
    void* device_context, const NativeTextRectangle* rectangle,
    void* brush) noexcept;
using ActionDialogPaintDeleteEntry = std::int32_t(__stdcall*)(
    void* object) noexcept;
using ActionDialogPaintExtentEntry = std::int32_t(__stdcall*)(
    void* device_context, const char* text, std::int32_t count,
    ActionDialogPaintSize* size) noexcept;
using ActionDialogPaintLengthEntry = std::uint32_t(__cdecl*)(
    const char* text) noexcept;
using ActionDialogPaintRecordTextEntry = void*(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionDialogPaintTextEntry = void(__cdecl*)(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t flags,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept;
using ActionDialogPaintRecordByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionDialogPaintThresholdEntry = std::uint32_t(__cdecl*)(
    std::uint32_t class_index, std::uint32_t value) noexcept;
using ActionDialogPaintClassTextEntry = const char*(__cdecl*)(
    std::uint32_t class_index) noexcept;
using ActionDialogPaintPenEntry = void*(__stdcall*)(
    std::int32_t style, std::int32_t width,
    std::uint32_t color) noexcept;
using ActionDialogPaintSelectObjectEntry = void*(__stdcall*)(
    void* device_context, void* object) noexcept;
using ActionDialogPaintMoveEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    ActionDialogPaintPoint* previous) noexcept;
using ActionDialogPaintLineEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y) noexcept;

struct ActionDialogPaintDependencies {
  ActionDialogPaintInitializeEntry initialize_resource;
  ActionDialogPaintGlobalModeEntry global_mode_is_one;
  ActionDialogPaintExitEntry register_exit;
  ActionDialogPaintGetItemEntry get_dialog_item;
  ActionDialogPaintMessageEntry send_message;
  ActionDialogPaintCursorEntry get_cursor_position;
  ActionDialogPaintContainsEntry point_in_rectangle;
  ActionDialogPaintEnabledEntry is_window_enabled;
  ActionDialogPaintPaletteEntry select_palette;
  ActionDialogPaintRegionEntry create_rectangle_region;
  ActionDialogPaintSelectClipEntry select_clip_region;
  ActionDialogPaintTiledEntry draw_tiled_background;
  ActionDialogPaintBrushEntry create_solid_brush;
  ActionDialogPaintFillEntry fill_rectangle;
  ActionDialogPaintDeleteEntry delete_object;
  ActionDialogPaintExtentEntry get_text_extent;
  ActionDialogPaintLengthEntry string_length;
  ActionDialogPaintRecordTextEntry extract_record_text;
  ActionDialogPaintTextEntry draw_text;
  ActionDialogPaintRecordByteEntry record_class;
  ActionDialogPaintRecordByteEntry record_condition;
  ActionDialogPaintThresholdEntry class_threshold;
  ActionDialogPaintClassTextEntry class_text;
  ActionDialogPaintPenEntry create_pen;
  ActionDialogPaintSelectObjectEntry select_object;
  ActionDialogPaintMoveEntry move_to;
  ActionDialogPaintLineEntry line_to;
};

ActionDialogPaintDependencies& action_dialog_paint_dependencies() noexcept;
void reset_action_dialog_paint_dependencies() noexcept;
std::uint8_t action_dialog_paint_initialization_flags() noexcept;
void set_action_dialog_paint_initialization_flags(std::uint8_t flags) noexcept;
void* action_dialog_paint_normal_resource() noexcept;
void* action_dialog_paint_selected_resource() noexcept;

// Native function 0x0046A1A3. Draw one owner-draw action list item, including
// cursor-owned hover selection, disabled colors, tiled background fallback,
// the record label and condition separator, and the class image text.
std::uint32_t __fastcall paint_action_dialog_item_default_paint(
    void* receiver, void* unused_edx, void* draw_item) noexcept;

}  // namespace caocao::native
