#pragma once

#include <cstdint>

namespace caocao::native {

using RegionUnitInitializeEntry = std::uintptr_t (__fastcall*)(
    void* object) noexcept;
using RegionUnitDimensionEntry = std::uint8_t (__cdecl*)() noexcept;
using RegionUnitOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using RegionUnitRecordEntry = const void* (__cdecl*)(
    std::uint8_t unit_index) noexcept;
using RegionUnitRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RegionUnitRecordValueEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RegionUnitResetEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t first, std::uint32_t second) noexcept;

struct ActionUnitRegionResetDependencies {
  RegionUnitInitializeEntry initialize_position;
  RegionUnitDimensionEntry map_width;
  RegionUnitDimensionEntry map_height;
  RegionUnitOccupantEntry occupant;
  RegionUnitRecordEntry unit_record;
  RegionUnitRecordByteEntry configuration;
  RegionUnitRecordByteEntry unit_state;
  RegionUnitRecordValueEntry unit_identity;
  RegionUnitResetEntry reset_unit_state;
};

ActionUnitRegionResetDependencies&
action_unit_region_reset_dependencies() noexcept;
void reset_action_unit_region_reset_dependencies() noexcept;

// Native function 0x0045A80F. Clamp both inclusive region end points to the
// byte map bounds, scan rows and then columns, and reset every configured unit
// whose state passes the selected 0..6 filter through 0x0045A7B7.
void __fastcall reset_action_units_in_region(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t first,
    std::uint32_t second) noexcept;

}  // namespace caocao::native
