#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitPlacementPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitPlacementConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitPlacementByteEntry = std::uint8_t(__fastcall*)(
    const std::uint8_t* record, void* unused_edx) noexcept;
using ActionUnitPlacementPackedWordEntry = std::uint16_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionUnitPlacementNestedValueEntry =
    const std::uint32_t*(__fastcall*)(
        std::uint8_t* record, void* unused_edx,
        std::uint32_t index) noexcept;
using ActionUnitPlacementRecordEntry = std::uint32_t(__cdecl*)(
    std::int16_t identifier, std::uint16_t destination_x,
    std::uint16_t destination_y, std::uint16_t payload_selector) noexcept;
using ActionUnitPlacementRestoreEntry = std::int32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t action,
    std::uint32_t x, std::uint32_t y, std::uint32_t target) noexcept;
using ActionUnitPlacementDialogEntry = std::uint32_t(__cdecl*)(
    std::uint16_t action) noexcept;

struct ActionUnitPlacementCommandDependencies {
  ActionUnitPlacementPackedValueEntry select_value;
  ActionUnitPlacementConfigurationEntry configuration_is_three;
  ActionUnitPlacementByteEntry configuration_byte;
  ActionUnitPlacementPackedWordEntry packed_word;
  ActionUnitPlacementNestedValueEntry nested_value;
  ActionUnitPlacementRecordEntry place_status_record;
  ActionUnitPlacementRestoreEntry restore_action_unit;
  ActionUnitPlacementDialogEntry set_dialog_action_word;
};

ActionUnitPlacementCommandDependencies&
action_unit_placement_command_dependencies() noexcept;
void reset_action_unit_placement_command_dependencies() noexcept;

// Read selectors 0x40, 2, three selector-four values and 0x2B in native order.
// A normalized 0xFFFF mode is zero. Outside mode three, place an existing
// status record with a 0x1000-biased identity and return one only when the
// fixed packed record reports 0x32, otherwise return two. In mode three, mode
// zero restores the selected identity; mode one resolves a nested action-id
// value when configuration type two matches; all missing identities return zero.
std::uint32_t __cdecl dispatch_action_unit_placement_command(
    void* command) noexcept;

}  // namespace caocao::native
