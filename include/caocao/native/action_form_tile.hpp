#pragma once

#include <cstdint>

namespace caocao::native {

using ActionFormTileCameraEntry = std::uint32_t(__fastcall*)(
    const void* camera, void* unused_edx) noexcept;
using ActionFormTileContainerEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;
using ActionFormTileFrameEntry = void(__cdecl*)() noexcept;
using ActionFormTileBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, const std::uint8_t* pixels,
    std::uint32_t surface_state) noexcept;

struct ActionFormTileDependencies {
  ActionFormTileCameraEntry camera_x_animate_action_unit_frames;
  ActionFormTileCameraEntry camera_y_animate_action_unit_frames;
  ActionFormTileContainerEntry lookup_container_render_map_region;
  ActionFormTileFrameEntry retain_frame;
  ActionFormTileBitmapEntry draw_bitmap_render_map_region;
  ActionFormTileFrameEntry release_frame;
};

ActionFormTileDependencies& action_form_tile_dependencies() noexcept;
void reset_action_form_tile_dependencies() noexcept;

// Native function 0x004036F9. Resolve the map cell from the signed camera
// origins, truncating each origin division toward zero, then draw that cell's
// 0x30-by-0x30 decoded bitmap at the native screen offset through the frame
// retention pair.
void __cdecl draw_action_form_tile(
    std::int32_t x, std::int32_t y) noexcept;

// Dependency-injected form used by deterministic and native differential
// probes. The native entry point supplies byte 0x004B422C from global state.
void __cdecl draw_action_form_tile_with_dependencies(
    std::int32_t x, std::int32_t y, std::uint8_t map_width,
    ActionFormTileDependencies& dependencies) noexcept;

}  // namespace caocao::native
