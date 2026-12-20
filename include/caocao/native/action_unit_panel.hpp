#pragma once

#include <cstdint>

namespace caocao::native {

using ActionUnitGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionUnitSetDlgItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionUnitSetDlgItemTextEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, const char* text) noexcept;
using ActionUnitSelectorEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* unused_edx,
    std::uint32_t doubled) noexcept;
using ActionUnitStatusIdEntry = std::uint16_t (__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionUnitFormatStatusEntry = void (__cdecl*)(
    char* output, std::uint32_t status_id) noexcept;
using ActionUnitConfigurationEntry = bool (__cdecl*)(
    std::uint32_t status_id) noexcept;

struct ActionUnitPanelDependencies {
  ActionUnitGetDlgItemEntry get_dlg_item;
  ActionUnitSetDlgItemIntEntry set_dlg_item_int;
  ActionUnitSetDlgItemTextEntry set_dlg_item_text;
  ActionUnitSelectorEntry selector_zero;
  ActionUnitSelectorEntry selector_two;
  ActionUnitSelectorEntry selector_one;
  ActionUnitSelectorEntry selector_three;
  ActionUnitSelectorEntry selector_four;
  ActionUnitStatusIdEntry status_id;
  ActionUnitFormatStatusEntry format_status;
  ActionUnitConfigurationEntry configuration_is_clear;
};

ActionUnitPanelDependencies& action_unit_panel_dependencies() noexcept;
void reset_action_unit_panel_dependencies() noexcept;

// Native function 0x004783C1. Refresh the selected action unit's five
// selector values, low-12-bit status name and availability counts. Control
// 0x5A6 gates the entire panel; status values below 0xAE load a fixed
// 0x00C8-byte status string, while zero-0x2A action records expose the native
// "deployed/retreat" count format from record bytes 0x27 and 0x29.
void __fastcall refresh_action_unit_panel_4783c1(
    void* action_record, void* unused_edx, void* dialog) noexcept;

}  // namespace caocao::native
