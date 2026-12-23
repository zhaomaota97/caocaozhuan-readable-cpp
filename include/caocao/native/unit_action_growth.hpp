#pragma once

#include <cstdint>

namespace caocao::native {

using UnitActionGrowthClassEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using UnitActionGrowthModeEntry = std::uint8_t(__fastcall*)(
    const void* mode_record, void* unused_edx) noexcept;
using UnitActionGrowthStoreEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint32_t value) noexcept;
using UnitActionGrowthAmountEntry = std::int32_t(__fastcall*)(
    const void* action_record, void* unused_edx,
    std::uint32_t lane) noexcept;
using UnitActionGrowthIncrementEntry = void(__fastcall*)(
    void* action_record, void* unused_edx, std::uint8_t lane,
    std::int32_t amount) noexcept;

struct UnitActionGrowthDependencies {
  UnitActionGrowthStoreEntry store_class_row;
  UnitActionGrowthStoreEntry store_growth_count;
  UnitActionGrowthClassEntry action_record_class;
  UnitActionGrowthModeEntry global_mode_byte;
  UnitActionGrowthAmountEntry calculate_growth;
  UnitActionGrowthIncrementEntry increment_value;
};

UnitActionGrowthDependencies& unit_action_growth_dependencies() noexcept;
void reset_unit_action_growth_dependencies() noexcept;

// Apply one growth event to the action record selected by the unit record's
// first dword. High action indices override the requested byte mode from the
// fixed 0x004B0770 configuration record. Modes one and two advance the class
// row at +0x2B at their native threshold boundaries, then the event count is
// stored at +0x2C and all seven growth lanes are accumulated in ascending
// order with the complete signed lane result passed to the increment helper.
void __fastcall update_unit_action_growth(
    void* unit_record, void* unused_edx, std::uint32_t mode,
    std::uint32_t growth_count) noexcept;

}  // namespace caocao::native
