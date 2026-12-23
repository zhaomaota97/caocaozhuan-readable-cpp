#pragma once

#include <cstdint>

namespace caocao::native {

using RegionResetPackedValueEntry = std::uint32_t(__fastcall*)(
    void* command, void* unused_edx, std::uint32_t selector) noexcept;
using RegionResetNoArgumentEntry = std::uint32_t(__cdecl*)() noexcept;
using RegionResetIdentityEntry = std::uint32_t(__fastcall*)(
    const void* identity_holder, void* unused_edx) noexcept;
using RegionResetSingleEntry = std::uint32_t(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept;
using RegionResetRegionEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t first,
    std::uint32_t second) noexcept;

struct ActionRegionResetCommandDependencies {
  RegionResetPackedValueEntry select_value;
  RegionResetNoArgumentEntry configuration_is_three;
  RegionResetIdentityEntry validate_identity;
  RegionResetSingleEntry reset_single_unit;
  RegionResetRegionEntry reset_unit_region;
};

ActionRegionResetCommandDependencies&
action_region_reset_command_dependencies() noexcept;
void reset_action_region_reset_command_dependencies() noexcept;

// Read selectors 0x2C, 2, four selector-4 dwords, 3 and 0x26 in native order.
// Return five at the first low-word 0x8000 or complete-dword 0x80000000
// sentinel. A selector-0x26 0xFFFF is normalized to zero before the mode-three
// predicate. Mode zero resets one low-word identity, resolving the synthetic
// 0x400..0x402 range through the fixed holder; any other mode resets the byte
// rectangle with a 0xFFFF-to-six state fallback. Completed paths return one.
std::uint32_t __cdecl dispatch_action_region_reset_command(
    void* command) noexcept;

}  // namespace caocao::native
