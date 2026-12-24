#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSelectionPredicateEntry = std::uint32_t(__fastcall*)(const void*, void*) noexcept;
using ActionSelectionMaskEntry = std::uint32_t(__fastcall*)(const void*, void*, std::uint32_t) noexcept;
using ActionSelectionByteEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionSelectionVariantEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionSelectionAdjustedScoreEntry = std::uint8_t(__fastcall*)(const void*) noexcept;
using ActionSelectionRangeEntry = std::uint8_t(__fastcall*)(void*, void*, const std::uint8_t*, std::uint32_t, std::uint32_t, std::uint8_t, std::uint8_t, std::int32_t) noexcept;
using ActionSelectionSetterEntry = void(__fastcall*)(void*, std::uint32_t) noexcept;
using ActionSelectionCoordinateEntry = const std::uint8_t*(__fastcall*)(void*) noexcept;
using ActionSelectionCopyEntry = std::uint8_t*(__fastcall*)(std::uint8_t*, void*, const std::uint8_t*) noexcept;
using ActionSelectionAvailabilityEntry = std::uint32_t(__fastcall*)(const void*, void*, const std::uint8_t*) noexcept;
using ActionSelectionContainerEntry = std::uintptr_t(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ActionSelectionMapWidthEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionSelectionOccupantEntry = std::uint8_t(__cdecl*)(const std::uint8_t*) noexcept;
using ActionSelectionSoundEntry = void(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t) noexcept;
using ActionSelectionMessageEntry = std::uint32_t(__cdecl*)(std::uint32_t, const char*) noexcept;
using ActionSelectionDispatchEntry = void(__fastcall*)(void*, void*, const std::uint8_t*, std::uint32_t, std::uint32_t) noexcept;
using ActionSelectionOutlineEntry = void(__fastcall*)(void*, void*, std::uint32_t, std::uint32_t, std::uint32_t) noexcept;
using ActionSelectionMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionSelectionPathEntry = std::uint8_t*(__fastcall*)(const void*, void*, const std::uint8_t*, const std::uint8_t*, std::uint8_t, std::uint8_t) noexcept;
using ActionSelectionNeighborEntry = const std::uint8_t*(__cdecl*)(const std::uint8_t*, std::uint32_t) noexcept;
using ActionSelectionAdvanceEntry = void(__fastcall*)(void*, void*, std::uint8_t) noexcept;
using ActionSelectionEqualEntry = std::uint32_t(__cdecl*)(const std::uint8_t*, const std::uint8_t*) noexcept;
using ActionSelectionBitsEntry = void(__cdecl*)(void*, std::uint32_t) noexcept;
using ActionSelectionGlobalEntry = std::uint8_t(__cdecl*)() noexcept;

struct ActionTargetSelectionDependencies {
  ActionSelectionVariantEntry action_variant;
  ActionSelectionPredicateEntry record_is_low_class;
  ActionSelectionGlobalEntry global_flags;
  ActionSelectionMaskEntry flag_mask_is_set;
  ActionSelectionMaskEntry record_flag_is_set;
  ActionSelectionByteEntry record_status;
  ActionSelectionAdjustedScoreEntry adjusted_score;
  ActionSelectionRangeEntry propagate_range;
  ActionSelectionPredicateEntry source_coordinate_is_neutral;
  ActionSelectionSetterEntry set_map_mode;
  ActionSelectionSetterEntry set_map_flag;
  ActionSelectionCoordinateEntry selected_coordinates;
  ActionSelectionCopyEntry copy_coordinates;
  ActionSelectionAvailabilityEntry target_available;
  ActionSelectionContainerEntry map_base;
  ActionSelectionMapWidthEntry map_width;
  ActionSelectionOccupantEntry tile_occupant;
  ActionSelectionSoundEntry play_sound;
  ActionSelectionMessageEntry show_message;
  ActionSelectionDispatchEntry dispatch_byte_pair;
  ActionSelectionOutlineEntry set_map_outline;
  ActionSelectionMethodEntry refresh_map;
  ActionSelectionPathEntry search_path;
  ActionSelectionMethodEntry clear_position_marker;
  ActionSelectionNeighborEntry neighbor_coordinates;
  ActionSelectionAdvanceEntry advance_unit;
  ActionSelectionEqualEntry coordinates_equal;
  ActionSelectionMethodEntry refresh_position_marker;
  ActionSelectionBitsEntry set_byte_bits;
};

ActionTargetSelectionDependencies&
action_target_selection_dependencies() noexcept;
void reset_action_target_selection_dependencies() noexcept;

// Run the native action-target selection loop. Initial mode zero, one, five
// and six bypass the polling loop; states two, three and four are produced by
// cancellation, an invalid/neighbour target, or a confirmed reachable target.
// A confirmed target searches the stored route, advances the unit one tile at a
// time through the native animation, restores its occupancy marker and returns
// one. Every other completed mode returns zero.
std::uint32_t __fastcall select_action_target_and_apply_movement(
    void* source_unit, void* unused_edx) noexcept;

}  // namespace caocao::native
