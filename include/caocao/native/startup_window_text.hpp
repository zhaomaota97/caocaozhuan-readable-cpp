#pragma once

#include <cstdint>

namespace caocao::native {

using StartupWindowTextPredicateEntry = bool (__cdecl*)() noexcept;
using StartupWindowTextMetricEntry =
    std::uint32_t (__cdecl*)(const std::uint32_t* metric) noexcept;
using StartupWindowTextLengthEntry =
    std::uint32_t (__cdecl*)(const char* text) noexcept;
using StartupWindowTextSurfaceEntry =
    void (__cdecl*)(std::int32_t surface) noexcept;
using StartupWindowTextVoidEntry = void (__cdecl*)() noexcept;
using StartupWindowTextModeEntry =
    void (__cdecl*)(std::uint32_t mode) noexcept;
using StartupWindowTextPaletteLookupEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using StartupWindowTextPaletteEntry = void (__cdecl*)(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept;
using StartupWindowTextRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using StartupWindowTextConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StartupWindowTextByteEntry =
    void (__cdecl*)(std::uint8_t value) noexcept;
using StartupWindowTextMoveEntry = void (__cdecl*)(
    std::uint32_t x, std::uint32_t y) noexcept;
using StartupWindowTextDrawEntry = void (__cdecl*)(
    const void* surface, const std::uint8_t* text) noexcept;
using StartupWindowTextRefreshEntry = void (__fastcall*)(
    void* object, void*, std::int32_t selector) noexcept;

struct StartupWindowTextDependencies {
  StartupWindowTextPredicateEntry editor_mode_40b922;
  StartupWindowTextMetricEntry read_metric;
  StartupWindowTextLengthEntry string_length_47fc5a;
  StartupWindowTextSurfaceEntry select_surface_47cae3;
  StartupWindowTextVoidEntry retain_frame_41e5db;
  StartupWindowTextModeEntry set_surface_mode_47d1ca;
  StartupWindowTextPaletteLookupEntry lookup_palette_47fa40;
  StartupWindowTextPaletteEntry expand_palette_47d38d;
  StartupWindowTextRectangleEntry draw_rectangle_47dbc3;
  StartupWindowTextConfigureEntry configure_surface_47d1f1;
  StartupWindowTextByteEntry set_surface_state_40ed36;
  StartupWindowTextMoveEntry move_text_40ebd7;
  StartupWindowTextByteEntry set_color_40ec84;
  StartupWindowTextByteEntry set_tail_color_40ecbc;
  StartupWindowTextDrawEntry draw_text_40faa0;
  StartupWindowTextVoidEntry release_frame_41e5f6;
  StartupWindowTextRefreshEntry refresh_window_475fc7;
};

StartupWindowTextDependencies& startup_window_text_dependencies() noexcept;
void reset_startup_window_text_dependencies() noexcept;

// Native function 0x0047650F. Unless editor mode three is active, center the
// supplied text into the measured action window, paint and configure surface
// 0x12 through the fixed text object, then refresh window selector zero.
void __cdecl render_action_window_text_47650f(char* text) noexcept;

// Native function 0x00476612. The notice-window counterpart of 0x0047650F,
// using measured width 0x00486918, surface 0x13 and final selector one.
void __cdecl render_notice_window_text_476612(char* text) noexcept;

}  // namespace caocao::native
