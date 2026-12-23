#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <cstdint>

namespace caocao::native {

using ActionMoveCommitByteEntry = std::uint8_t(__fastcall*)(const void*, void*) noexcept;
using ActionMoveCommitMaskEntry = std::uint32_t(__fastcall*)(const void*, void*, std::uint32_t) noexcept;
using ActionMoveCommitPathEntry = std::uint8_t*(__fastcall*)(const void*, void*, const std::uint8_t*, const std::uint8_t*, std::uint8_t, std::uint8_t) noexcept;
using ActionMoveCommitNeighborEntry = const std::uint8_t*(__cdecl*)(const std::uint8_t*, std::uint32_t) noexcept;
using ActionMoveCommitEqualEntry = std::uint32_t(__cdecl*)(const std::uint8_t*, const std::uint8_t*) noexcept;
using ActionMoveCommitPanelEntry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t, std::uint8_t) noexcept;
using ActionMoveCommitOriginEntry = void(__fastcall*)(void*, void*, std::uint8_t, std::uint8_t) noexcept;
using ActionMoveCommitMethodEntry = void(__fastcall*)(void*, void*) noexcept;
using ActionMoveCommitAdvanceEntry = void(__fastcall*)(void*, void*, std::uint8_t) noexcept;
using ActionMoveCommitBitsEntry = void(__fastcall*)(void*, std::uint32_t) noexcept;
using ActionMoveCommitRefreshEntry = std::uint32_t(__fastcall*)(void*, void*) noexcept;

struct ActionMoveCommitDependencies {
  ActionMoveCommitByteEntry configuration_type;
  ActionRangeSelectionState& (*selection_state)() noexcept;
  ActionMoveCommitMaskEntry mask_is_set;
  ActionMoveCommitEqualEntry coordinates_equal;
  ActionMoveCommitPathEntry search_path;
  ActionMoveCommitNeighborEntry neighbor;
  ActionMoveCommitPanelEntry update_panel;
  ActionMoveCommitOriginEntry center_camera;
  ActionMoveCommitMethodEntry begin_move;
  ActionMoveCommitAdvanceEntry advance_tile;
  ActionMoveCommitBitsEntry set_bits;
  ActionMoveCommitRefreshEntry refresh_record;
  ActionMoveCommitMethodEntry refresh_map;
};

ActionMoveCommitDependencies& action_move_commit_dependencies() noexcept;
void reset_action_move_commit_dependencies() noexcept;

// Commit the selected route for an idle, configured unit. The native routine
// walks the recovered path, renders every tile transition before copying the
// next coordinate, restores the non-scrolling flags and repaints the map.
void __fastcall commit_selected_action_route(void* unit, void* unused_edx) noexcept;

}  // namespace caocao::native
