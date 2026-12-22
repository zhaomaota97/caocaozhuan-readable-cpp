#pragma once

#include <cstdint>

namespace caocao::native {

using TurnRatioSurfaceEntry = void(__cdecl*)(std::uint32_t surface) noexcept;
using TurnRatioVoidEntry = void(__cdecl*)() noexcept;
using TurnRatioLookupEntry = std::uint32_t(__cdecl*)(
    void* container, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using TurnRatioPaletteEntry = void(__cdecl*)(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept;
using TurnRatioRectangleEntry = void(__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using TurnRatioConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using TurnRatioTextSetterEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t value) noexcept;
using TurnRatioTextMoveEntry = void(__fastcall*)(
    void* surface, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using TurnRatioFormattedTextEntry = void(__cdecl*)(
    const void* ignored, const std::uint8_t* format, ...) noexcept;

struct TurnRatioBarDependencies {
  TurnRatioSurfaceEntry select_surface;
  TurnRatioVoidEntry retain_frame;
  TurnRatioSurfaceEntry set_surface_mode;
  TurnRatioLookupEntry resolve_palette;
  TurnRatioPaletteEntry expand_palette;
  TurnRatioRectangleEntry draw_rectangle;
  TurnRatioConfigureEntry configure_text_surface;
  TurnRatioTextSetterEntry set_text_state;
  TurnRatioTextMoveEntry move_text;
  TurnRatioTextSetterEntry set_text_color;
  TurnRatioTextSetterEntry set_text_tail_color;
  TurnRatioFormattedTextEntry draw_formatted_text;
  TurnRatioVoidEntry release_frame;
};

TurnRatioBarDependencies& turn_ratio_bar_dependencies() noexcept;
void reset_turn_ratio_bar_dependencies() noexcept;

// Format the two low bytes, compute their 0x80-pixel ratio with Win32 MulDiv,
// draw the full and proportional palette rectangles, and render the formatted
// turn label on the fixed text object. Rendering always ends by selecting
// surface zero, including when the ratio is negative.
void __cdecl render_turn_ratio_bar(
    std::uint32_t first, std::uint32_t second) noexcept;

}  // namespace caocao::native
