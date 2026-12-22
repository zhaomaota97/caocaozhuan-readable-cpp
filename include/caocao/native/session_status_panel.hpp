#pragma once

#include <cstdint>

namespace caocao::native {

using SessionStatusSelectSurfaceEntry = void (__cdecl*)(std::int32_t) noexcept;
using SessionStatusFrameEntry = void (__cdecl*)() noexcept;
using SessionStatusBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using SessionStatusCaptureEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using SessionStatusResolveBitmapEntry = std::uint32_t (__fastcall*)(
    void* holder, void*, std::uint32_t offset, std::uint32_t first,
    std::uint32_t count) noexcept;
using SessionStatusAllocateEntry = std::uint32_t (__cdecl*)(std::uint32_t) noexcept;
using SessionStatusSwapEntry = std::uint32_t (__cdecl*)(std::uint32_t) noexcept;
using SessionStatusFreeEntry = void (__cdecl*)(std::uint32_t) noexcept;
using SessionStatusConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color, std::uint32_t tail_color) noexcept;
using SessionStatusTextByteEntry = void (__cdecl*)(std::uint32_t) noexcept;
using SessionStatusMoveTextEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using SessionStatusDrawTextEntry = void (__cdecl*)(
    const void* ignored, const char* text) noexcept;
using SessionStatusActiveOrderEntry = std::uint32_t (__cdecl*)() noexcept;

struct SessionStatusRectangle {
  std::int32_t x;
  std::int32_t y;
};

struct SessionStatusPanelDependencies {
  SessionStatusSelectSurfaceEntry select_surface;
  SessionStatusFrameEntry begin_render;
  SessionStatusFrameEntry end_render;
  SessionStatusResolveBitmapEntry resolve_bitmap;
  SessionStatusBitmapEntry draw_bitmap;
  SessionStatusCaptureEntry capture_bitmap;
  SessionStatusSwapEntry swap_heap_retry;
  SessionStatusAllocateEntry allocate;
  SessionStatusFreeEntry free;
  SessionStatusConfigureSurfaceEntry configure_primary_surface;
  SessionStatusTextByteEntry set_text_surface_state;
  SessionStatusTextByteEntry set_text_shadow_enabled;
  SessionStatusTextByteEntry set_text_color;
  SessionStatusTextByteEntry set_text_tail_color;
  SessionStatusMoveTextEntry move_text;
  SessionStatusDrawTextEntry draw_text;
  const SessionStatusRectangle* rectangles;
  const char* title_format;
  const char* status_caption;
  const char* status_suffix;
  const char* const* detail_labels;
  const std::uint32_t* detail_indices;
  SessionStatusActiveOrderEntry active_order_mode;
};

SessionStatusPanelDependencies& session_status_panel_dependencies() noexcept;
void reset_session_status_panel_dependencies() noexcept;

// Allocate two native 0x580-byte row buffers, capture the row and a +2/+4
// shifted copy, draw the copy as a shadow, render the text, then restore the
// row and draw the shifted copy when redraw is nonzero.
void __fastcall draw_session_status_row(
    void* unused_ecx, std::uint32_t region, const char* text,
    std::uint8_t text_color, std::uint32_t redraw) noexcept;

// Surface 7 and one render-frame transaction surround the fixed 90x42 panel,
// four formatted detail captions and the two active-order rows.
void __fastcall paint_session_status_panel(void* object) noexcept;

}  // namespace caocao::native
