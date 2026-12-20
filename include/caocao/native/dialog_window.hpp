#pragma once

#include <cstdint>

namespace caocao::native {

using DialogWindowVoidEntry = void (__cdecl*)() noexcept;
using DialogWindowIndexEntry = void (__cdecl*)(std::uint32_t) noexcept;
using DialogWindowSignedIndexEntry = void (__cdecl*)(std::int32_t) noexcept;
using DialogWindowSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using DialogWindowSubtractEntry = std::uint32_t (__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using DialogWindowContainerEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using DialogWindowBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using DialogWindowLineEntry = void (__cdecl*)(
    std::int32_t x1, std::int32_t y1, std::int32_t x2,
    std::int32_t y2, std::uint32_t pattern_bits) noexcept;

struct DialogWindowDependencies {
  DialogWindowSubtractEntry subtract;
  DialogWindowContainerEntry container;
  DialogWindowBitmapEntry prepare_bitmap;
  DialogWindowBitmapEntry draw_bitmap;
  DialogWindowVoidEntry retain_frame;
  DialogWindowVoidEntry release_frame;
  DialogWindowSignedIndexEntry select_surface;
  DialogWindowIndexEntry set_surface_mode;
  DialogWindowSurfaceEntry configure_surface;
  DialogWindowLineEntry draw_line;
};

DialogWindowDependencies& dialog_window_dependencies() noexcept;
void reset_dialog_window_dependencies() noexcept;

// Native function 0x0047349C. Record a padded dialog-layer descriptor, sum
// all layer areas, advance the six-slot count and emit the prepared bitmap.
void __fastcall prepare_dialog_window_47349c(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height) noexcept;

// Native function 0x00473202. Lay out 0x30-by-0x30 background tiles, select
// the mode-specific border path and restore the renderer frame state.
void __fastcall draw_dialog_window_background_473202(
    void* object, void*, std::uint32_t x, std::uint32_t y,
    std::uint32_t width, std::uint32_t height, std::uint32_t style,
    std::uint32_t mode) noexcept;

// Native function 0x00473623. Pop the current dialog layer and draw its stored
// geometry against the area of the remaining lower layers.
void __fastcall draw_dialog_window_top_layer_473623(
    void* object, void*) noexcept;

}  // namespace caocao::native
