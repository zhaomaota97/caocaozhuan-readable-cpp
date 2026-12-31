#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace caocao::native {

// The native action-selection bytes around 0x004B2C20. Fields are named by
// their recovered role; the untouched gaps are still present because callers
// and diagnostics compare the complete fixed region.
struct ActionRangeSelectionState {
  std::array<std::uint8_t, 2> selected_coordinate;
  std::uint8_t reserved_02[2];
  std::uint8_t action_scope_flag;
  std::uint8_t reserved_05[3];
  std::uint8_t matched_candidate;
  std::uint8_t reserved_09[3];
  std::uint8_t aggregate_candidate;
  std::uint8_t reserved_0d[3];
  std::uint8_t extension_candidate;
  std::uint8_t reserved_11[7];
  std::array<std::uint8_t, 2> boundary_coordinate;
  std::uint8_t reserved_1a[6];
  std::uint8_t aggregate_action;
  std::uint8_t reserved_21[3];
  std::uint8_t chosen_action;
  std::uint8_t reserved_25[7];
  std::uint8_t max_score;
};

static_assert(offsetof(ActionRangeSelectionState, action_scope_flag) == 0x04);
static_assert(offsetof(ActionRangeSelectionState, matched_candidate) == 0x08);
static_assert(offsetof(ActionRangeSelectionState, aggregate_candidate) == 0x0C);
static_assert(offsetof(ActionRangeSelectionState, extension_candidate) == 0x10);
static_assert(offsetof(ActionRangeSelectionState, boundary_coordinate) == 0x18);
static_assert(offsetof(ActionRangeSelectionState, aggregate_action) == 0x20);
static_assert(offsetof(ActionRangeSelectionState, chosen_action) == 0x24);
static_assert(offsetof(ActionRangeSelectionState, max_score) == 0x2C);

// The complete native action-selection region is shared by range propagation,
// route restoration and the action panel. Keep one process-wide instance so
// those recovered routines preserve the original mutation order.
ActionRangeSelectionState& action_range_selection_state() noexcept;
void reset_action_range_selection_state() noexcept;

using ActionRangeVariantEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* object, void* unused_edx) noexcept;
using ActionRangeExpandEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates, std::uint32_t mode,
    std::uint8_t flags, std::uint8_t blocked) noexcept;
using ActionRangeCandidateListEntry = const std::uint8_t*(__cdecl*)() noexcept;
using ActionRangeCandidateScoreEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::uint8_t candidate,
    std::uint32_t packed_coordinate) noexcept;
using ActionRangeTileCodeEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionRangeEqualEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* left, const std::uint8_t* right) noexcept;
using ActionRangeMaskEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx, std::uint32_t mask) noexcept;
using ActionRangeBranchEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionRangeBitEntry = std::uint8_t(__cdecl*)(
    const void* object, std::uint32_t mask) noexcept;
using ActionRangeAggregateEntry = std::uint8_t(__fastcall*)(
    void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;
using ActionRangeTileBonusEntry = std::int32_t(__fastcall*)(
    const void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;
using ActionRangeBlockEntry = std::uint8_t*(__cdecl*)() noexcept;
using ActionRangeDimensionEntry = std::uint8_t(__cdecl*)() noexcept;

struct ActionRangeExtensionDependencies {
  ActionRangeVariantEntry variant;
  ActionRangeExpandEntry expand;
  ActionRangeCandidateListEntry candidates;
  ActionRangeCandidateScoreEntry score;
  ActionRangeSelectionState* state;
};

ActionRangeExtensionDependencies&
action_range_extension_dependencies() noexcept;
void reset_action_range_extension_dependencies() noexcept;

// Expand the candidate list and retain the highest scored candidate, storing
// that unit index in the extension-candidate field.
std::uint8_t __fastcall action_range_extension_score(
    void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;

struct ActionRangeBonusDependencies {
  ActionRangeBlockEntry block_buffer;
  ActionRangeBlockEntry action_map_buffer;
  ActionRangeDimensionEntry map_width;
  ActionRangeTileCodeEntry tile_code;
  ActionRangeEqualEntry equal;
  ActionRangeMaskEntry mask;
  ActionRangeBranchEntry branch;
  std::uint8_t(__fastcall* extension_score)(
      void* object, void* unused_edx,
      const std::uint8_t* coordinates) noexcept;
  ActionRangeBitEntry test_bits;
  ActionRangeAggregateEntry aggregate;
  ActionRangeTileBonusEntry tile_bonus;
  ActionRangeSelectionState* state;
};

ActionRangeBonusDependencies& action_range_bonus_dependencies() noexcept;
void reset_action_range_bonus_dependencies() noexcept;

// Add extension and candidate scores to one traversed tile, apply terrain and
// start-tile adjustments, and update the best-action selection when this tile
// has the strongest score so far.
void __fastcall apply_action_range_tile_bonus(
    void* object, void* unused_edx,
    const std::uint8_t* coordinates) noexcept;

}  // namespace caocao::native
