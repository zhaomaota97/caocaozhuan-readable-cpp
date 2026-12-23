#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitIdentityResolveEntry = const void*(__cdecl*)(
    std::uint32_t identity);
using ActionUnitIdentityTypeEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx);
using ActionUnitIdentityMapEntryLookupEntry = std::uint8_t*(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t index);
using ActionUnitIdentityExtendedEntry = std::uint32_t(__cdecl*)(
    const void* unit_record);
using ActionUnitIdentityCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx);
using ActionUnitIdentityCopyCoordinatesEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source);
using ActionUnitIdentityPositionEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_flags, std::uint32_t skip_state_update);
using ActionUnitIdentityOriginEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t x, std::uint8_t y);
using ActionUnitIdentitySoundEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t sound,
    std::int32_t restart);
using ActionUnitIdentityRecordEntry = void(__fastcall*)(
    void* record, void* unused_edx);
using ActionUnitIdentityTileOriginEntry = std::uint64_t(__cdecl*)(
    std::uint16_t coordinates);
using ActionUnitIdentityRelativeTileEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t coordinates);
using ActionUnitIdentitySpriteEntry = std::uintptr_t(__cdecl*)(
    std::uint32_t unit_index);
using ActionUnitIdentityInitialContainerEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx);
using ActionUnitIdentityFillEntry = void(__cdecl*)(
    std::uint8_t* destination, std::uint32_t count,
    std::uint32_t value);
using ActionUnitIdentityContainerEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count);
using ActionUnitIdentityCopyEntry = void(__cdecl*)(
    const void* source, void* destination, std::uint32_t count);
using ActionUnitIdentityNoArgEntry = void(__cdecl*)();
using ActionUnitIdentityDrawTileEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y);
using ActionUnitIdentityRenderEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::uint32_t height, std::uint32_t unit_index,
    const std::uint8_t* pixels);
using ActionUnitIdentityDeadlineEntry = void(__fastcall*)(
    void* timing, void* unused_edx, std::uint32_t amount);

struct ActionUnitIdentityPlacementDependencies {
  ActionUnitIdentityResolveEntry resolve_identity;
  ActionUnitIdentityTypeEntry configuration_type;
  ActionUnitIdentityMapEntryLookupEntry lookup_map_entry;
  ActionUnitIdentityExtendedEntry uses_extended_animation;
  ActionUnitIdentityCoordinatesEntry record_coordinates;
  ActionUnitIdentityCopyCoordinatesEntry copy_coordinates;
  ActionUnitIdentityPositionEntry apply_map_position;
  ActionUnitIdentityOriginEntry set_map_origin;
  ActionUnitIdentitySoundEntry play_sound_reset;
  ActionUnitIdentityRecordEntry refresh_action_map;
  ActionUnitIdentityTileOriginEntry tile_origin;
  ActionUnitIdentityRelativeTileEntry camera_relative_tile;
  ActionUnitIdentitySpriteEntry select_unit_sprite;
  ActionUnitIdentityInitialContainerEntry image_container_initial;
  ActionUnitIdentityFillEntry fill_image_bytes;
  ActionUnitIdentityContainerEntry image_container_extent;
  ActionUnitIdentityCopyEntry copy_image_bytes;
  ActionUnitIdentityNoArgEntry retain_frame;
  ActionUnitIdentityDrawTileEntry draw_action_form_tile;
  ActionUnitIdentityRenderEntry render_unit_image;
  ActionUnitIdentityNoArgEntry release_frame;
  ActionUnitIdentityDeadlineEntry set_timing_deadline;
  ActionUnitIdentityNoArgEntry wait_for_timing;
  ActionUnitIdentityRecordEntry initialize_map;
};

ActionUnitIdentityPlacementDependencies&
action_unit_identity_placement_dependencies() noexcept;
void reset_action_unit_identity_placement_dependencies() noexcept;

// Resolve the requested identity to the first active 0x24-byte unit record,
// require configuration type one, and scan all 115 map entries for the first
// matching identity dword. The direct path applies the map position, copies the
// record coordinates, centers the camera twice around sound 0x0F and refreshes
// the map. The extended path retains the initial frame, applies the same
// position, resolves the packed camera origin and relative tile, then performs
// twelve four-pixel sprite slices with sound 0x2A, frame retention, map redraw,
// image composition, the native extra release after the first slice, and a
// one-tick wait per slice. Both paths initialize the map and wait four ticks.
// Resolution, type and map failures return -1; every completed path returns 1.
std::int32_t __fastcall place_action_unit_identity(
    void* unused_ecx, void* unused_edx, std::uint32_t identity,
    std::uint32_t unused_first, std::uint32_t unused_second) noexcept;

}  // namespace caocao::native
