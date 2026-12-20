#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDetailGetDlgItemEntry = void* (__stdcall*)(
    void* dialog, std::int32_t id) noexcept;
using ActionDetailShowWindowEntry = std::int32_t (__stdcall*)(
    void* control, std::int32_t command) noexcept;
using ActionDetailSetWindowTextEntry = std::int32_t (__stdcall*)(
    void* control, const char* text) noexcept;
using ActionDetailSetDlgItemTextEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, const char* text) noexcept;
using ActionDetailSetDlgItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionDetailRedrawWindowEntry = std::int32_t (__stdcall*)(
    void* window, const void* update_rect, void* update_region,
    std::uint32_t flags) noexcept;
using ActionDetailRecordByteEntry = std::uint8_t (__fastcall*)(
    const void* action_record, void* unused_edx, std::uint32_t index) noexcept;
using ActionDetailEntryResolveEntry = void* (__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionDetailFormatEntryTextEntry = void (__cdecl*)(
    char* output, const char* format, const void* entry) noexcept;
using ActionDetailFormatUnitTextEntry = void (__fastcall*)(
    void* context, void* unused_edx, char* output, std::uint32_t unit_index,
    std::uint32_t value) noexcept;
using ActionDetailColorFieldEntry = std::uint8_t (__fastcall*)(
    const void* entry, void* unused_edx) noexcept;
using ActionDetailSetColorEntry = void (__fastcall*)(
    void* color_object, void* unused_edx, std::uint32_t value) noexcept;

struct ActionDetailPanelDependencies {
  ActionDetailGetDlgItemEntry get_dlg_item;
  ActionDetailShowWindowEntry show_window;
  ActionDetailSetWindowTextEntry set_window_text;
  ActionDetailSetDlgItemTextEntry set_dlg_item_text;
  ActionDetailSetDlgItemIntEntry set_dlg_item_int;
  ActionDetailRedrawWindowEntry redraw_window;
  ActionDetailRecordByteEntry record_unit;
  ActionDetailRecordByteEntry record_value;
  ActionDetailEntryResolveEntry resolve_entry;
  ActionDetailFormatEntryTextEntry format_entry_text;
  ActionDetailFormatUnitTextEntry format_unit_text;
  ActionDetailColorFieldEntry color_field;
  ActionDetailSetColorEntry set_color;
};

ActionDetailPanelDependencies& action_detail_panel_dependencies() noexcept;
void reset_action_detail_panel_dependencies() noexcept;

// Native function 0x00476EAB. Refresh the weapon, armor and auxiliary detail
// rows from bytes 0x2E.. of the action record. Control 0x56F is both the
// presence gate and the first row; therefore its absence suppresses the whole
// refresh. Each present row receives the native entry name, optional byte
// value, redraw/show commands for the first two rows, a generated detail string
// and a color object update in the exact native order.
void __fastcall refresh_action_detail_panel_476eab(
    void* action_record, void* unused_edx, void* dialog) noexcept;

}  // namespace caocao::native
