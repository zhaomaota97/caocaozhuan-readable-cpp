#pragma once

#include <cstdint>

namespace caocao::native {

using TitleDialogNoArgEntry = void(__cdecl*)() noexcept;
using TitleDialogStringLengthEntry =
    std::uint32_t(__cdecl*)(const char* text) noexcept;
using TitleDialogPredicateEntry = bool(__cdecl*)() noexcept;
using TitleDialogCursorEntry = void(__cdecl*)(std::int32_t mode) noexcept;
using TitleDialogWindowEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height,
    std::uint32_t style) noexcept;
using TitleDialogBackgroundEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept;
using TitleDialogLookupEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using TitleDialogCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using TitleDialogListInitializeEntry = void*(__fastcall*)(
    void* object, void*, const char* const* strings,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint32_t maximum_rows) noexcept;
using TitleDialogSixFieldsEntry = void*(__cdecl*)(
    void* object, std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
using TitleDialogThumbEntry = void(__fastcall*)(
    void* object, void*, std::int32_t position) noexcept;
using TitleDialogRowsDrawEntry = void(__fastcall*)(
    void* list, void*, std::int32_t x, std::int32_t y,
    std::uint32_t row_step, std::uint8_t fixed_origin) noexcept;
using TitleDialogRowsProcessEntry = std::uint8_t(__fastcall*)(
    void* list, void*) noexcept;
using TitleDialogRowsStateEntry = std::uint32_t(__fastcall*)(
    void* list, void*) noexcept;
using TitleDialogObjectEntry = void(__fastcall*)(void* object, void*) noexcept;
using TitleDialogCursorShowEntry = void(__fastcall*)(void* tracker) noexcept;
using TitleDialogSurfaceStateEntry = void(__cdecl*)(std::uint8_t value) noexcept;
using TitleDialogSurfaceEntry = void(__cdecl*)(std::int32_t surface) noexcept;
using TitleDialogConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using TitleDialogMoveTextEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using TitleDialogFormattedTextEntry = void(__cdecl*)(
    void* surface, std::uint32_t format, const char* text) noexcept;
using TitleDialogOverlayEntry = std::uint8_t*(__fastcall*)(
    void* object, void*) noexcept;
using TitleDialogBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using TitleDialogFillEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode,
    std::uint32_t color) noexcept;
using TitleDialogPollEntry = void(__fastcall*)(void* tracker, void*) noexcept;
using TitleDialogInteractionEntry = std::uint32_t(__fastcall*)(
    void* tracker, void*) noexcept;
using TitleDialogFieldEntry = std::uint32_t(__cdecl*)(
    const void* tracker) noexcept;
using TitleDialogScrollbarEntry = std::uint32_t(__fastcall*)(
    void* object, void*) noexcept;

struct TitleStringDialogDependencies {
  TitleDialogNoArgEntry drain_input;
  TitleDialogStringLengthEntry string_length;
  TitleDialogPredicateEntry editor_mode;
  TitleDialogCursorEntry update_cursor_write_state_stream;
  TitleDialogWindowEntry draw_window;
  TitleDialogBackgroundEntry draw_background;
  TitleDialogLookupEntry lookup_resource;
  TitleDialogCaptureEntry capture_bitmap;
  TitleDialogListInitializeEntry initialize_list_title_string_dialog_dependencies;
  TitleDialogSixFieldsEntry initialize_six_fields_title_string_dialog_dependencies;
  TitleDialogThumbEntry refresh_thumb;
  TitleDialogObjectEntry redraw_frame;
  TitleDialogRowsDrawEntry draw_rows;
  TitleDialogRowsProcessEntry process_rows;
  TitleDialogRowsStateEntry has_row_state;
  TitleDialogNoArgEntry wait_for_interaction_end;
  TitleDialogObjectEntry pop_window;
  TitleDialogObjectEntry destroy_scrollbar;
  TitleDialogObjectEntry destroy_list;
  TitleDialogCursorShowEntry show_cursor;
  TitleDialogSurfaceStateEntry set_surface_state;
  TitleDialogSurfaceStateEntry set_color;
  TitleDialogSurfaceStateEntry set_tail_color;
  TitleDialogSurfaceEntry select_surface;
  TitleDialogConfigureEntry configure_surface_render_title_list_row;
  TitleDialogMoveTextEntry move_text;
  TitleDialogFormattedTextEntry draw_formatted_text;
  TitleDialogNoArgEntry retain_frame;
  TitleDialogNoArgEntry release_frame;
  TitleDialogOverlayEntry overlay_process_title_row_interaction;
  TitleDialogBitmapEntry draw_bitmap_draw_map_viewport_border;
  TitleDialogFillEntry fill_rectangle;
  TitleDialogPollEntry poll_cursor;
  TitleDialogInteractionEntry interaction_code_run_title_string_dialog;
  TitleDialogFieldEntry cursor_x;
  TitleDialogFieldEntry cursor_y;
  TitleDialogScrollbarEntry update_scrollbar;
  TitleDialogNoArgEntry pump_message;
};

TitleStringDialogDependencies& title_string_dialog_dependencies() noexcept;
void reset_title_string_dialog_dependencies() noexcept;

// Native function 0x0042E4B9. Lay out and run the fixed twelve-row title
// selection dialog, including its optional scrollbar and hover feedback.
// The return byte is the selected absolute row on success and 0xFF on cancel.
std::uint8_t __cdecl run_title_string_dialog(
    std::uint32_t x, std::uint32_t y, const char* const* strings,
    std::uint32_t initial_max_rows, std::uint32_t flags,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint8_t* selected) noexcept;

}  // namespace caocao::native
