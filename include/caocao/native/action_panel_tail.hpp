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
  ActionPanelTailGlobalEntry read_global_492e04;
  ActionPanelTailSetGlobalEntry write_global_492e04;
  ActionPanelTailRecordDwordEntry class_id_45f670;
  ActionPanelTailMarkerEntry record_has_marker_407a09;
  ActionPanelTailCoordinateEntry coordinates_403360;
  ActionPanelTailCopyEntry copy_coordinates_4065a0;
  ActionPanelTailVariantEntry variant_43f8be;
  ActionPanelTailSelectedEntry store_selected_4b2c28;
  ActionPanelTailRecordDwordEntry field_472c90;
  ActionPanelTailMaskEntry test_bits_4066e0;
  ActionPanelTailRangeEntry expand_range_436586;
  ActionPanelTailSelectionEntry select_unit_435829;
  ActionPanelTailRunEntry run_4064f1;
};

ActionPanelTailDependencies& action_panel_tail_dependencies() noexcept;
void reset_action_panel_tail_dependencies() noexcept;

// Native function 0x0040639A. Gate panel completion on fixed action state,
// validate the selected action/target/range, publish the selected byte, then
// re-enter the action panel for the selected unit and mode.
void __fastcall finish_action_panel_40639a(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
