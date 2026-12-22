#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

inline constexpr std::size_t kMapGridRows = 0x32;
inline constexpr std::size_t kMapGridColumns = 0x50;
inline constexpr std::size_t kMapGridRowStride = 0xC8;
inline constexpr std::size_t kMapGridWords = kMapGridRows * kMapGridColumns;
inline constexpr std::size_t kMapGridStorageBytes = 0x9C50;

using MapGridSnapshot = std::array<std::uint16_t, kMapGridWords>;
using MapGridStorageSnapshot =
    std::array<std::uint8_t, kMapGridStorageBytes>;

struct MapGridStateSnapshot {
  MapGridSnapshot flags;
  MapGridStorageSnapshot storage;
  std::uint16_t value_map_grid_state_snapshot_slot_3;
  std::uint16_t value_map_grid_state_snapshot_slot_4;
  std::uint16_t value_map_grid_state_snapshot_slot_5;
  std::uint16_t value_map_grid_state_snapshot_slot_6;
  std::uint16_t value_map_grid_state_snapshot_slot_7;
  std::uint16_t value_map_grid_state_snapshot_slot_1;
  std::uint16_t value_map_grid_state_snapshot_slot_2;
  std::uint16_t value_map_grid_state_snapshot_slot_8;
  std::uint16_t value_map_grid_state_snapshot_slot_9;
  std::size_t pointer_word_offset_map_grid_state_snapshot_slot_1;
  std::size_t pointer_word_offset_map_grid_state_snapshot_slot_2;
  std::size_t pointer_word_offset_map_grid_state_snapshot_slot_3;
  std::size_t pointer_word_offset_map_grid_state_snapshot_slot_4;
};
using GridDimensionEntry = std::uint8_t(__cdecl*)() noexcept;
using GridCellEntry = std::uint8_t*(__cdecl*)(
    std::uint16_t x, std::uint16_t y, std::uint16_t width) noexcept;

struct GridCellDependencies {
  GridDimensionEntry width;
  GridDimensionEntry height;
  GridCellEntry cell;
};

GridCellDependencies& grid_cell_dependencies() noexcept;
void reset_grid_cell_dependencies() noexcept;

// Native function 0x00453840. Bounds-check a byte coordinate against the map
// dimensions and set its byte in the 0x004AF4A8 map container to one.
void __cdecl mark_map_cell(
    std::uint8_t x, std::uint8_t y) noexcept;

// Native function 0x004276F3. The native code loads the current
// native_data_grid_tables pointer and writes 80 sequential words every 200 words.
void initialize_map_grid() noexcept;

// Native function 0x004297CA. Clear the 0x1F40-byte tile-flag table and three
// fixed draw fields, clear 20,000 words from the map container's 0x9C50-byte
// extent, then establish the native 80x50 grid at column 60, row 25 and publish
// all four pointer aliases used by the renderer.
void reset_map_grid_state() noexcept;

// Native function 0x00427789. All five arguments are consumed as low words.
// The hard-coded native destination is the word array at 0x0049F1C0.
void or_map_grid_rectangle(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t value) noexcept;

// Native functions 0x00426BB6 and 0x004270D3. Map-container offsets are bytes
// until the final tile lookup, which scales the computed tile index by two.
std::uint16_t read_map_container_word(
    std::uint32_t byte_offset) noexcept;
std::uint16_t map_tile_value(
    std::uint32_t x, std::uint32_t y, std::uint32_t layer) noexcept;

// Native function 0x004271C7. Exhaustively probe a three-dimensional tile
// rectangle and return 0xFFFF when any tile has high byte 0xF0.
std::uint16_t probe_map_rectangle(
    std::uint32_t argument0, std::uint32_t argument1,
    std::uint32_t argument2, std::uint32_t argument3,
    std::uint32_t argument4, std::uint32_t argument5) noexcept;

// Native function 0x004281C7. Apply the direction offset to an anchor and
// validate the full native footprint against the map-container dimensions.
std::uint32_t place_map_footprint(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept;

// Native function 0x0042830A. Place and bounds-check a footprint, then reject
// it when any layer-zero tile in the rectangle has high byte 0xF0.
std::uint16_t validate_map_footprint(
    std::uint16_t* x, std::uint16_t* y, std::uint32_t width,
    std::uint32_t height, std::uint32_t direction) noexcept;

// Native function 0x0042789D. Clip a pixel rectangle to the 640x400 viewport,
// round its edges to tile boundaries, and OR flag 2 into the covered word grid.
std::uint16_t clip_and_mark_viewport(
    std::uint32_t x, std::uint32_t y, std::uint32_t width,
    std::uint32_t height) noexcept;

// Native function 0x004272C5. Convert a mutable map-coordinate word pair
// with the fixed 8-pixel tile geometry and native camera offsets.
void transform_map_coordinates(
    std::uint16_t* argument0, std::uint16_t* argument1,
    std::uint32_t argument2) noexcept;

MapGridSnapshot map_grid_snapshot() noexcept;
MapGridSnapshot map_grid_flags_snapshot() noexcept;
MapGridStateSnapshot map_grid_state_snapshot() noexcept;
std::uint16_t* map_container_data() noexcept;

// Read a word through the native pointer at 0x0049CEA4. The offset is in
// words from that pointer, matching the pointer arithmetic in the original.
std::uint16_t map_grid_word_from_current_pointer(
    std::size_t word_offset) noexcept;
std::uint16_t map_grid_flag_word(std::size_t word_index) noexcept;
void fill_map_grid_flags(std::uint16_t value) noexcept;

// Draw-state words used by the native status-layer renderer: the initial x
// pixel at 0x0049CEF0 and the extra word advance at 0x0049CEB0 between rows.
std::uint16_t map_tile_draw_origin_x() noexcept;
std::uint16_t map_grid_row_advance() noexcept;
void set_differential_map_tile_globals(
    std::uint16_t draw_origin_x, std::uint16_t row_advance) noexcept;

void set_differential_map_grid_pointer_offset(std::size_t word_offset) noexcept;
void set_differential_map_grid_word(std::size_t index, std::uint16_t value) noexcept;
void set_differential_map_grid_byte(
    std::size_t byte_offset, std::uint8_t value) noexcept;
void set_differential_map_grid_flag_word(
    std::size_t index, std::uint16_t value) noexcept;
void set_differential_map_grid_state_word(
    std::uint32_t address, std::uint16_t value) noexcept;
void set_differential_map_grid_storage_byte(
    std::size_t byte_offset, std::uint8_t value) noexcept;

}  // namespace caocao::native
