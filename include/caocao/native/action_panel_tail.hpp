#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelTailGlobalEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionPanelTailSetGlobalEntry = void(__cdecl*)(
    std::uint32_t value) noexcept;
using ActionPanelTailRecordDwordEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelTailMarkerEntry = std::uint32_t(__fastcall*)(
    void* record, void* unused_edx, std::int32_t marker) noexcept;
using ActionPanelTailCoordinateEntry = std::uintptr_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelTailCopyEntry = std::uint8_t*(__fastcall*)(
    std::uint8_t* destination, void* unused_edx,
    const std::uint8_t* source) noexcept;
using ActionPanelTailVariantEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionPanelTailSelectedEntry = void(__cdecl*)(std::uint8_t value) noexcept;
using ActionPanelTailMaskEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, std::uint32_t mask) noexcept;
using ActionPanelTailRangeEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx, const std::uint8_t* coordinates,
    std::uint32_t variant, std::uint8_t flags,
    std::uint8_t blocked) noexcept;
using ActionPanelTailSelectionEntry = void(__cdecl*)(
    std::uint8_t unit, std::uint8_t mode) noexcept;
using ActionPanelTailRunEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t unit,
    std::uint8_t mode) noexcept;

struct ActionPanelTailDependencies {
  ActionPanelTailGlobalEntry read_global_action_panel_tail_dependencies;
  ActionPanelTailSetGlobalEntry write_global_finish_action_panel;
  ActionPanelTailRecordDwordEntry class_id;
  ActionPanelTailMarkerEntry record_has_marker;
  ActionPanelTailCoordinateEntry coordinates_render_campaign_transition_second_page;
  ActionPanelTailCopyEntry copy_coordinates;
  ActionPanelTailVariantEntry variant;
  ActionPanelTailSelectedEntry store_selected;
  ActionPanelTailRecordDwordEntry field_window_at;
  ActionPanelTailMaskEntry test_bits;
  ActionPanelTailRangeEntry expand_range;
  ActionPanelTailSelectionEntry select_unit_render_action_panel;
  ActionPanelTailRunEntry run;
};

ActionPanelTailDependencies& action_panel_tail_dependencies() noexcept;
void reset_action_panel_tail_dependencies() noexcept;

// Native function 0x0040639A. Gate panel completion on fixed action state,
// validate the selected action/target/range, publish the selected byte, then
// re-enter the action panel for the selected unit and mode.
void __fastcall finish_action_panel(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
