#pragma once

#include <cstdint>

namespace caocao::native {

using PaletteLoadResetEntry = void* (__fastcall*)(void* resource) noexcept;
using PaletteLoadSurfaceModeEntry = void (__cdecl*)(std::uint32_t mode) noexcept;
using PaletteLoadOpenEntry = bool (__fastcall*)(
    void* resource, void*, const char* path) noexcept;
using PaletteLoadDecodeEntry = std::uint32_t (__fastcall*)(
    void* resource, void*, std::int32_t index,
    std::uint8_t* output) noexcept;
using PaletteLoadCloseEntry = std::uint32_t (__fastcall*)(
    std::uint32_t* handle) noexcept;
using PaletteLoadReverseEntry = void (__cdecl*)(
    const std::uint8_t* palette) noexcept;
using PaletteLoadAnimateEntry = void (__cdecl*)(
    std::int32_t first, std::uint32_t count,
    const std::uint8_t* source) noexcept;

struct PaletteLoadDependencies {
  PaletteLoadResetEntry reset_resource;
  PaletteLoadSurfaceModeEntry set_surface_mode;
  PaletteLoadOpenEntry open_resource;
  PaletteLoadDecodeEntry decode_resource;
  PaletteLoadCloseEntry close_resource;
  PaletteLoadReverseEntry rebuild_reverse;
  PaletteLoadAnimateEntry animate_palette;
};

PaletteLoadDependencies& palette_load_dependencies() noexcept;
void reset_palette_load_dependencies() noexcept;

// Native function 0x0041E050. Loads one of the three fixed palette resources,
// narrows every RGB byte to its high nibble and rebuilds the reverse table.
void load_palette_resource_41e050(
    std::uint32_t index, std::uint8_t resource_mode) noexcept;

// Native functions 0x0041E1F3 and 0x0041E1E9. Select surface mode 7 and
// animate palette entries 10 through 245 from the loaded palette block.
void animate_loaded_palette_41e1f3() noexcept;
void refresh_loaded_palette_41e1e9() noexcept;

}  // namespace caocao::native
