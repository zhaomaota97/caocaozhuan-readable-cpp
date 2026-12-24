#pragma once

#include <cstdint>

namespace caocao::native {

using CharacterOverlayResourceAction = void* (__fastcall*)(
    void* resource, void* unused_edx);
using CharacterOverlayResourceOpen = bool (__fastcall*)(
    void* resource, void* unused_edx, const char* path);
using CharacterOverlayResourceDecode = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx, std::int32_t index,
    std::uint8_t* output);
using CharacterOverlayResourceResult = std::uint32_t (__fastcall*)(
    void* resource, void* unused_edx);
using CharacterOverlayActionIcon = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t selector);
using CharacterOverlayRecordState = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx);
using CharacterOverlayRecordMask = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask);
using CharacterOverlayShade = void (__cdecl*)(
    std::uint8_t* pixels, std::int32_t width, std::int32_t height,
    std::uint8_t amount);
using CharacterOverlayCopyPrefix = std::uint8_t* (__fastcall*)(
    std::uint8_t* destination, void* unused_edx, const std::uint8_t* source);
using CharacterOverlayTileOrigin = std::uint64_t (__cdecl*)(
    std::uint16_t coordinates);
using CharacterOverlayRelativeTile = std::uint16_t* (__cdecl*)(
    std::uint16_t* output, std::uint32_t coordinates);
using CharacterOverlayFrame = void (__cdecl*)();
using CharacterOverlayDrawTile = void (__cdecl*)(
    std::int32_t x, std::int32_t y);
using CharacterOverlayRenderImage = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels);
using CharacterOverlayCoordinate = void (__cdecl*)(
    std::uint32_t unit_index, std::uint32_t value, std::uint8_t color,
    std::uint8_t shadow_index);
using CharacterOverlayReverseRows = void (__cdecl*)(
    std::uint16_t width, std::int32_t rows, std::uintptr_t source,
    std::uintptr_t destination);

struct SceneCharacterOverlayDependencies {
  CharacterOverlayResourceAction reset_resource;
  CharacterOverlayResourceOpen open_resource;
  CharacterOverlayResourceDecode decode_resource;
  CharacterOverlayResourceResult close_resource;
  CharacterOverlayResourceResult release_resource;
  CharacterOverlayActionIcon action_icon;
  CharacterOverlayRecordState record_state;
  CharacterOverlayRecordMask record_mask;
  CharacterOverlayShade shade;
  CharacterOverlayCopyPrefix copy_prefix;
  CharacterOverlayTileOrigin tile_origin;
  CharacterOverlayRelativeTile relative_tile;
  CharacterOverlayFrame retain_frame;
  CharacterOverlayDrawTile draw_tile;
  CharacterOverlayRenderImage render_image;
  CharacterOverlayCoordinate draw_coordinate;
  CharacterOverlayFrame release_frame;
  CharacterOverlayReverseRows reverse_rows;
};

SceneCharacterOverlayDependencies&
scene_character_overlay_dependencies() noexcept;
void reset_scene_character_overlay_dependencies() noexcept;

// Refresh the optional battle-character overlay at native entry 0x00421F04.
// Only character class one is handled. The routine decodes UNIT_SPC.E5 for
// each linked unit selected by object +0x0D, chooses the native 0x900-step
// resource slot, shades dual-mask units, draws the terrain tile and unit image,
// and renders the signed or positive coordinate offset from object +0x84. The
// frame selector is the native third stack argument, normally scene +0x29C
// minus scene +0x294. The reconstructed function preserves that argument for
// calling-convention fidelity, although native 0x00421F04 does not read it.
void __fastcall render_scene_character_overlay(
    void* object, void* unused_edx, std::int32_t character, void* frame,
    std::int32_t frame_selector,
    const SceneCharacterOverlayDependencies& dependencies) noexcept;

}  // namespace caocao::native
