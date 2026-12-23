#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <cstdint>

namespace caocao::native {

using RouteRangeEntry = std::uint8_t(__fastcall*)(
    void* object, void* unused_edx, const std::uint8_t* start,
    std::uint32_t budget, std::uint32_t flags,
    std::uint8_t reference_x, std::uint8_t reference_y,
    std::int32_t adjacency_mode) noexcept;
using RoutePathEntry = std::uint8_t*(__fastcall*)(
    const void* object, void* unused_edx, const std::uint8_t* target,
    const std::uint8_t* start, std::uint8_t budget,
    std::uint8_t finalize_mode) noexcept;
using RouteRecordEntry = std::uint8_t*(__cdecl*)(
    std::uint32_t index) noexcept;
using RouteActivityEntry = void(__cdecl*)(std::uint8_t value) noexcept;

struct ActionRouteRestoreDependencies {
  RouteRangeEntry range;
  RoutePathEntry path;
  RouteRecordEntry unit_record;
  RouteActivityEntry mark_activity;
  ActionRangeSelectionState& (*selection_state)() noexcept;
};

ActionRouteRestoreDependencies&
action_route_restore_dependencies() noexcept;
void reset_action_route_restore_dependencies() noexcept;

// Rebuild the movement/action route for the unit from its current coordinate.
// A directly reachable route marks activity and requests the final range pass.
// Otherwise a second whole-range probe locates a compatible unit, checks the
// two target-relation passes, builds the native path and finishes the route.
// If no compatible unit exists, the selected coordinate becomes the unit's
// current coordinate and no route is committed.
void __fastcall restore_action_route(
    void* unit, void* unused_edx, std::uint8_t budget) noexcept;

}  // namespace caocao::native
