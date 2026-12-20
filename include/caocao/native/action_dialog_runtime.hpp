#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogRuntimeGetItemEntry = void* (__stdcall*)(void* dialog,
                                                            int item_id) noexcept;
using ActionDialogRuntimeGetClientRectEntry = std::int32_t (__stdcall*)(
    void* window, void* rectangle) noexcept;
using ActionDialogRuntimePaintEntry = void (__fastcall*)(
    void* panel, void*, void* device_context, const void* rectangle,
    const char* text, std::uint32_t mode) noexcept;
using ActionDialogRuntimeReachEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::int32_t action_index) noexcept;
using ActionDialogRuntimeFieldEntry = std::uint32_t (__fastcall*)(
    void* object, void*) noexcept;
using ActionDialogRuntimeDrawItemEntry = void (__fastcall*)(
    void* object, void*, void* draw_item) noexcept;
using ActionDialogRuntimeAvailabilityEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::int32_t action_index) noexcept;
using ActionDialogRuntimeLookupEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::int32_t action_index) noexcept;
using ActionDialogRuntimeSetTextColorEntry = std::uint32_t (__stdcall*)(
    void* device_context, std::uint32_t color) noexcept;
using ActionDialogRuntimeImageListEntry = void* (__fastcall*)(
    void* holder, void*) noexcept;
using ActionDialogRuntimeRefreshEntry = void (__fastcall*)(void* object,
                                                            void*) noexcept;
using ActionDialogRuntimeVirtualWidthEntry = std::uint32_t (__fastcall*)(
    void* object, void*, std::uint32_t index) noexcept;
using ActionDialogRuntimeCopyStringEntry = std::uint8_t* (__fastcall*)(
    std::uint8_t* destination, void*, const std::uint8_t* source) noexcept;
using ActionDialogRuntimeRelayoutEntry = void (__fastcall*)(
    void* object, void*) noexcept;
using ActionDialogRuntimeRedrawEntry = std::int32_t (__stdcall*)(
    void* window, const void* rectangle, void* region,
    std::uint32_t flags) noexcept;
using ActionDialogRuntimeMarkerPresenceEntry = std::uint32_t (__fastcall*)(
    void* record, void*, std::int32_t marker) noexcept;
using ActionDialogRuntimeMarkerValueEntry = std::uint8_t (__fastcall*)(
    void* record, void*, std::int32_t marker) noexcept;

struct ActionDialogRuntimeDependencies {
  ActionDialogRuntimeGetItemEntry get_item;
  ActionDialogRuntimeGetClientRectEntry get_client_rect;
  ActionDialogRuntimePaintEntry paint_panel;
  ActionDialogRuntimeReachEntry action_reach;
  ActionDialogRuntimeFieldEntry read_limit_field;
  ActionDialogRuntimeDrawItemEntry process_draw_item;
  ActionDialogRuntimeAvailabilityEntry availability;
  ActionDialogRuntimeLookupEntry lookup_identity;
  ActionDialogRuntimeSetTextColorEntry set_text_color;
  ActionDialogRuntimeImageListEntry get_image_list;
  ActionDialogRuntimeRefreshEntry refresh_columns;
  ActionDialogRuntimeVirtualWidthEntry virtual_width;
  ActionDialogRuntimeCopyStringEntry copy_string;
  ActionDialogRuntimeRelayoutEntry relayout;
  ActionDialogRuntimeRedrawEntry redraw_window;
  ActionDialogRuntimeMarkerPresenceEntry marker_present;
  ActionDialogRuntimeMarkerValueEntry marker_value;
  ActionDialogRuntimeFieldEntry read_unit_index;
};

ActionDialogRuntimeDependencies& action_dialog_runtime_dependencies() noexcept;
void reset_action_dialog_runtime_dependencies() noexcept;
void* action_dialog_runtime_image_list_holder_492e18() noexcept;
void* action_dialog_runtime_stat_image_list_holder_492e0c() noexcept;

// Native function 0x004663F9. Repaint the item-0x564 panel through mode 9
// only when the supplied window is that dialog item, then return zero.
std::uint32_t __fastcall paint_action_dialog_item_4663f9(
    void* object, void*, void* device_context, void* window) noexcept;

// Native function 0x004659F9. A nonnegative action is available when its
// native reach value is less than or equal to the unsigned limit at +0x14.
std::uint32_t __fastcall can_use_action_4659f9(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x004670B5. Process the native draw item, query selection
// state, and apply red 0x00FF0000 text to unavailable status-0xC8 rows.
void __fastcall color_action_draw_item_4670b5(
    void* object, void*, void* draw_item) noexcept;

// Native function 0x004676EF. Install the image list from global 0x00492E18
// with message 0x1003 and then refresh every action-dialog column.
void __fastcall refresh_action_dialog_image_list_4676ef(
    void* object, void*) noexcept;

// Native function 0x004654E1. Publish the three combat-status columns, then
// reconcile panel widths and install the image list from global 0x00492E0C.
void __fastcall refresh_combat_status_columns_4654e1(
    void* object, void*) noexcept;

// Native function 0x00466388. Store limit minus available reach at +0x54 and
// invalidate dialog item 0x564, using zero reach for rejected actions.
void __fastcall refresh_action_reach_466388(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x00466446. Read the action state's byte 0x0E and divide it
// by the selected unit class marker value when marker 0x31 is present.
std::uint32_t __fastcall query_action_reach_466446(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x00466548. Rebuild all thirteen action columns from the
// object's layout, reconciling widths before publishing each native row.
void __fastcall refresh_action_dialog_columns_466548(
    void* object, void*) noexcept;

}  // namespace caocao::native
