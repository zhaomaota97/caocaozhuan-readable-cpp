#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitProgressPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitProgressConfigurationEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitProgressIdentityEntry = std::uint32_t(__fastcall*)(
    const void* holder, void* unused_edx) noexcept;
using ActionUnitProgressFindUnitEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* record, void* unused_edx) noexcept;
using ActionUnitProgressFieldEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionUnitProgressGrowEntry = std::uint8_t(__fastcall*)(
    void* record, void* unused_edx, std::uint8_t amount,
    std::int32_t rebuild) noexcept;
using ActionUnitProgressCapEntry = void(__fastcall*)(
    std::uint32_t* configuration_record, void* unused_edx,
    std::uint32_t limit) noexcept;
using ActionUnitProgressRefreshEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionUnitProgressCommandDependencies {
  ActionUnitProgressPackedValueEntry select_value;
  ActionUnitProgressConfigurationEntry configuration_is_three;
  ActionUnitProgressIdentityEntry validate_identity;
  ActionUnitProgressFindUnitEntry find_unit;
  ActionUnitProgressFieldEntry configuration_field_10;
  ActionUnitProgressFieldEntry action_x;
  ActionUnitProgressFieldEntry action_y;
  ActionUnitProgressGrowEntry grow_progress;
  ActionUnitProgressCapEntry apply_cap_500;
  ActionUnitProgressCapEntry apply_cap_250;
  ActionUnitProgressRefreshEntry refresh_selection;
};

ActionUnitProgressCommandDependencies&
action_unit_progress_command_dependencies() noexcept;
void reset_action_unit_progress_command_dependencies() noexcept;

// Read selector 2 and selector 4 in native order. In mode three, resolve
// synthetic identities 0x400..0x402, look up the unit by the action identity,
// compare its configuration +0x10 value with the action X score, add the
// byte-truncated amount, and copy the refreshed X/Y scores into the matching
// configuration only when the pre-growth class values matched. Every surviving
// path refreshes the selected action and returns one; sentinels return five.
std::uint32_t __cdecl dispatch_action_unit_progress_command(
    void* command) noexcept;

}  // namespace caocao::native
