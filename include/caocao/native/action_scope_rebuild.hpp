#pragma once

#include <caocao/native/action_range_scoring.hpp>

#include <cstdint>

namespace caocao::native {

using ActionScopeVariantEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* unit, void* variant_marker) noexcept;
using ActionScopeDimensionEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionScopeClearTableEntry = void(__cdecl*)(
    std::uint32_t table, std::uint32_t count, std::uint8_t value) noexcept;
using ActionScopeUnitRecordEntry = const std::uint8_t*(__cdecl*)(
    std::uint32_t index) noexcept;
using ActionScopeUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit, void* unused_edx) noexcept;
using ActionScopeExpandEntry = std::uint8_t(__fastcall*)(
    void* unit, void* unused_edx, const std::uint8_t* coordinate,
    std::uint32_t selection, std::uint8_t flags,
    std::uint8_t blocked) noexcept;
using ActionScopeAffordableEntry = std::uint8_t(__fastcall*)(
    const std::uint32_t* unit, void* unused_edx) noexcept;
using ActionScopeTileActionEntry = std::uint32_t(__cdecl*)(
    const std::uint8_t* coordinate) noexcept;
using ActionScopeAccumulateEntry = void(__cdecl*)(
    std::uint32_t linear_index, std::uint8_t delta) noexcept;

struct ActionScopeRebuildDependencies {
  ActionScopeVariantEntry variant;
  ActionScopeDimensionEntry map_width;
  ActionScopeDimensionEntry map_height;
  ActionScopeClearTableEntry clear_table;
  ActionScopeUnitRecordEntry unit_record;
  ActionScopeUnitByteEntry unit_group;
  ActionScopeUnitByteEntry configuration;
  ActionScopeExpandEntry expand;
  ActionScopeAffordableEntry affordable;
  ActionScopeUnitByteEntry status;
  ActionScopeTileActionEntry tile_action;
  ActionScopeAccumulateEntry accumulate;
  ActionRangeSelectionState& (*selection_state)() noexcept;
};

ActionScopeRebuildDependencies&
action_scope_rebuild_dependencies() noexcept;
void reset_action_scope_rebuild_dependencies() noexcept;

// Clear both action-map tables, let the opposite-group configured units seed
// their range shapes, apply the action selection's tile accumulator, then
// reset every selected-action field in native order. The recovered entry
// consumes one caller-owned stack word. Recovered callers pass 0xFF, but the
// implementation never reads the value; the callee removes it with `ret 4`.
// EDX remains an independent register and is forwarded only to dependency
// probes that verify undefined-register independence.
void __fastcall rebuild_action_scope(
    void* unit, void* unused_edx, std::uint32_t ignored_stack_word) noexcept;

}  // namespace caocao::native
