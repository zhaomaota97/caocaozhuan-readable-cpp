#pragma once

#include <cstdint>

namespace caocao::native {

using CenteredTextMetricEntry = std::uint32_t (__cdecl*)() noexcept;
using CenteredTextSurfaceEntry =
    void (__cdecl*)(std::int32_t surface) noexcept;
using CenteredTextVoidEntry = void (__cdecl*)() noexcept;
using CenteredTextModeEntry =
    void (__cdecl*)(std::uint32_t mode) noexcept;
using CenteredTextLookupEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using CenteredTextPaletteEntry = void (__cdecl*)(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept;
using CenteredTextRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using CenteredTextConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using CenteredTextLengthEntry =
    std::uint32_t (__cdecl*)(const char* text) noexcept;
using CenteredTextSetEntry = void (__fastcall*)(
    void* text_layout, void* unused_edx, std::uint32_t value) noexcept;
using CenteredTextMoveEntry = void (__fastcall*)(
    void* text_layout, void* unused_edx, std::uint32_t x,
    std::uint32_t y) noexcept;
using CenteredTextDrawEntry = void (__cdecl*)(
    const void* text_layout, const std::uint8_t* text) noexcept;

struct CenteredFullscreenTextDependencies {
  CenteredTextMetricEntry read_width;
  CenteredTextMetricEntry read_height;
  CenteredTextSurfaceEntry select_surface_47cae3;
  CenteredTextVoidEntry retain_frame_41e5db;
  CenteredTextModeEntry set_surface_mode_47d1ca;
  CenteredTextLookupEntry lookup_palette_47fa40;
  CenteredTextPaletteEntry expand_palette_47d38d;
  CenteredTextRectangleEntry draw_rectangle_47dbc3;
  CenteredTextConfigureEntry configure_surface_47d1f1;
  CenteredTextLengthEntry string_length_47fc5a;
  CenteredTextSetEntry set_surface_state_40ed36;
  CenteredTextMoveEntry move_text_40ebd7;
  CenteredTextSetEntry set_color_40ec84;
  CenteredTextSetEntry set_tail_color_40ecbc;
  CenteredTextDrawEntry draw_text_40faa0;
  CenteredTextVoidEntry release_frame_41e5f6;
};

CenteredFullscreenTextDependencies&
centered_fullscreen_text_dependencies() noexcept;
void reset_centered_fullscreen_text_dependencies() noexcept;

// Native function 0x0047622D. Center the supplied text at vertical coordinate
// one, paint the full measured client surface, then restore surface selector
// zero. The text offset preserves the native signed width arithmetic and
// unsigned logical half-length subtraction.
void __cdecl render_centered_fullscreen_text_47622d(char* text) noexcept;

// Native function 0x00449EA4. Retain one outer render frame around the fixed
// 0x004B0758 notice text, invoke 0x0047622D, then release the outer frame.
// The original thiscall receiver is accepted but does not affect behaviour.
void __fastcall render_fixed_centered_fullscreen_text_449ea4(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
