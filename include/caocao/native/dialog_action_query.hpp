#pragma once

#include <array>
#include <cstdint>

namespace caocao::native {

struct TextLayoutCursor;

using DialogActionQueryReadEntry = std::uint32_t (__fastcall*)(
    const void*, void*) noexcept;
using DialogActionQueryVoidEntry = void (__cdecl*)() noexcept;
using DialogActionQuerySetTextEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using DialogActionQueryDrawWindowEntry = void (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t, std::uint32_t,
    std::uint32_t, std::uint32_t) noexcept;
using DialogActionQuerySurfaceEntry = void (__cdecl*)(
    std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using DialogActionQueryContainerEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using DialogActionQueryRecordWidthEntry = std::int32_t (__fastcall*)(
    const void*, void*) noexcept;
using DialogActionQueryDecodeEntry = std::uint32_t (__fastcall*)(
    void*, void*, std::int32_t, std::uint8_t*) noexcept;
using DialogActionQueryBitmapEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    std::uint8_t*) noexcept;
using DialogActionQueryDrawBitmapEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t, std::int32_t,
    const std::uint8_t*) noexcept;
using DialogActionQueryBlendEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, const std::uint8_t*,
    const std::uint8_t*, std::uint8_t*, std::uint8_t, std::int32_t,
    const std::uint8_t*, std::uint8_t) noexcept;
using DialogActionQueryFillEntry = void (__cdecl*)(
    std::int32_t, std::int32_t, std::int32_t, std::int32_t,
    std::int32_t, std::uint32_t) noexcept;
using DialogActionQueryRenderTextEntry = std::int32_t (__cdecl*)(
    std::uint32_t, std::int32_t, const std::uint8_t*,
    std::int32_t) noexcept;
using DialogActionQueryClearEntry = void* (__cdecl*)(
    void*, std::int32_t, std::uint32_t) noexcept;
using DialogActionQueryValueEntry = std::uint32_t (__cdecl*)() noexcept;
using DialogActionQueryPumpEntry = void (__cdecl*)() noexcept;
using DialogActionQueryShowCursorEntry = void (__fastcall*)(void*) noexcept;
using DialogActionQueryDeadlineEntry = void (__fastcall*)(
    void*, void*, std::uint32_t) noexcept;
using DialogActionQueryTransformEntry = void (__cdecl*)(
    std::uint8_t*, std::uint32_t, std::uint32_t,
    std::uint32_t) noexcept;
using DialogActionQueryTopLayerEntry = std::uint32_t (__fastcall*)(
    void*, void*) noexcept;

struct DialogActionQueryDependencies {
  DialogActionQueryReadEntry map_height;
  DialogActionQueryReadEntry map_width;
  DialogActionQueryVoidEntry drain_messages;
  DialogActionQuerySetTextEntry set_text_state;
  DialogActionQuerySetTextEntry set_text_tail;
  DialogActionQueryVoidEntry retain_frame;
  DialogActionQueryDrawWindowEntry draw_window;
  DialogActionQueryVoidEntry release_frame;
  DialogActionQuerySurfaceEntry configure_surface;
  DialogActionQueryContainerEntry container;
  DialogActionQueryRecordWidthEntry record_width;
  DialogActionQueryDecodeEntry decode;
  DialogActionQueryBitmapEntry capture;
  DialogActionQueryBlendEntry blend;
  DialogActionQueryDrawBitmapEntry draw;
  DialogActionQueryFillEntry fill;
  DialogActionQuerySetTextEntry set_text_color;
  DialogActionQueryRenderTextEntry render_text;
  DialogActionQueryClearEntry clear;
  DialogActionQueryVoidEntry send_mouse_move;
  DialogActionQueryShowCursorEntry show_cursor;
  DialogActionQueryPumpEntry pump;
  DialogActionQueryReadEntry cursor_x;
  DialogActionQueryReadEntry cursor_y;
  DialogActionQueryValueEntry read_interaction;
  DialogActionQueryTransformEntry transform;
  DialogActionQueryDeadlineEntry set_deadline;
  DialogActionQueryVoidEntry wait;
  DialogActionQueryTopLayerEntry draw_top_layer;
};

DialogActionQueryDependencies& dialog_action_query_dependencies() noexcept;
void reset_dialog_action_query_dependencies() noexcept;

// Native 0x0042DE12. Present a modal list of at most three action-query
// lines, animate the selected line through the recovered 0x40-by-0x50 portrait
// frames, and return the selected line in the low byte.
std::uint32_t __cdecl query_dialog_action(
    const std::uint16_t* text, std::int32_t action_index) noexcept;

// Pure hit testing used by the modal loop. The native code compares the
// captured backing-store x range first and then each 0x12-pixel-high row.
std::uint8_t dialog_action_query_hit_test(
    std::uint32_t cursor_x, std::uint32_t cursor_y,
    std::uint32_t panel_x,
    const std::array<std::uint32_t, 3>& row_y,
    std::uint32_t row_count) noexcept;

std::int32_t dialog_action_query_text_column(
    std::uint32_t center_x) noexcept;
std::uint32_t dialog_action_query_row_y(
    std::uint32_t window_y, std::int32_t row_offset) noexcept;

}  // namespace caocao::native
