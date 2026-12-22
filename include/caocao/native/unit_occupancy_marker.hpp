#pragma once

#include <cstdint>

namespace caocao::native {

using UnitOccupancyStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitOccupancyLookupEntry = std::uintptr_t(__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t first_index, std::uint32_t count) noexcept;

struct UnitOccupancyMarkerDependencies {
  UnitOccupancyStateEntry record_state;
  UnitOccupancyLookupEntry lookup_container;
};

UnitOccupancyMarkerDependencies&
unit_occupancy_marker_dependencies() noexcept;
void reset_unit_occupancy_marker_dependencies() noexcept;

// Native function 0x00435900. Resolve an absent-state unit slot, then write
// its byte marker into the fixed 0x4AEB38 layer at 0xC80 plus the map-cell
// offset. Values above 0x72 and units whose configuration byte is three map
// to 0xFF. The cell multiplication and address addition use 32-bit wrap.
void __cdecl write_unit_occupancy_marker(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept;

}  // namespace caocao::native
