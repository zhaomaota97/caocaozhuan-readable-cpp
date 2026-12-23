#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitResetPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using ActionUnitResetNoArgumentEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionUnitResetClearStatusEntry = std::uint32_t(__cdecl*)(
    std::int16_t identifier) noexcept;
using ActionUnitResetIdentityEntry = std::uint32_t(__fastcall*)(
    const void* identity_holder, void* unused_edx) noexcept;
using ActionUnitResetSingleEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept;
using ActionUnitResetRegionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t first,
    std::uint32_t second) noexcept;

struct ActionUnitResetCommandDependencies {
  ActionUnitResetPackedValueEntry select_value;
  ActionUnitResetNoArgumentEntry configuration_is_three;
  ActionUnitResetClearStatusEntry clear_status_record;
  ActionUnitResetIdentityEntry validate_identity;
  ActionUnitResetSingleEntry reset_single_unit;
  ActionUnitResetRegionEntry reset_unit_region;
};

ActionUnitResetCommandDependencies&
action_unit_reset_command_dependencies() noexcept;
void reset_action_unit_reset_command_dependencies() noexcept;

// Read selectors 0x2C, 2, four value dwords and 3 in native order. Outside
// mode three, clear the 0x1000-biased status record. In mode three, selector
// 0x2C zero resets one resolved identity (including synthetic 0x400..0x402),
// while nonzero selects a byte-coordinate region with a 0xFFFF-to-six state
// fallback. All successful paths return one; sentinels return five.
std::uint32_t __cdecl dispatch_action_unit_reset_command(
    void* command) noexcept;

}  // namespace caocao::native
