#pragma once

#include <cstddef>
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
using StatusClipConfigureEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height) noexcept;
using StatusVoidEntry = void (__cdecl*)() noexcept;
using StatusWordIndexEntry = std::uint16_t (__cdecl*)(
    std::size_t index) noexcept;
using StatusWordEntry = std::uint16_t (__cdecl*)() noexcept;
using StatusTileSourceEntry = std::uint32_t (__cdecl*)(
    std::uint32_t tile_byte_offset) noexcept;

struct StatusRenderDependencies {
  StatusSelectSurfaceEntry select_surface_47cae3;
  StatusConfigureSurfaceEntry configure_surface_47d1f1;
  StatusCopyWordPairEntry copy_word_pair_42b040;
  StatusStoreWordPairEntry store_word_pair_42ae60;
  StatusNestedRecordOffsetEntry nested_record_offset_42b010;
  StatusDrawBitmapEntry draw_bitmap_47e09b;
  StatusClipFootprintEntry clip_footprint_42789d;
};

struct StatusMapRenderDependencies {
  StatusVoidEntry select_status_objects_427e77;
  StatusVoidEntry sort_status_objects_427c37;
  StatusClipConfigureEntry configure_clip_47d281;
  StatusWordIndexEntry map_grid_flag_word_49f1c0;
  StatusWordIndexEntry map_grid_word_from_current_pointer;
  StatusWordEntry map_tile_draw_origin_x_49cef0;
  StatusWordEntry map_grid_row_advance_49ceb0;
  StatusTileSourceEntry tile_source_4aab80;
};

struct StatusMapResetDependencies {
  StatusVoidEntry reduce_status_word_table_427f8e;
  StatusVoidEntry draw_status_map_layer_427ff2;
};

struct StatusMapFrameDependencies {
  StatusVoidEntry retain_render_frame_41e5db;
  StatusVoidEntry redraw_status_map_flags_428160;
  StatusVoidEntry release_render_frame_41e5f6;
};

struct StatusMapReturnDependencies {
  StatusVoidEntry render_status_map_frame_4281b3;
  StatusVoidEntry restore_loaded_palette_41e405;
};

StatusRenderDependencies& status_render_dependencies() noexcept;
void reset_status_render_dependencies() noexcept;
StatusMapRenderDependencies& status_map_render_dependencies() noexcept;
void reset_status_map_render_dependencies() noexcept;
StatusMapResetDependencies& status_map_reset_dependencies() noexcept;
void reset_status_map_reset_dependencies() noexcept;
StatusMapFrameDependencies& status_map_frame_dependencies() noexcept;
void reset_status_map_frame_dependencies() noexcept;
StatusMapReturnDependencies& status_map_return_dependencies() noexcept;
void reset_status_map_return_dependencies() noexcept;

// Native function 0x0042A2C4. Mirror the object's source coordinate pair,
// update its rendered footprint, select the nested bitmap record, draw a
// 48x64 sprite at y-64, and mark the clipped footprint in the viewport grid.
void draw_status_object_42a2c4(
    void* object, std::uint16_t x, std::uint16_t y) noexcept;

// Native function 0x00427A94. Walk the selected status objects in native
// order, convert their map coordinates, raise each sprite by 40 pixels, and
// render it through 0x0042A2C4 while the selected surface is configured.
void draw_status_objects_427a94() noexcept;

// Native function 0x00427FF2. Rebuild and sort the status object list, draw
// the 50x80 map-tile flag layer at eight-pixel spacing, render the selected
// status objects over it, and restore the 0,0x28,0x280,0x1B8 clip rectangle.
void draw_status_map_layer_427ff2() noexcept;

// Native function 0x00428160. Reduce the status word table, overwrite all
// 4000 map flags with 9, then redraw the status map layer.
void redraw_status_map_flags_428160() noexcept;

// Native function 0x004281B3. Retain the render frame, redraw the map flags,
// then release the render frame.
void render_status_map_frame_4281b3() noexcept;

// Native function 0x00428B05. Render the status map frame and return zero.
std::uint32_t render_status_map_428b05() noexcept;

// Native function 0x00428B11. Render the status map frame, restore the
// loaded palette, and return zero.
std::uint32_t render_status_map_and_restore_palette_428b11() noexcept;

}  // namespace caocao::native
