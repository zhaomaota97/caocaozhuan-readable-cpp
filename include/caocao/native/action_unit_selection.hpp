#pragma once

#include <cstdint>

namespace caocao::native {

using UnitDirectionStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDirectionCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitDirectionStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t direction) noexcept;
using UnitRelativeDirectionEntry = std::uint8_t(__cdecl*)(
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t diagonal_offset, std::int32_t store_first,
    std::int32_t store_second) noexcept;
using UnitSelectionRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t state) noexcept;

struct UnitDirectionDependencies {
  UnitDirectionStateEntry state_43e320;
  UnitDirectionCoordinateEntry coordinates_403360;
  UnitDirectionStoreEntry store_direction_406670;
};

struct UnitSelectionDependencies {
  UnitRelativeDirectionEntry relative_direction_4351da;
  UnitSelectionRefreshEntry refresh_image_43fd34;
};

UnitDirectionDependencies& unit_direction_dependencies() noexcept;
void reset_unit_direction_dependencies() noexcept;
UnitSelectionDependencies& unit_selection_dependencies() noexcept;
void reset_unit_selection_dependencies() noexcept;

// Native function 0x004351DA. Return the selected record's facing byte for
// equal/sentinel unit pairs, otherwise compare both packed coordinates and
// choose one of the eight native direction values while optionally writing the
// paired direction bytes back to the two unit records.
std::uint8_t __cdecl evaluate_unit_relative_direction_4351da(
    std::uint8_t first_unit, std::uint8_t second_unit,
    std::int32_t diagonal_offset, std::int32_t store_first,
    std::int32_t store_second) noexcept;

// Native function 0x00435829. Evaluate a unit against the selected mode with
// the fixed relative-orientation arguments, then refresh that unit's image to
// state one only when the result is exactly one and to state zero otherwise.
void __cdecl select_unit_action_image_435829(
    std::uint8_t unit, std::uint8_t mode) noexcept;

}  // namespace caocao::native
