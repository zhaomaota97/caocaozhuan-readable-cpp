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
};

ActionDialogRuntimeDependencies& action_dialog_runtime_dependencies() noexcept;
void reset_action_dialog_runtime_dependencies() noexcept;
void* action_dialog_runtime_image_list_holder_492e18() noexcept;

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

}  // namespace caocao::native
