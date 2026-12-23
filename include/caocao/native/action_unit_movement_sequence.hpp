#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitMovementSelectionEntry = std::uint8_t(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t unit,
    std::uint8_t interaction_mode, std::uint8_t range_mode,
    std::uint8_t class_index) noexcept;
using ActionUnitMovementAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_index, std::uint32_t unit_index,
    std::int32_t suppress_errors) noexcept;
using ActionUnitMovementDeltaEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t item_index) noexcept;
using ActionUnitMovementEffectEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::int8_t effect) noexcept;
using ActionUnitMovementCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitMovementCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionUnitMovementFollowEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept;
using ActionUnitMovementDrawEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept;
using ActionUnitMovementFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitMovementCapEntry = void(__fastcall*)(
    std::uint32_t* record, void* unused_edx,
    std::uint32_t limit) noexcept;

struct ActionUnitMovementSequenceDependencies {
  ActionUnitMovementSelectionEntry select_movement_action;
  ActionUnitMovementAvailabilityEntry check_availability;
  ActionUnitMovementDeltaEntry display_delta;
  ActionUnitMovementEffectEntry show_effect;
  ActionUnitMovementCoordinatesEntry record_coordinates;
  ActionUnitMovementCopyEntry copy_coordinates;
  ActionUnitMovementFollowEntry follow_unit;
  ActionUnitMovementDrawEntry draw_action_card;
  ActionUnitMovementFieldEntry current_movement;
  ActionUnitMovementCapEntry apply_movement_limit;
};

ActionUnitMovementSequenceDependencies&
action_unit_movement_sequence_dependencies() noexcept;
void reset_action_unit_movement_sequence_dependencies() noexcept;

// Resolve the selected unit's range-four movement action, reject an
// unavailable upgrade, play the unit-image effect, copy the selected unit's
// coordinates, center the camera, draw the delayed movement card and cap the
// selected unit's resulting movement value.
void __fastcall resolve_action_unit_movement(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
