#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitAttackSelectionEntry = std::uint8_t(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t unit,
    std::uint8_t interaction_mode, std::uint8_t range_mode,
    std::uint8_t class_index) noexcept;
using ActionUnitAttackClassEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionUnitAttackAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t sound, std::uint32_t unit, std::int32_t suppress_errors) noexcept;
using ActionUnitAttackDeltaEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t item_index) noexcept;
using ActionUnitAttackEffectEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::int8_t effect) noexcept;
using ActionUnitAttackCoordinatesEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitAttackCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionUnitAttackFollowEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t unit) noexcept;
using ActionUnitAttackDrawEntry = void(__cdecl*)(
    std::uint32_t unit, std::uint32_t mode, std::int32_t attack_delta,
    std::int32_t movement_delta, std::uint32_t secondary_delta,
    std::uint32_t first_extra, std::uint32_t second_extra,
    std::int32_t delayed) noexcept;
using ActionUnitAttackFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitAttackScoreEntry = void(__fastcall*)(
    std::uint32_t* record, void* unused_edx, std::uint32_t limit) noexcept;

struct ActionUnitAttackSequenceDependencies {
  ActionUnitAttackSelectionEntry select_attack_action;
  ActionUnitAttackClassEntry action_class;
  ActionUnitAttackAvailabilityEntry check_availability;
  ActionUnitAttackDeltaEntry display_delta;
  ActionUnitAttackEffectEntry show_effect;
  ActionUnitAttackCoordinatesEntry record_coordinates;
  ActionUnitAttackCopyEntry copy_coordinates;
  ActionUnitAttackFollowEntry follow_unit;
  ActionUnitAttackDrawEntry draw_action_card;
  ActionUnitAttackFieldEntry current_attack;
  ActionUnitAttackScoreEntry apply_attack_limit;
};

ActionUnitAttackSequenceDependencies&
action_unit_attack_sequence_dependencies() noexcept;
void reset_action_unit_attack_sequence_dependencies() noexcept;

// Resolve the selected unit's action, reject an unavailable upgrade, play the
// action unit-image effect, center the camera on the selected unit, display the
// action card with the negative item delta, and cap the resulting attack value.
// Mode zero copies the already-bound unit and action records before the common
// availability and display path.
void __fastcall resolve_action_unit_attack(
    void* object, void* unused_edx, std::int32_t mode) noexcept;

}  // namespace caocao::native
