#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

struct MapOutlineState {
  std::array<std::uint8_t, 0x1B85> prefix{};
  std::uint8_t pattern;
  std::uint8_t x;
  std::uint8_t y;
};

static_assert(offsetof(MapOutlineState, pattern) == 0x1B85);
static_assert(offsetof(MapOutlineState, x) == 0x1B86);
static_assert(offsetof(MapOutlineState, y) == 0x1B87);

using MapMarkerClearEntry = void(__cdecl*)() noexcept;
using MapOutlineApplyEntry = void(__fastcall*)(
    const MapOutlineState*, void*, std::uint32_t) noexcept;

struct MapMarkerEntryDependencies {
  MapMarkerClearEntry clear_marker_buffer;
  MapOutlineApplyEntry apply_outline_452898;
};

MapMarkerEntryDependencies& map_marker_entry_dependencies() noexcept;
void reset_map_marker_entry_dependencies() noexcept;

// Native function 0x00452898. Mark the original map-outline pattern selected
// by object byte +0x1B85, optionally including the center byte coordinate.
void __fastcall mark_map_outline_452898(
    const MapOutlineState* state, void* unused_edx,
    std::uint32_t include_center) noexcept;

// Native function 0x004539DC. Store the selector, copy the low coordinate
// pair, clear the 0x640-byte marker buffer and apply the outline unless the
// selector is 0xFF.
void __fastcall set_map_outline_4539dc(
    MapOutlineState* state, void* unused_edx, std::uint32_t packed_position,
    std::uint32_t pattern, std::uint32_t include_center) noexcept;

// Native function 0x00453A40. Clear the marker buffer and mark a unit's current
// byte coordinate with selector zero, or publish the disabled-selector value
// 0xFF for unit byte 0xFF.
void __fastcall mark_unit_outline_453a40(
    MapOutlineState* state, void* unused_edx, std::uint32_t unit) noexcept;

}  // namespace caocao::native
