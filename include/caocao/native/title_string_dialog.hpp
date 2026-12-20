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
  TitleDialogNoArgEntry drain_input_42c557;
  TitleDialogStringLengthEntry string_length_47fc5a;
  TitleDialogPredicateEntry editor_mode_40b922;
  TitleDialogCursorEntry update_cursor_42b81b;
  TitleDialogWindowEntry draw_window_4735bb;
  TitleDialogBackgroundEntry draw_background_473202;
  TitleDialogLookupEntry lookup_resource_47fa40;
  TitleDialogCaptureEntry capture_bitmap_47e251;
  TitleDialogListInitializeEntry initialize_list_42f890;
  TitleDialogSixFieldsEntry initialize_six_fields_42f810;
  TitleDialogThumbEntry refresh_thumb_473a5b;
  TitleDialogObjectEntry redraw_frame_4736ec;
  TitleDialogRowsDrawEntry draw_rows_4740e5;
  TitleDialogRowsProcessEntry process_rows_4741df;
  TitleDialogRowsStateEntry has_row_state_474237;
  TitleDialogNoArgEntry wait_for_interaction_end_42c600;
  TitleDialogObjectEntry pop_window_473623;
  TitleDialogObjectEntry destroy_scrollbar_42b510;
  TitleDialogObjectEntry destroy_list_42fa20;
  TitleDialogCursorShowEntry show_cursor_426066;
  TitleDialogSurfaceStateEntry set_surface_state_40ed36;
  TitleDialogSurfaceStateEntry set_color_40ec84;
  TitleDialogSurfaceStateEntry set_tail_color_40ecbc;
  TitleDialogSurfaceEntry select_surface_47cae3;
  TitleDialogConfigureEntry configure_surface_47d1f1;
  TitleDialogMoveTextEntry move_text_40ebd7;
  TitleDialogFormattedTextEntry draw_formatted_text_40faa0;
  TitleDialogNoArgEntry retain_frame_41e5db;
  TitleDialogNoArgEntry release_frame_41e5f6;
  TitleDialogOverlayEntry overlay_40e090;
  TitleDialogBitmapEntry draw_bitmap_47e09b;
  TitleDialogFillEntry fill_rectangle_41e6a3;
  TitleDialogPollEntry poll_cursor_425bc2;
  TitleDialogInteractionEntry interaction_code_425c0d;
  TitleDialogFieldEntry cursor_x_425c26;
  TitleDialogFieldEntry cursor_y_425c37;
  TitleDialogScrollbarEntry update_scrollbar_47371d;
  TitleDialogNoArgEntry pump_message_47eac4;
};

TitleStringDialogDependencies& title_string_dialog_dependencies() noexcept;
void reset_title_string_dialog_dependencies() noexcept;

// Native function 0x0042E4B9. Lay out and run the fixed twelve-row title
// selection dialog, including its optional scrollbar and hover feedback.
// The return byte is the selected absolute row on success and 0xFF on cancel.
std::uint8_t __cdecl run_title_string_dialog_42e4b9(
    std::uint32_t x, std::uint32_t y, const char* const* strings,
    std::uint32_t initial_max_rows, std::uint32_t flags,
    const std::uint8_t* fixed_data, std::uint32_t minimum_width,
    std::uint8_t* selected) noexcept;

}  // namespace caocao::native
