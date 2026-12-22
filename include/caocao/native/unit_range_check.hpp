#pragma once

#include <cstdint>

namespace caocao::native {

using UnitRangeStatusEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitRangeGlobalEntry = std::uint8_t(__cdecl*)() noexcept;
using UnitRangeCoordinateEntry = const std::uint8_t*(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitRangeExpandEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t mode, std::uint8_t flags, std::uint8_t blocked) noexcept;

struct UnitRangeCheckDependencies {
  UnitRangeStatusEntry status_unit_range_check_dependencies;
  UnitRangeGlobalEntry global_flags;
  UnitRangeGlobalEntry default_result;
  UnitRangeCoordinateEntry coordinates_render_campaign_transition_second_page;
  UnitRangeExpandEntry expand_range;
};

UnitRangeCheckDependencies& unit_range_check_dependencies() noexcept;
void reset_unit_range_check_dependencies() noexcept;

// Native function 0x0043E273. Return the global fallback unless the selected
// unit's status is seven or global flag 0x04 is set. Those paths expand the
// record's current coordinate with the requested mode/flags and accept the
// destination unless expansion returns the native 0xFF sentinel.
std::uint8_t __cdecl validate_unit_range_destination(
    std::uint32_t unit_index, std::uint8_t mode,
    std::uint8_t flags) noexcept;

}  // namespace caocao::native
