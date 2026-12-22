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
  StartupProgressPredicateEntry editor_mode;
  StartupProgressSurfaceEntry select_surface;
  StartupProgressVoidEntry retain_frame;
  StartupProgressModeEntry set_surface_mode;
  StartupProgressConfigureEntry configure_surface_render_title_list_row;
  StartupProgressPaletteLookupEntry lookup_palette;
  StartupProgressPaletteEntry expand_palette;
  StartupProgressRectangleEntry draw_rectangle;
  StartupProgressVoidEntry release_frame;
  StartupProgressRefreshEntry refresh_window;
};

StartupProgressBarDependencies& startup_progress_bar_dependencies() noexcept;
void reset_startup_progress_bar_dependencies() noexcept;

// Native function 0x00476715. Render the two-segment alignment/progress bar
// from the low input byte, including its 0x10 and 0x55 palette thresholds,
// 0..510 width mapping, 200-pixel right edge and final selector-two refresh.
void __cdecl render_alignment_progress_bar(
    std::uint8_t value) noexcept;

}  // namespace caocao::native
