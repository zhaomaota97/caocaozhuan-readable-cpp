#pragma once

#include <cstdint>

namespace caocao::native {

using TileConfigureEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third) noexcept;
using TileDrawEntry = std::uint32_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second,
    std::uint32_t third, std::uint32_t fourth,
    std::uint32_t fifth) noexcept;
using TextByteWalkEntry = std::uint32_t(__fastcall*)(
    void* receiver, void*, std::uint32_t byte,
    std::uint32_t trailing) noexcept;
using TextBeginEntry = std::uint32_t(__cdecl*)() noexcept;
using TextAppendEntry = std::uint32_t(__cdecl*)(
    void* receiver, const std::uint8_t* text) noexcept;

struct TileTextHelperDependencies {
  TileConfigureEntry configure_47d239;
  TileDrawEntry draw_47e382;
  TextByteWalkEntry walk_byte_40edc0;
  TextBeginEntry begin_41e5db;
  TextAppendEntry append_40f9cf;
  TextBeginEntry end_41e5f6;
};

TileTextHelperDependencies& tile_text_helper_dependencies() noexcept;
void reset_tile_text_helper_dependencies() noexcept;

// Native function 0x0040F501. Configure the selected secondary surface from
// the two low byte pairs of argument five, then draw a clipped 8x8 tile.
std::uint32_t __cdecl configure_and_draw_tile_40f501(
    std::uint32_t x, std::uint32_t y, std::uint32_t width_blocks,
    std::uint32_t height_blocks, std::uint32_t mode,
    std::uint32_t bitmap) noexcept;

// Native function 0x0040F9CF. Feed bytes to 0x0040EDC0 until the first
// nonzero result or the terminating zero byte.
std::uint32_t __cdecl append_text_bytes_40f9cf(
    void* object, const std::uint8_t* text) noexcept;

// Native function 0x0040FA1A. Run the render-frame begin and end updates
// around the byte-at-a-time text append loop and preserve the end result.
std::uint32_t __cdecl process_text_bytes_40fa1a(
    void* object, const std::uint8_t* text) noexcept;

// Native function 0x0040FA39. Measure the byte string, center it within the
// unsigned requested width when possible, move the text cursor by the padding
// and process the text inside one render frame.
void __cdecl center_and_process_text_40fa39(
    void* object, std::uint32_t width, const std::uint8_t* text) noexcept;

}  // namespace caocao::native
