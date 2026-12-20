#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSummaryGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionSummarySetDlgItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionSummarySetDlgItemTextEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, const char* text) noexcept;
using ActionSummaryRedrawWindowEntry = std::int32_t (__stdcall*)(
    void* window, const void* update_rect, void* update_region,
    std::uint32_t flags) noexcept;
using ActionSummaryFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* identifier, void* unused_edx) noexcept;
using ActionSummaryScoreEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionSummaryUnitRecordEntry = const void* (__cdecl*)(
    std::uint32_t unit_index) noexcept;
using ActionSummaryTeamEntry = std::uint8_t (__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionSummaryModeEntry = std::uint32_t (__cdecl*)() noexcept;

struct ActionSummaryPanelDependencies {
  ActionSummaryGetDlgItemEntry get_dlg_item;
  ActionSummarySetDlgItemIntEntry set_dlg_item_int;
  ActionSummarySetDlgItemTextEntry set_dlg_item_text;
  ActionSummaryRedrawWindowEntry redraw_window;
  ActionSummaryFindUnitEntry find_unit;
  ActionSummaryScoreEntry action_score;
  ActionSummaryUnitRecordEntry unit_record;
  ActionSummaryTeamEntry unit_team;
  ActionSummaryModeEntry summary_mode;
};

ActionSummaryPanelDependencies&
action_summary_panel_dependencies() noexcept;
void reset_action_summary_panel_dependencies() noexcept;

void set_differential_action_summary_mode_48e9a8(
    std::uint32_t value) noexcept;
std::uint32_t differential_action_summary_mode_48e9a8() noexcept;

// Native function 0x00476987. Refresh the action-summary score when control
// 0x566 exists. Units in team group below four use an integer control value;
// other units use the native "%u ( +%d )" formatted text. Summary mode zero
// then redraws controls 0x566 through 0x56A.
void __fastcall refresh_action_summary_panel_476987(
    void* action_record, void* unused_edx, void* dialog) noexcept;

// Native function 0x00476A79. Redraw controls 0x566 through 0x56A in order
// with RDW_INVALIDATE (1), null update rectangle and null update region.
void __cdecl redraw_action_summary_children_476a79(void* dialog) noexcept;

}  // namespace caocao::native
