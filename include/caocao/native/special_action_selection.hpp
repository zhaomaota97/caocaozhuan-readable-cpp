#pragma once

#include <cstdint>

namespace caocao::native {

using SpecialActionUnitEntry = void (__fastcall*)(void* unit, void* unused_edx) noexcept;
using SpecialActionModeEntry = std::uint8_t (__fastcall*)(void* unit, void* unused_edx) noexcept;
using SpecialActionRangeEntry = std::uint8_t (__fastcall*)(
    void* map, void* unused_edx, std::uint32_t unit_index, std::uint32_t mode,
    std::uint32_t friendly_only, std::uint32_t sentinel) noexcept;
using SpecialActionPairEntry = void (__cdecl*)(
    std::uint8_t unit_index, std::uint8_t selection) noexcept;
using SpecialActionSelectionEntry = void (__fastcall*)(
    void* table, void* unused_edx, std::uint8_t unit_index, std::uint8_t selection) noexcept;
using SpecialActionAvailableEntry = std::uint32_t (__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using SpecialActionMarkerEntry = std::uint32_t (__fastcall*)(
    const void* action_record, void* unused_edx, char marker) noexcept;
using SpecialActionBufferEntry = void* (__fastcall*)(
    void* container, void* unused_edx, std::uint32_t offset,
    std::uint32_t secondary, std::uint32_t alignment) noexcept;
using SpecialActionFillEntry = void (__cdecl*)(
    void* buffer, std::uint32_t length, std::uint8_t value) noexcept;
using SpecialActionClickEntry = std::uint8_t (__fastcall*)(
    void* unit, void* unused_edx, const std::uint8_t* coordinate,
    std::uint32_t mode, std::uint32_t selection_mode, std::uint32_t flag) noexcept;
using SpecialActionMaskEntry = void (__fastcall*)(
    void* unit, void* unused_edx, std::uint32_t mask) noexcept;
using SpecialActionMapEntry = void (__fastcall*)(void* map, void* unused_edx) noexcept;

struct SpecialActionSelectionDependencies {
  SpecialActionUnitEntry prepare;
  SpecialActionModeEntry read_mode;
  SpecialActionRangeEntry select_range;
  SpecialActionPairEntry set_selection;
  SpecialActionSelectionEntry apply_selection;
  SpecialActionAvailableEntry is_available;
  SpecialActionMarkerEntry has_marker;
  SpecialActionBufferEntry resolve_selection_buffer;
  SpecialActionFillEntry fill_selection_map;
  SpecialActionClickEntry click;
  SpecialActionMaskEntry set_mask;
  SpecialActionMapEntry refresh_map;
};

SpecialActionSelectionDependencies& special_action_selection_dependencies() noexcept;
void reset_special_action_selection_dependencies() noexcept;

// Restore the native special-action selection flow, including the availability
// gate, the optional second click after a period-marker check, and the final
// branch mask and map refresh.
void __fastcall run_special_action_selection(void* unit, void* unused_edx) noexcept;

}  // namespace caocao::native
