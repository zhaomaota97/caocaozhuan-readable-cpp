#pragma once

#include <cstdint>

namespace caocao::native {

using StartupProgressPredicateEntry = bool (__cdecl*)() noexcept;
using StartupProgressSurfaceEntry =
    void (__cdecl*)(std::int32_t surface) noexcept;
using StartupProgressVoidEntry = void (__cdecl*)() noexcept;
using StartupProgressModeEntry =
    void (__cdecl*)(std::uint32_t mode) noexcept;
using StartupProgressPaletteLookupEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t offset, std::uint32_t first_index,
    std::uint32_t count) noexcept;
using StartupProgressPaletteEntry = void (__cdecl*)(
    std::uint32_t first, std::int32_t count,
    const std::uint8_t* source) noexcept;
using StartupProgressRectangleEntry = void (__cdecl*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom, std::int32_t mode) noexcept;
using StartupProgressConfigureEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StartupProgressRefreshEntry = void (__fastcall*)(
    void* object, void*, std::int32_t selector) noexcept;

struct StartupProgressBarDependencies {
  StartupProgressPredicateEntry editor_mode_40b922;
  StartupProgressSurfaceEntry select_surface_47cae3;
  StartupProgressVoidEntry retain_frame_41e5db;
  StartupProgressModeEntry set_surface_mode_47d1ca;
  StartupProgressConfigureEntry configure_surface_47d1f1;
  StartupProgressPaletteLookupEntry lookup_palette_47fa40;
  StartupProgressPaletteEntry expand_palette_47d38d;
  StartupProgressRectangleEntry draw_rectangle_47dbc3;
  StartupProgressVoidEntry release_frame_41e5f6;
  StartupProgressRefreshEntry refresh_window_475fc7;
};

StartupProgressBarDependencies& startup_progress_bar_dependencies() noexcept;
void reset_startup_progress_bar_dependencies() noexcept;

// Native function 0x00476715. Render the two-segment alignment/progress bar
// from the low input byte, including its 0x10 and 0x55 palette thresholds,
// 0..510 width mapping, 200-pixel right edge and final selector-two refresh.
void __cdecl render_alignment_progress_bar_476715(
    std::uint8_t value) noexcept;

}  // namespace caocao::native
