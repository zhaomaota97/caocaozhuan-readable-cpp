#pragma once

#include <cstdint>

namespace caocao::native {

using WindowFrameVoidEntry = void (__cdecl*)() noexcept;
using WindowFrameSurfaceEntry = void (__cdecl*)(std::int32_t) noexcept;
using WindowFrameConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using WindowFrameRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;

struct WindowFrameDependencies {
  WindowFrameSurfaceEntry select_surface;
  WindowFrameVoidEntry retain_frame;
  WindowFrameVoidEntry release_frame;
  WindowFrameConfigureEntry configure_surface;
  WindowFrameRectangleEntry draw_rectangle;
};

WindowFrameDependencies& window_frame_dependencies() noexcept;
void reset_window_frame_dependencies() noexcept;

// Native function 0x00473AE5. Draw the three nested decorated bands selected by
// the low mode byte, using the progress position for the zero-mode offset.
void __fastcall draw_window_tint_473ae5(
    void* object, void*, std::uint32_t mode) noexcept;

// Native function 0x00473BEF. Draw the single-pixel inset highlight around the
// object's stored span.
void __fastcall draw_window_edge_473bef(void* object, void*) noexcept;

// Native function 0x00473A5B. Redraw the progress thumb only when its stored
// position changes, then repaint the zero-mode tint band.
void __fastcall refresh_window_thumb_473a5b(
    void* object, void*, std::int32_t position) noexcept;

// Native function 0x00473A30. Clear the progress thumb and store a new span
// width only when the width differs from the native field at offset 0x10.
void __fastcall set_window_span_473a30(
    void* object, void*, std::int32_t width) noexcept;

// Native function 0x004736EC. Repaint the special bands, inset edge and zero
// band in the native order.
void __fastcall redraw_window_frame_4736ec(void* object, void*) noexcept;

}  // namespace caocao::native
