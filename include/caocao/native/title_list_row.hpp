#pragma once

#include <cstdint>

namespace caocao::native {

#pragma pack(push, 1)
struct TitleListRowRecord {
  std::uint32_t x;
  std::uint32_t y;
  std::uint32_t width;
  std::uint32_t height;
  std::uint32_t text;
  std::uint8_t action;
  std::uint8_t flags;
  std::uint8_t state;
  std::uint8_t reserved;
};
#pragma pack(pop)

static_assert(sizeof(TitleListRowRecord) == 0x18);

using TitleRowStringLengthEntry =
    std::uint32_t(__cdecl*)(const char* text) noexcept;
using TitleRowSurfaceByteEntry = void(__cdecl*)(std::uint8_t value) noexcept;
using TitleRowSelectSurfaceEntry = void(__cdecl*)(std::int32_t surface) noexcept;
using TitleRowFrameEntry = void(__cdecl*)() noexcept;
using TitleRowConfigureSurfaceEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using TitleRowRectangleEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using TitleRowMoveTextEntry = void(__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using TitleRowFormattedTextEntry = void(__cdecl*)(
    const void* ignored, std::uint32_t format, const char* text) noexcept;

struct TitleListRowRenderDependencies {
  TitleRowStringLengthEntry string_length;
  TitleRowSurfaceByteEntry set_surface_state;
  TitleRowSurfaceByteEntry set_color;
  TitleRowSurfaceByteEntry set_tail_color;
  TitleRowSelectSurfaceEntry select_surface;
  TitleRowFrameEntry retain_frame;
  TitleRowConfigureSurfaceEntry configure_surface_render_title_list_row;
  TitleRowRectangleEntry draw_rectangle;
  TitleRowMoveTextEntry move_text;
  TitleRowFormattedTextEntry draw_formatted_text;
  TitleRowFrameEntry release_frame;
};

using TitleRowInitializeEntry = void(__cdecl*)(
    void* row, std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t text, std::uint8_t action,
    std::uint8_t flags) noexcept;
using TitleRowRenderEntry = void(__fastcall*)(void* row, void*) noexcept;
using TitleRowInteractionEntry = std::uint8_t(__fastcall*)(
    void* row, void*) noexcept;
using TitleRowStateEntry = std::uint8_t(__fastcall*)(
    const void* row, void*) noexcept;

struct TitleListRowSequenceDependencies {
  TitleRowFrameEntry retain_frame;
  TitleRowInitializeEntry initialize_row;
  TitleRowRenderEntry render_row;
  TitleRowFrameEntry release_frame;
};

struct TitleListRowInteractionDependencies {
  TitleRowInteractionEntry interact_row;
};

struct TitleListRowStateDependencies {
  TitleRowStateEntry row_state;
};

using TitleRowPollEntry = void(__fastcall*)(void* tracker, void*) noexcept;
using TitleRowInteractionCodeEntry = std::uint32_t(__fastcall*)(
    void* tracker, void*) noexcept;
using TitleRowCursorFieldEntry = std::uint32_t(__cdecl*)(
    const void* tracker) noexcept;
using TitleRowCursorShowEntry = void(__fastcall*)(void* tracker) noexcept;
using TitleRowSoundEntry = void(__cdecl*)(
    std::int32_t sound, std::int32_t restart) noexcept;
using TitleRowOverlayEntry = std::uint8_t*(__cdecl*)() noexcept;
using TitleRowCaptureEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using TitleRowBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using TitleRowWaitEntry = void(__cdecl*)() noexcept;
using TitleRowDelayEntry = void(__cdecl*)(std::int32_t amount) noexcept;

struct TitleListRowPointerDependencies {
  TitleRowPollEntry poll_cursor;
  TitleRowInteractionCodeEntry interaction_code_run_title_string_dialog;
  TitleRowCursorFieldEntry cursor_x;
  TitleRowCursorFieldEntry cursor_y;
  TitleRowCursorShowEntry show_cursor;
  TitleRowSoundEntry play_sound;
  TitleRowFrameEntry retain_frame;
  TitleRowOverlayEntry overlay_process_title_row_interaction;
  TitleRowCaptureEntry capture_rectangle;
  TitleRowConfigureSurfaceEntry configure_surface_render_title_list_row;
  TitleRowRectangleEntry draw_rectangle;
  TitleRowBitmapEntry draw_bitmap_draw_map_viewport_border;
  TitleRowWaitEntry wait_for_interaction_end;
  TitleRowDelayEntry start_delay;
  TitleRowWaitEntry wait_for_delay;
  TitleRowRenderEntry render_row;
  TitleRowFrameEntry release_frame;
};

TitleListRowRenderDependencies& title_list_row_render_dependencies() noexcept;
void reset_title_list_row_render_dependencies() noexcept;
TitleListRowSequenceDependencies&
title_list_row_sequence_dependencies() noexcept;
void reset_title_list_row_sequence_dependencies() noexcept;
TitleListRowInteractionDependencies&
title_list_row_interaction_dependencies() noexcept;
void reset_title_list_row_interaction_dependencies() noexcept;
TitleListRowStateDependencies&
title_list_row_state_dependencies() noexcept;
void reset_title_list_row_state_dependencies() noexcept;
TitleListRowPointerDependencies&
title_list_row_pointer_dependencies() noexcept;
void reset_title_list_row_pointer_dependencies() noexcept;

// Native function 0x00473C61. Configure and draw one title-list row, then
// center and render its text when the row's low flag bits are 0 or 1.
void __fastcall render_title_list_row(void* row, void*) noexcept;

// Native function 0x004740E5. Initialize and render every row in the title
// list, using either a fixed row origin or a caller-supplied stride.
void __fastcall draw_title_list_rows(
    void* list, void*, std::int32_t x, std::int32_t y,
    std::uint32_t row_step, std::uint8_t fixed_origin) noexcept;

// Native function 0x004741DF. Pass rows to the interaction handler until one
// returns a value other than 0xFF.
std::uint8_t __fastcall process_title_list_rows(
    void* list, void*) noexcept;

// Native function 0x00474237. Return one when any row has non-zero state byte
// 0x16, otherwise zero.
std::uint32_t __fastcall title_list_has_row_state(
    void* list, void*) noexcept;

// Native function 0x00473E33. Handle hover and press feedback for one title
// row, preserving the captured background, delay and leave-state transition.
std::uint8_t __fastcall process_title_row_interaction(
    void* row, void*) noexcept;

}  // namespace caocao::native
