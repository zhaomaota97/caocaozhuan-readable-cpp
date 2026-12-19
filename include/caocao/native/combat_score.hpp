#pragma once

#include <cstdint>

namespace caocao::native {

using CombatActionIndexEntry = std::uint32_t(__cdecl*)(std::uint32_t record_address) noexcept;
using CombatUnitLookupEntry = std::uint32_t(__cdecl*)(std::uint32_t action_index) noexcept;
using CombatUnitChanceEntry = std::uint32_t(__fastcall*)(const void* unit_record, void* unused_edx) noexcept;
using CombatUnitClassEntry = std::uint32_t(__fastcall*)(const void* unit_record, void* unused_edx) noexcept;
using CombatUnitStatEntry = std::uint32_t(__fastcall*)(const void* record, void* unused_edx) noexcept;
using CombatProbabilityEntry = std::uint32_t(__fastcall*)(const void* acting_record, void* unused_edx, const void* enemy_record, std::uint8_t mode, std::uint8_t action) noexcept;
using CombatMarkerEntry = std::uint32_t(__fastcall*)(const void* record, void* unused_edx, std::uint8_t marker) noexcept;
using CombatMarkerValueEntry = std::uint8_t(__fastcall*)(const void* record, void* unused_edx, std::uint8_t marker) noexcept;
using CombatUnitIndexEntry = std::uint32_t(__fastcall*)(const void* unit_record, void* unused_edx) noexcept;
using CombatUnitCapacityEntry = std::uint32_t(__fastcall*)(const void* unit_record, void* unused_edx) noexcept;
using CombatRandomEntry = std::uint32_t(__cdecl*)(std::uint32_t limit) noexcept;

struct CombatScoreDependencies {
  CombatActionIndexEntry action_index_from_record;
  CombatUnitLookupEntry unit_index_by_action;
  CombatUnitChanceEntry unit_chance;
  CombatUnitClassEntry unit_class;
  CombatUnitStatEntry unit_attack;
  CombatUnitStatEntry unit_defense;
  CombatUnitStatEntry source_record_byte;
  CombatProbabilityEntry probability;
  CombatMarkerEntry record_has_marker;
  CombatMarkerValueEntry record_marker_value;
  CombatUnitIndexEntry unit_action_index;
  CombatUnitCapacityEntry unit_capacity;
  CombatRandomEntry random_below;
};

CombatScoreDependencies& combat_score_dependencies() noexcept;
void reset_combat_score_dependencies() noexcept;

// Native function 0x0043BC4B. Combine source and target action records,
// native chance and stat bands, class-specific modifiers, markers, optional
// probability and jitter, then clamp to the target unit's action capacity.
std::uint32_t __fastcall combat_score_43bc4b(
    const void* source_record, void* unused_edx, const void* target_record,
    std::int32_t probability_enabled, std::int32_t reduce_score) noexcept;

}  // namespace caocao::native
