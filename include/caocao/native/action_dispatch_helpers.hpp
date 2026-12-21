#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitCoordinatesEntry = const std::uint8_t* (__cdecl*)(
    const void* record) noexcept;
using ActionTileCodeEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionPredicateEntry = std::uint32_t (__cdecl*)(
    std::uint32_t value) noexcept;
using ActionRecordUpdateEntry = void (__fastcall*)(
    std::uint8_t* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRecordValueEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionListRefreshEntry = void (__cdecl*)(
    std::uint32_t action_index) noexcept;
using ActionTargetRangeEntry = std::uint8_t (__cdecl*)(
    std::uint8_t action, std::uint32_t target) noexcept;
using ActionRangeBranchEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionDirectionStateEntry = void (__fastcall*)(
    void* record, void* unused_edx, std::uint8_t index,
    std::int32_t enabled) noexcept;

struct ActionDispatchHelperDependencies {
  ActionUnitCoordinatesEntry unit_coordinates_403360;
  ActionTileCodeEntry tile_action_code_435991;
  ActionPredicateEntry first_range_420ab6;
  ActionPredicateEntry editable_key_420b17;
  ActionPredicateEntry second_range_420b42;
  ActionPredicateEntry selection_key_420b98;
  ActionRecordUpdateEntry set_record_bits_4066c0;
  ActionRecordUpdateEntry clear_record_bits_418da0;
  ActionRecordValueEntry record_action_index_45f670;
  ActionListRefreshEntry refresh_action_selection_479a01;
  ActionTargetRangeEntry target_range_420bbd;
  ActionRangeBranchEntry range_branch_43ffed;
  ActionDirectionStateEntry direction_state_43f98e;
};

ActionDispatchHelperDependencies& action_dispatch_helper_dependencies() noexcept;
void reset_action_dispatch_helper_dependencies() noexcept;

// Native function 0x0042097A. Select the fixed unit record by the low byte of
// the second argument, read its coordinate pair, resolve the tile action code,
// and test that code against one of four five-entry action groups. Unknown
// outer actions return one without reading a unit or tile.
std::uint32_t __cdecl action_condition_matches_42097a(
    std::uint32_t action, std::uint32_t unit_index) noexcept;

// Native function 0x00420E25. Apply the exact action-code mask to record byte
// 0x1E for the selected low-byte unit index, then forward the record's dword
// action index through the fixed action-list refresh path. All actions outside
// the listed switch entries skip the record mutation but still refresh.
void __cdecl apply_action_properties_420e25(
    std::uint32_t action, std::uint32_t unit_index) noexcept;

// Native function 0x00420CB2. Call the already reconstructed target-range
// selector, apply the exact direction-state branch for action low bytes 0x17
// through 0x38, and refresh the selected unit record's action index. The range
// result is intentionally stored by the original caller but never consumed.
void __cdecl apply_action_direction_420cb2(
    std::uint32_t action, std::uint32_t unit_index) noexcept;

}  // namespace caocao::native
