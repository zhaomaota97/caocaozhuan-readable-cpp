#pragma once

#include <caocao/native/game_globals.hpp>

#include <cstdint>

namespace caocao::native {

using StartupGalleryVoidEntry = void(*)() noexcept;
using StartupGalleryFillEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t mode, std::uint32_t color) noexcept;
using StartupGalleryConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StartupGalleryDecodeEntry = void(__cdecl*)(
    std::uint32_t index, std::uint8_t* output) noexcept;
using StartupGalleryDrawEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y,
    const std::uint8_t* bitmap) noexcept;
using StartupGalleryMoveEntry = void(*)(
    std::int32_t x, std::int32_t y) noexcept;
using StartupGalleryValueEntry = void(*)(std::uint32_t value) noexcept;
using StartupGalleryIndexEntry = void(*)(std::uint32_t index) noexcept;
using StartupGalleryWaitEntry = std::int32_t(__cdecl*)() noexcept;

struct StartupUnitGalleryDependencies {
  StartupGalleryVoidEntry retain_frame_41e5db;
  StartupGalleryVoidEntry release_frame_41e5f6;
  StartupGalleryFillEntry fill_rectangle_41e6a3;
  StartupGalleryConfigureEntry configure_primary_47d1f1;
  StartupGalleryDecodeEntry decode_resource_41e6e2;
  StartupGalleryDrawEntry draw_fixed_image_41e8ba;
  StartupGalleryMoveEntry move_text_40ebd7;
  StartupGalleryValueEntry set_shadow_40ed0a;
  StartupGalleryValueEntry set_color_40ec84;
  StartupGalleryValueEntry set_tail_index_40ecf4;
  StartupGalleryIndexEntry draw_early_index_40faa0;
  StartupGalleryIndexEntry draw_late_index_40faa0;
  StartupGalleryWaitEntry wait_for_cursor_press_42c615;
  SetCursorEntry set_cursor;
};

StartupUnitGalleryDependencies&
startup_unit_gallery_dependencies() noexcept;
void reset_startup_unit_gallery_dependencies() noexcept;

// Native function 0x0041E6F9. Draw the 0xE4-entry unit icon gallery in a
// 6-by-4 grid, formatting entries 0..7 with 0x0048B6C0 and later entries with
// 0x0048B6C8 and index-minus-seven. The original forwards an uninitialized
// [ebp-0x10] value to SetCursor; saved_cursor represents that undefined slot so
// portable callers can supply the value while snapshot tests normalize its
// otherwise nondeterministic pointer identity.
void __cdecl draw_startup_unit_gallery_41e6f9(
    std::uintptr_t saved_cursor = 0U) noexcept;

}  // namespace caocao::native
