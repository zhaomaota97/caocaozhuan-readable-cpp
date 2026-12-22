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
  UnitRangeStatusEntry status_425ad0;
  UnitRangeGlobalEntry global_flags_4b4230;
  UnitRangeGlobalEntry default_result_4b2c28;
  UnitRangeCoordinateEntry coordinates_403360;
  UnitRangeExpandEntry expand_range_436586;
};

UnitRangeCheckDependencies& unit_range_check_dependencies() noexcept;
void reset_unit_range_check_dependencies() noexcept;

// Native function 0x0043E273. Return the global fallback unless the selected
// unit's status is seven or global flag 0x04 is set. Those paths expand the
// record's current coordinate with the requested mode/flags and accept the
// destination unless expansion returns the native 0xFF sentinel.
std::uint8_t __cdecl validate_unit_range_destination_43e273(
    std::uint32_t unit_index, std::uint8_t mode,
    std::uint8_t flags) noexcept;

}  // namespace caocao::native
