#pragma once

#include <cstdint>

namespace caocao::native {

using MapPictureOverlayResourceEntry = void(__fastcall*)(void* object,
                                                         void* unused_edx) noexcept;
using MapPictureOverlayPumpEntry = void(__cdecl*)() noexcept;
using MapPictureOverlaySelectSurfaceEntry = void(__cdecl*)(
    std::int32_t surface) noexcept;
using MapPictureOverlaySetModeEntry = void(__cdecl*)(
    std::uint32_t mode) noexcept;
using MapPictureOverlayConfigureEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using MapPictureOverlayLookupEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using MapPictureOverlayDrawBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;

struct MapPictureOverlayDependencies {
  MapPictureOverlayResourceEntry construct_resource;
  MapPictureOverlayResourceEntry destroy_resource;
  MapPictureOverlayPumpEntry pump_message;
  MapPictureOverlaySelectSurfaceEntry select_surface;
  MapPictureOverlaySetModeEntry set_surface_mode;
  MapPictureOverlayConfigureEntry configure_surface_render_title_list_row;
  MapPictureOverlayLookupEntry lookup_container_render_map_region;
  MapPictureOverlayDrawBitmapEntry draw_bitmap_draw_map_viewport_border;
};

MapPictureOverlayDependencies& map_picture_overlay_dependencies() noexcept;
void reset_map_picture_overlay_dependencies() noexcept;

// Native function 0x0044A2FC. While the enabled dword at +0x14 is nonzero,
// pump one message, select surface four in mode seven, draw the next one of the
// four 0xD8 by 0x32 minimap frames from texture container 0x004AEB50, restore
// surface zero and advance the wrapping two-bit frame byte at +0x18.
void __fastcall draw_map_picture_overlay(
    void* object, void* unused_edx) noexcept;

// Native function 0x0044A3F6. Enable the minimap picture overlay, reset its
// frame byte and hide fixed auxiliary window 0x004B5FDC.
void __fastcall enable_map_picture_overlay(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
