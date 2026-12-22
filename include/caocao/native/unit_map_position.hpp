#pragma once

#include <cstdint>

namespace caocao::native {

using UnitMapStateEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitMapStoreByteEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using UnitMapImageEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t state) noexcept;
using UnitMapPairStoreEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* output, std::uint32_t x, std::uint32_t y) noexcept;
using UnitMapActionClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using UnitMapCandidateEntry = std::uint16_t*(__cdecl*)(
    std::uint16_t* output, std::uint32_t packed_coordinate,
    std::uint32_t action_class) noexcept;
using UnitMapPairCopyEntry = std::uint8_t*(__cdecl*)(
    std::uint8_t* destination, const std::uint8_t* source) noexcept;
using UnitMapMarkerEntry = void(__cdecl*)(
    const std::uint8_t* coordinate, std::uint8_t unit_index) noexcept;
using UnitMapRefreshEntry = void(__fastcall*)(
    void* record, void* unused_edx) noexcept;

struct UnitMapPositionDependencies {
  UnitMapStateEntry state;
  UnitMapStoreByteEntry store_state;
  UnitMapImageEntry refresh_image;
  UnitMapPairStoreEntry store_pair;
  UnitMapActionClassEntry action_class;
  UnitMapCandidateEntry nearest_candidate;
  UnitMapPairCopyEntry copy_pair;
  UnitMapMarkerEntry write_occupancy;
  UnitMapRefreshEntry refresh_action_map;
};

UnitMapPositionDependencies& unit_map_position_dependencies() noexcept;
void reset_unit_map_position_dependencies() noexcept;

// Place or move a configured unit on the map.
// State one first requests its next image and searches for a nearby compatible
// tile with the supplied state value; state two clears the old occupancy
// marker. Both paths then write the visible cell, write the unit occupancy
// marker and refresh the action map. A nonzero final flag returns one without
// changing the record or invoking any helper.
std::uint32_t __fastcall apply_unit_map_position(
    void* record, void* unused_edx, std::uint8_t x, std::uint8_t y,
    std::uint32_t image_state, std::uint32_t skip_state_update) noexcept;

}  // namespace caocao::native
