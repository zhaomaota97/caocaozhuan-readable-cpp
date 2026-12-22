#pragma once

#include <cstdint>

namespace caocao::native {

using UnitActionRefreshModeEntry = std::uint8_t(__fastcall*)(const void* unit, void* unused_edx) noexcept;
using UnitActionRefreshMaskEntry = void(__fastcall*)(void* unit, void* unused_edx, std::uint32_t mask) noexcept;
using UnitActionRefreshIndexEntry = std::uint32_t(__fastcall*)(const void* unit, void* unused_edx) noexcept;
using UnitActionRefreshScoreEntry = std::uint32_t(__fastcall*)(const void* action_record, void* unused_edx) noexcept;
using UnitActionRefreshCapEntry = void(__fastcall*)(void* unit, void* unused_edx, std::uint32_t limit) noexcept;
using UnitActionRefreshMapEntry = void(__fastcall*)(void* receiver, void* unused_edx) noexcept;

struct UnitActionRefreshDependencies {
  UnitActionRefreshModeEntry configuration_mode;
  UnitActionRefreshMaskEntry clear_action_bits;
  UnitActionRefreshMaskEntry clear_status_bits;
  UnitActionRefreshIndexEntry action_index;
  UnitActionRefreshScoreEntry action_score;
  UnitActionRefreshCapEntry apply_score_cap;
  UnitActionRefreshMapEntry refresh_map_region;
  UnitActionRefreshMapEntry rebuild_map_render;
};

UnitActionRefreshDependencies& unit_action_refresh_dependencies() noexcept;
void reset_unit_action_refresh_dependencies() noexcept;

// Scan the 115 unit records in ascending index order. For each record whose
// configuration byte is two, clear action bits 1..2 and status bits 1..4,
// evaluate the selected action record's score cap, and apply that cap to the
// unit. Refresh the complete map region and rebuild the map render afterward.
std::uint32_t __cdecl refresh_configured_unit_actions_and_map() noexcept;

}  // namespace caocao::native
