#pragma once

#include <cstdint>

namespace caocao::native {

using UnitSlotSelectEntry = std::uint8_t(__fastcall*)(
    void* window_state, void* unused_edx, std::uint32_t unit_argument,
    std::uint32_t range_argument, std::uint32_t interaction_argument,
    std::uint32_t class_argument) noexcept;
using UnitSlotActionIndexEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitSlotAvailabilityEntry = std::uint32_t(__cdecl*)(
    std::uint32_t item_argument, std::uint32_t unit_argument,
    int suppress_errors) noexcept;
using UnitSlotRenderEntry = void(__fastcall*)(
    void* object, void* unused_edx, char effect) noexcept;
using UnitSlotByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitSlotSetDigitEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t value,
    std::int32_t refresh) noexcept;
using UnitSlotScoreEntry = std::uint32_t(__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using UnitSlotApplyScoreEntry = void(__fastcall*)(
    std::uint8_t* unit_record, void* context,
    std::uint32_t limit) noexcept;

struct UnitSlotActionDependencies {
  UnitSlotSelectEntry select_unit;
  UnitSlotActionIndexEntry action_record_index;
  UnitSlotAvailabilityEntry check_availability;
  UnitSlotRenderEntry render_effect;
  UnitSlotByteEntry action_record_state;
  UnitSlotByteEntry item_value;
  UnitSlotSetDigitEntry set_action_digit;
  UnitSlotScoreEntry score_limit_500;
  UnitSlotApplyScoreEntry apply_attack_limit;
  UnitSlotScoreEntry score_limit_250;
  UnitSlotApplyScoreEntry apply_movement_limit;
};

UnitSlotActionDependencies& unit_slot_action_dependencies() noexcept;
void reset_unit_slot_action_dependencies() noexcept;

// Native function 0x0041D3D9. Select a unit for the action-menu slot, resolve
// its unit and action records, combine the action and item state digits, then
// apply the class-five and class-six score limits to the selected unit.
void __fastcall prepare_unit_slot_action(
    void* object, void* unused_edx) noexcept;

}  // namespace caocao::native
