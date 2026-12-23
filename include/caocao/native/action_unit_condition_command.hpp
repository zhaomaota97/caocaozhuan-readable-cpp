#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitConditionPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitConditionModeEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitConditionIdentityEntry = std::uint32_t(__fastcall*)(
    const void* holder, void* unused_edx) noexcept;
using ActionUnitConditionStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using ActionUnitConditionCopyEntry = std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx, std::uint8_t* output,
    std::uint32_t index) noexcept;
using ActionUnitConditionEvaluateEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t condition) noexcept;
using ActionUnitConditionFindUnitEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* record, void* unused_edx) noexcept;
using ActionUnitConditionRecordEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;
using ActionUnitConditionRefreshEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionUnitConditionCommandDependencies {
  ActionUnitConditionPackedValueEntry select_value;
  ActionUnitConditionModeEntry configuration_is_three;
  ActionUnitConditionIdentityEntry validate_identity;
  ActionUnitConditionStoreEntry store_condition_selector;
  ActionUnitConditionCopyEntry copy_condition;
  ActionUnitConditionEvaluateEntry evaluate_condition;
  ActionUnitConditionStoreEntry clear_condition;
  ActionUnitConditionFindUnitEntry find_unit;
  ActionUnitConditionRecordEntry prepare_movement_image;
  ActionUnitConditionRecordEntry refresh_action_map;
  ActionUnitConditionRefreshEntry refresh_selection;
};

ActionUnitConditionCommandDependencies&
action_unit_condition_command_dependencies() noexcept;
void reset_action_unit_condition_command_dependencies() noexcept;

// Parse selector 2 and selector 3 as low words in native order. In mode three,
// synthetic identities 0x400..0x402 resolve through the fixed holder. For an
// action index below 0x200, write the selector-three low byte to record +0x2B,
// copy and evaluate all three condition triples, clear each failing triple,
// repeat the mode-three check, and refresh the matching configuration record
// before refreshing the selected action. Sentinels return five. Indices at or
// above 0x200 return one without touching or refreshing any action record.
std::uint32_t __cdecl dispatch_action_unit_condition_command(
    void* command) noexcept;

}  // namespace caocao::native
