#pragma once

#include <cstdint>

namespace caocao::native {

using BattleSelectionMaskEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using BattleSelectionByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleSelectionAvailabilityEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using BattleSelectionTriggerEntry = std::uint8_t(__cdecl*)() noexcept;
using BattleSelectionTriggerStoreEntry = void(__cdecl*)(
    std::uint8_t value) noexcept;
using BattleSelectionTitleActionEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept;
using BattleSelectionMapEntry = void(__fastcall*)(
    void* map, void* unused_edx) noexcept;
using BattleSelectionFocusEntry = void(__fastcall*)(
    void* map, void* unused_edx, std::uint32_t unit_index) noexcept;

struct BattleUnitSelectionDependencies {
  BattleSelectionMaskEntry test_record_mask;
  BattleSelectionByteEntry read_configuration;
  BattleSelectionByteEntry read_status;
  BattleSelectionAvailabilityEntry primary_available;
  BattleSelectionMaskEntry test_record_bits;
  BattleSelectionTriggerEntry read_round_trigger;
  BattleSelectionTriggerStoreEntry write_round_trigger;
  BattleSelectionTitleActionEntry execute_title_action;
  BattleSelectionMapEntry refresh_map;
  BattleSelectionFocusEntry focus_unit;
};

BattleUnitSelectionDependencies&
battle_unit_selection_dependencies() noexcept;
void reset_battle_unit_selection_dependencies() noexcept;

// Scan the 35 friendly unit records in native order and collect units whose
// status masks 2 and 4 are clear, configuration is two, status is seven, the
// primary availability predicate succeeds, and record mask 8 is clear. With no
// candidates dispatch title action zero. Otherwise advance the wrapping global
// round trigger by one, wrap it at the candidate count, refresh the fixed map,
// focus the selected candidate, and return zero.
std::uint32_t __cdecl rotate_available_unit_selection() noexcept;

}  // namespace caocao::native
