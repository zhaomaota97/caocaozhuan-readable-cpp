#pragma once

#include <cstdint>

namespace caocao::native {

using ActionAdjacentCoordinatesEntry = std::uintptr_t(__fastcall*)(const void*, void*) noexcept;
using ActionAdjacentPairEntry = std::uint8_t*(__fastcall*)(std::uint8_t*, void*, std::uint32_t, std::uint32_t) noexcept;
using ActionAdjacentNeighborEntry = std::uint8_t*(__cdecl*)(const std::uint8_t*, std::uint32_t) noexcept;
using ActionAdjacentCopyCoordinatesEntry = std::uint8_t*(__fastcall*)(std::uint8_t*, void*, const std::uint8_t*) noexcept;
using ActionAdjacentOccupantEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using ActionAdjacentUnitRecordEntry = std::uint8_t*(__cdecl*)(std::uint32_t) noexcept;
using ActionAdjacentClassEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using ActionAdjacentGroupEntry = bool(__fastcall*)(const void*, void*) noexcept;
using ActionAdjacentConfigurationEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionAdjacentResourceResetEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionAdjacentResourceOpenEntry = bool(__fastcall*)(void*, void*, const char*) noexcept;
using ActionAdjacentContainerEntry = std::uint32_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ActionAdjacentResourceDecodeEntry = std::uint32_t(__fastcall*)(void*, void*, std::int32_t, void*) noexcept;
using ActionAdjacentResourceCloseEntry = std::uint32_t(__fastcall*)(std::uint32_t*) noexcept;
using ActionAdjacentByteEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionAdjacentIconEntry = std::uint8_t(__fastcall*)(const std::uint32_t*, void*, std::uint32_t) noexcept;
using ActionAdjacentReverseEntry = void(__cdecl*)(std::uint16_t, std::int32_t, std::uintptr_t, std::uintptr_t) noexcept;
using ActionAdjacentOriginEntry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t) noexcept;
using ActionAdjacentTileOriginEntry = std::uint64_t(__cdecl*)(std::uint16_t) noexcept;
using ActionAdjacentRelativeTileEntry = std::uint16_t*(__cdecl*)(std::uint16_t*, std::uint32_t) noexcept;
using ActionAdjacentFrameEntry = void(__cdecl*)() noexcept;
using ActionAdjacentDrawTileEntry = void(__cdecl*)(std::int32_t, std::int32_t) noexcept;
using ActionAdjacentRenderEntry = void(__cdecl*)(std::int32_t, std::int32_t, std::uint32_t, std::uint32_t, std::uint32_t, const std::uint8_t*) noexcept;
using ActionAdjacentDeadlineEntry = void(__fastcall*)(void*, void*, std::uint32_t) noexcept;
using ActionAdjacentResourceDestroyEntry = std::uint32_t(__fastcall*)(std::uint32_t*) noexcept;
using ActionAdjacentCopyImageEntry = void(__cdecl*)(const void*, void*, std::uint32_t) noexcept;

struct ActionAdjacentUnitEffectDependencies {
  ActionAdjacentCoordinatesEntry record_coordinates;
  ActionAdjacentPairEntry set_coordinates;
  ActionAdjacentNeighborEntry neighbor_coordinates;
  ActionAdjacentCopyCoordinatesEntry copy_coordinates;
  ActionAdjacentOccupantEntry tile_occupant;
  ActionAdjacentUnitRecordEntry unit_record;
  ActionAdjacentClassEntry action_class;
  ActionAdjacentGroupEntry same_group;
  ActionAdjacentConfigurationEntry configuration_type;
  ActionAdjacentResourceResetEntry reset_resource;
  ActionAdjacentResourceOpenEntry open_resource;
  ActionAdjacentContainerEntry image_container_extent;
  ActionAdjacentResourceDecodeEntry decode_resource;
  ActionAdjacentByteEntry unit_class_byte;
  ActionAdjacentIconEntry action_icon;
  ActionAdjacentResourceCloseEntry close_resource;
  ActionAdjacentReverseEntry reverse_rows;
  ActionAdjacentCopyImageEntry copy_image_bytes;
  ActionAdjacentOriginEntry set_map_origin;
  ActionAdjacentTileOriginEntry tile_origin;
  ActionAdjacentRelativeTileEntry camera_relative_tile;
  ActionAdjacentFrameEntry retain_frame;
  ActionAdjacentDrawTileEntry draw_tile;
  ActionAdjacentRenderEntry render_image;
  ActionAdjacentFrameEntry release_frame;
  ActionAdjacentDeadlineEntry set_deadline;
  ActionAdjacentFrameEntry wait_for_timing;
  ActionAdjacentResourceDestroyEntry destroy_resource;
};

ActionAdjacentUnitEffectDependencies&
action_adjacent_unit_effect_dependencies() noexcept;
void reset_action_adjacent_unit_effect_dependencies() noexcept;

// Scan the source unit's eight neighbors in direction order. For every
// adjacent unit whose action class is 0x0C, allegiance group matches the
// source and configuration byte 0x0C is two, decode UNIT_SPC.E5 and display
// the native five-frame special effect. Return one when at least one target
// matched, even after continuing through all remaining directions.
std::uint32_t __fastcall animate_action_adjacent_unit_effect(
    void* source_unit, void*) noexcept;

}  // namespace caocao::native
