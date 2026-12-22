#pragma once

#include <cstdint>

namespace caocao::native {

using RegionCommitInitializeEntry = std::uintptr_t (__fastcall*)(
    void* object) noexcept;
using RegionCommitDimensionEntry = std::uint8_t (__cdecl*)() noexcept;
using RegionCommitOccupantEntry = std::uint8_t (__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using RegionCommitRecordEntry = const void* (__cdecl*)(
    std::uint8_t unit_index) noexcept;
using RegionCommitRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RegionCommitRecordValueEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using RegionCommitSelectionEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t identity,
    std::uint32_t selector, std::uint32_t configuration_identity,
    std::uint32_t x, std::uint32_t y) noexcept;

struct ActionUnitRegionCommitDependencies {
  RegionCommitInitializeEntry initialize_position;
  RegionCommitDimensionEntry map_width;
  RegionCommitDimensionEntry map_height;
  RegionCommitOccupantEntry occupant;
  RegionCommitRecordEntry unit_record;
  RegionCommitRecordByteEntry configuration;
  RegionCommitRecordByteEntry unit_state;
  RegionCommitRecordValueEntry unit_identity;
  RegionCommitSelectionEntry commit_selection;
};

ActionUnitRegionCommitDependencies&
action_unit_region_commit_dependencies() noexcept;
void reset_action_unit_region_commit_dependencies() noexcept;

// Native function 0x00459E79. Clamp an inclusive map region, scan rows and then
// columns, filter configured units by state selectors 0..6, and submit every
// match through 0x00459D8B with the selection payload and unchanged arguments.
void __fastcall commit_action_units_in_region(
    void* receiver, void* unused_edx, std::uint32_t x_start,
    std::uint32_t y_start, std::uint32_t x_end, std::uint32_t y_end,
    std::uint32_t state_selector, std::uint32_t commit_selector,
    std::uint32_t configuration_identity, std::uint32_t x,
    std::uint32_t y) noexcept;

}  // namespace caocao::native
