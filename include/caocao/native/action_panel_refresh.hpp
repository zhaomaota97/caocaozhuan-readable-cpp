#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelGetDlgItemEntry = void* (__stdcall*)(void* dialog,
                                                       std::int32_t id) noexcept;
using ActionPanelEnableWindowEntry = std::int32_t (__stdcall*)(
    void* control, std::int32_t enabled) noexcept;
using ActionPanelShowWindowEntry = std::int32_t (__stdcall*)(
    void* control, std::int32_t command) noexcept;
using ActionPanelSetWindowTextEntry = std::int32_t (__stdcall*)(
    void* control, const char* text) noexcept;
using ActionPanelSetDlgItemTextEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t id, const char* text) noexcept;
using ActionPanelSetDlgItemIntEntry = std::uint32_t (__stdcall*)(
    void* dialog, std::int32_t id, std::uint32_t value,
    std::int32_t signed_value) noexcept;
using ActionPanelFindUnitEntry = std::uint8_t (__fastcall*)(
    const std::uint16_t* action_identifier, void* unused_edx) noexcept;
using ActionPanelCopyNondigitsEntry = std::uint8_t* (__cdecl*)(
    void* action_record) noexcept;
using ActionPanelConstTextEntry = const char* (__cdecl*)(
    std::uint32_t native_address) noexcept;
using ActionPanelClassNameEntry = const char* (__cdecl*)(
    std::uint32_t class_index) noexcept;
using ActionPanelHandleEntry = void* (__cdecl*)(
    std::uint32_t native_address) noexcept;
using ActionPanelValueEntry = std::uint32_t (__cdecl*)(
    std::uint32_t native_address) noexcept;
using ActionPanelStatusTextEntry = void (__cdecl*)(
    void* control, std::uint8_t unit_index) noexcept;
using ActionPanelContainerProbeEntry = const std::uint8_t* (__cdecl*)() noexcept;
using ActionPanelDialogWidthEntry = std::int32_t (__fastcall*)(
    const void* action_record, void* unused_edx) noexcept;
using ActionPanelDecodeEntry = std::uint32_t (__cdecl*)(
    std::int32_t width, const std::uint8_t* source) noexcept;
using ActionPanelSurfaceIndexEntry = void (__cdecl*)(
    std::int32_t surface) noexcept;
using ActionPanelSurfaceValueEntry = void (__cdecl*)(
    std::uint32_t value) noexcept;
using ActionPanelConfigureSurfaceEntry = void (__cdecl*)(
    std::uint32_t state, std::uint32_t color,
    std::uint32_t tail_color) noexcept;
using ActionPanelDrawBitmapEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, const std::uint8_t* bitmap) noexcept;
using ActionPanelNoArgEntry = void (__cdecl*)() noexcept;
using ActionPanelNestedPanelEntry = void (__fastcall*)(
    void* action_record, void* unused_edx, void* dialog) noexcept;
using ActionPanelFieldEntry = std::uint32_t (__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionPanelRefreshDependencies {
  ActionPanelGetDlgItemEntry get_dlg_item;
  ActionPanelEnableWindowEntry enable_window;
  ActionPanelShowWindowEntry show_window;
  ActionPanelSetWindowTextEntry set_window_text;
  ActionPanelSetDlgItemTextEntry set_dlg_item_text;
  ActionPanelSetDlgItemIntEntry set_dlg_item_int;
  ActionPanelFindUnitEntry find_unit;
  ActionPanelCopyNondigitsEntry copy_nondigits;
  ActionPanelConstTextEntry constant_text;
  ActionPanelClassNameEntry class_name;
  ActionPanelHandleEntry window_handle;
  ActionPanelValueEntry global_value;
  ActionPanelStatusTextEntry set_status_text;
  ActionPanelContainerProbeEntry container_probe;
  ActionPanelDialogWidthEntry dialog_width;
  ActionPanelDecodeEntry decode;
  ActionPanelSurfaceIndexEntry select_surface;
  ActionPanelSurfaceValueEntry set_surface_mode;
  ActionPanelConfigureSurfaceEntry configure_surface;
  ActionPanelDrawBitmapEntry draw_bitmap;
  ActionPanelNoArgEntry complete_layout;
  ActionPanelNestedPanelEntry refresh_action_summary;
  ActionPanelNestedPanelEntry refresh_detail_panel;
  ActionPanelNestedPanelEntry refresh_equipment_panel;
  ActionPanelNestedPanelEntry refresh_unit_panel;
  ActionPanelNestedPanelEntry refresh_terrain_panel;
  ActionPanelFieldEntry global_level;
};

ActionPanelRefreshDependencies& action_panel_refresh_dependencies() noexcept;
void reset_action_panel_refresh_dependencies() noexcept;

// Native function 0x00478688. Refresh the action panel for one 0x48-byte
// action record. The routine enables controls 0x403/0x404 from the selected
// action-list slot, resolves the acting unit through the record identity,
// updates controls 0x3EB/0x3EA/0x3F7/0x3F8/0x3F9/0x5A3, renders the action
// image into surface 4, refreshes the five nested panels, and finally shows or
// hides controls 0x52B/0x432 based on the record's 12-bit identity.
void __fastcall refresh_action_panel_default_refresh_panel(
    void* action_record, void* unused_edx, void* dialog) noexcept;

}  // namespace caocao::native
