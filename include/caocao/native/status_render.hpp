#pragma once

#include <cstdint>

namespace caocao::native {

using StatusSelectSurfaceEntry = void (__cdecl*)(std::int32_t surface_index) noexcept;
using StatusConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using StatusCopyWordPairEntry = void (__cdecl*)(void* object) noexcept;
using StatusStoreWordPairEntry = void (__cdecl*)(
    void* object, std::uint32_t first, std::uint32_t second) noexcept;
using StatusNestedRecordOffsetEntry = std::uint32_t (__cdecl*)(
    const void* object) noexcept;
using StatusDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using StatusClipFootprintEntry = std::uint16_t (__cdecl*)(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept;

struct StatusRenderDependencies {
  StatusSelectSurfaceEntry select_surface_47cae3;
  StatusConfigureSurfaceEntry configure_surface_47d1f1;
  StatusCopyWordPairEntry copy_word_pair_42b040;
  StatusStoreWordPairEntry store_word_pair_42ae60;
  StatusNestedRecordOffsetEntry nested_record_offset_42b010;
  StatusDrawBitmapEntry draw_bitmap_47e09b;
  StatusClipFootprintEntry clip_footprint_42789d;
};

StatusRenderDependencies& status_render_dependencies() noexcept;
void reset_status_render_dependencies() noexcept;

// Native function 0x0042A2C4. Mirror the object's source coordinate pair,
// update its rendered footprint, select the nested bitmap record, draw a
// 48x64 sprite at y-64, and mark the clipped footprint in the viewport grid.
void draw_status_object_42a2c4(
    void* object, std::uint16_t x, std::uint16_t y) noexcept;

// Native function 0x00427A94. Walk the selected status objects in native
// order, convert their map coordinates, raise each sprite by 40 pixels, and
// render it through 0x0042A2C4 while the selected surface is configured.
void draw_status_objects_427a94() noexcept;

}  // namespace caocao::native
