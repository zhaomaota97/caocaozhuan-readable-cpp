#pragma once

#include <cstdint>

namespace caocao::native {

using ActionListPanelVisibleEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ActionListPlaySoundEntry = void(__cdecl*)() noexcept;
using ActionListRefreshPanelEntry = void(__cdecl*)(
    std::uint32_t action_index, void* panel) noexcept;
using ActionListRedrawPanelEntry = void(__cdecl*)(void* panel) noexcept;
using ActionListShowWindowEntry = std::int32_t(__stdcall*)(
    void* panel, std::int32_t command) noexcept;
using ActionListSelectSurfaceEntry = void(__cdecl*)(
    std::uint32_t surface) noexcept;
using ActionListSendCommandEntry = std::uintptr_t(__stdcall*)(
    void* panel, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionListRebuildEntry = std::uint32_t(__cdecl*)(
    std::uint32_t selector) noexcept;
using ActionListFindEntry = std::uint16_t(__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionListFindUnitEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* action_identifier, void* unused_edx) noexcept;
using ActionListUnitByteEntry = std::uint8_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionListUnitFilterEntry = std::uint32_t(__fastcall*)(
    const void* unit_record, void* unused_edx) noexcept;
using ActionListModeEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionListAllocateEntry = std::uint32_t(__cdecl*)(
    std::uint32_t size) noexcept;
using ActionListFreeEntry = void(__cdecl*)(std::uint32_t block) noexcept;
using ActionListLayoutWidthEntry = std::uint32_t(__fastcall*)(
    void* object, void*, std::uint32_t index) noexcept;
struct ActionListRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};
using ActionListClientRectEntry = std::int32_t(__stdcall*)(
    void* window, ActionListRectangle* rectangle) noexcept;
using ActionListForcedSoundEntry = void(__fastcall*)(
    void* sound_state, void*, std::int32_t sound) noexcept;
using ActionListGetDialogItemEntry = void*(__stdcall*)(
    void* dialog, std::int32_t identifier) noexcept;
using ActionListInitializationModeEntry = std::uint8_t(__cdecl*)() noexcept;
using ActionListSessionEndEntry = void(__cdecl*)(
    void* window, std::int32_t ending) noexcept;
using ActionListCenterWindowsEntry = void(__cdecl*)(void* window, void* anchor) noexcept;
using ActionListInitializeImageListEntry = void(__fastcall*)(
    void* object, void*) noexcept;
using ActionListUpdateLayoutEntry = void(__fastcall*)(void* object, void*) noexcept;
using ActionListCreateImageListEntry = void*(__stdcall*)(
    std::int32_t width, std::int32_t height, std::uint32_t flags,
    std::int32_t initial, std::int32_t grow) noexcept;
using ActionListGetDeviceContextEntry = void*(__stdcall*)(void* window) noexcept;
using ActionListReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void* window, void* device_context) noexcept;
using ActionListGetDeviceCapsEntry = std::int32_t(__stdcall*)(
    void* device_context, std::int32_t index) noexcept;

struct ActionListDependencies {
  ActionListPanelVisibleEntry panel_visible;
  ActionListPlaySoundEntry play_panel_open_sound;
  ActionListRefreshPanelEntry refresh_panel;
  ActionListRedrawPanelEntry redraw_panel;
  ActionListShowWindowEntry show_window;
  ActionListSelectSurfaceEntry select_surface;
  ActionListSendCommandEntry send_command;
  ActionListRebuildEntry rebuild_table;
  ActionListFindEntry find_table_index;
  ActionListFindUnitEntry find_unit;
  ActionListUnitByteEntry unit_configuration;
  ActionListUnitFilterEntry unit_below_identity_limit;
  ActionListModeEntry mode_is_three;
  ActionListAllocateEntry allocate_heap_block;
  ActionListFreeEntry free_heap_block;
  ActionListLayoutWidthEntry layout_width;
  ActionListClientRectEntry client_rect;
  ActionListForcedSoundEntry play_forced_sound;
};

struct ActionListInitializationDependencies {
  ActionListGetDialogItemEntry get_dialog_item;
  ActionListInitializationModeEntry query_mode;
  ActionListSessionEndEntry set_session_end;
  ActionListCenterWindowsEntry center_windows;
  ActionListLayoutWidthEntry layout_width;
  ActionListSendCommandEntry send_message;
  ActionListShowWindowEntry show_window;
  ActionListInitializeImageListEntry initialize_image_list;
  ActionListUpdateLayoutEntry update_layout;
  ActionListGetDeviceContextEntry get_device_context;
  ActionListReleaseDeviceContextEntry release_device_context;
  ActionListGetDeviceCapsEntry get_device_caps;
  ActionListCreateImageListEntry create_image_list;
};

using ActionListRebuildRecordsEntry = std::uint32_t(__cdecl*)() noexcept;
using ActionListInsertRecordEntry = bool(__fastcall*)(
    void* object, void*, std::uint32_t index,
    const void* action_record) noexcept;
using ActionListStoreSelectionEntry = void(__fastcall*)(
    void* object, void*, std::uint32_t value,
    std::uint32_t preserve_value) noexcept;
using ActionListRelayoutEntry = void(__fastcall*)(void* object, void*) noexcept;

struct ActionListUpdateDependencies {
  ActionListRebuildRecordsEntry rebuild_records;
  ActionListRebuildEntry rebuild_identities;
  ActionListInsertRecordEntry insert_record;
  ActionListStoreSelectionEntry store_selection;
  ActionListRelayoutEntry relayout;
};

using ActionListBaseInitializeEntry = void*(__fastcall*)(void* object, void*) noexcept;
using ActionListAssignLayoutEntry = void(__fastcall*)(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept;

struct ActionListConstructionDependencies {
  ActionListBaseInitializeEntry initialize_base;
  ActionListAssignLayoutEntry assign_layout;
};

using ActionListDialogConstructEntry = void*(__fastcall*)(void* object, void*) noexcept;
using ActionListDialogOpenEntry = std::intptr_t(__fastcall*)(
    void* object, void*, void* instance, void* parent) noexcept;
using ActionListDialogDestroyEntry = void(__fastcall*)(void* object) noexcept;
using ActionListDialogDispatchEntry = std::intptr_t(__fastcall*)(
    void* object, void*, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept;
using ActionListDialogEndEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;
using ActionListDialogSelectionEntry = void(__fastcall*)(
    void* object, void*, std::int32_t selector) noexcept;

struct ActionListDialogDependencies {
  ActionListDialogConstructEntry construct_panel;
  ActionListDialogOpenEntry open_dialog;
  ActionListDialogDestroyEntry destroy_panel;
  ActionListDialogDispatchEntry dispatch_message;
  ActionListDialogEndEntry end_dialog;
  ActionListDialogSelectionEntry set_selection;
};

using ActionSelectionQueryEntry = std::uint32_t(__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using ActionSelectionIdentityEntry = void(__cdecl*)(
    std::uint32_t identity) noexcept;
using ActionSelectionFindUnitEntry = std::uint8_t(__fastcall*)(
    const std::uint16_t* action_identifier, void* unused_edx) noexcept;
using ActionSelectionUnitEntry = void(__fastcall*)(
    void* status_object, void* unused_edx) noexcept;
using ActionSelectionLoadUnitEntry = void(__fastcall*)(
    void* status_object, void* unused_edx,
    std::uint8_t unit_index) noexcept;

struct ActionListSelectionDependencies {
  ActionSelectionQueryEntry query_identity;
  ActionSelectionIdentityEntry select_identity;
  ActionSelectionFindUnitEntry find_unit;
  ActionSelectionUnitEntry begin_unit_status;
  ActionSelectionLoadUnitEntry load_unit_status;
};

ActionListDependencies& action_list_dependencies() noexcept;
void reset_action_list_dependencies() noexcept;
ActionListInitializationDependencies&
action_list_initialization_dependencies() noexcept;
void reset_action_list_initialization_dependencies() noexcept;
ActionListUpdateDependencies& action_list_update_dependencies() noexcept;
void reset_action_list_update_dependencies() noexcept;
ActionListConstructionDependencies&
action_list_construction_dependencies() noexcept;
void reset_action_list_construction_dependencies() noexcept;
ActionListDialogDependencies& action_list_dialog_dependencies() noexcept;
void reset_action_list_dialog_dependencies() noexcept;
ActionListSelectionDependencies& action_list_selection_dependencies() noexcept;
void reset_action_list_selection_dependencies() noexcept;
void* action_panel_dialog_global_4b7510() noexcept;
void set_action_panel_dialog_global_4b7510(void* object) noexcept;

std::uint32_t selected_action_list_index_4b7504() noexcept;
void set_selected_action_list_index_4b7504(std::uint32_t index) noexcept;

// Native function 0x0047993A. Ask the secondary/action panel to execute its
// command-one handler by posting WM_COMMAND(1, 0).
void __cdecl send_action_panel_command_47993a() noexcept;

// Native function 0x004623A6. Center the supplied window over a visible,
// non-iconic anchor, otherwise over the primary work area. Always clamp the
// result against the work area before moving without changing size or Z-order.
void __cdecl center_action_window_4623a6(void* window, void* anchor) noexcept;

// Native function 0x0046436D. Create a one-pixel-wide image list whose height
// is nine logical pixels scaled by the action window's vertical DPI, then send
// it to the action control through message 0x1003 with wparam one.
void __fastcall initialize_action_image_list_46436d(void* object, void*) noexcept;

// Native function 0x0047A3CC. Initialize the action list from the mode-selected
// table, map every layout value to its native label/style, publish each record
// through message 0x101B, hide the two mode-dependent controls when disabled,
// install the DPI-scaled image list and reconcile the final panel layout.
void __fastcall initialize_action_panel_content_47a3cc(void* object, void*) noexcept;

// Native function 0x00463F9C. Query the action identity associated with an
// index through RichEdit message 0x1005. The request block begins with three
// initialized dwords; the native function returns the ninth dword at offset
// 0x20 after the control has filled the response fields.
std::uint32_t __fastcall query_action_identity_463f9c(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x00463CFB. Free the existing dword array at object offset
// 0x18, store the byte count at 0x14, allocate count*4 through the startup
// heap, copy the source dwords in ascending order and store the new pointer.
void __fastcall assign_action_layout_array_463cfb(
    void* object, void*, std::uint8_t count,
    const std::uint32_t* values) noexcept;

// Native function 0x00463D83. Submit one action record through RichEdit
// message 0x1007 using the complete nine-dword request layout. Return whether
// the native message result differs from -1.
bool __fastcall insert_action_request_463d83(
    void* object, void*, std::uint32_t action_index,
    const void* action_record) noexcept;

// Native function 0x004640CD. Query each control width, hide the panel when
// the current client width differs from their sum, resize every item through
// RichEdit message 0x101E using MulDiv and 16-bit widths, then show it again.
void __fastcall relayout_action_panel_4640cd(void* object, void*) noexcept;

// Native function 0x00479D12. Rebuild the action table through the mode-selected
// entry, insert every table index with its 0x48-byte record, dispatch a
// nonnegative selected index, then reconcile the panel control widths.
void __fastcall update_action_panel_layout_479d12(
    void* object, void*) noexcept;

// Native function 0x0047AE51. When the selector changes, play forced sound one
// through the fixed native sound state, store the selector at 0x58, send
// RichEdit message 0x1009 and rebuild the complete action panel layout.
void __fastcall set_action_panel_selection_47ae51(
    void* object, void*, std::int32_t selector) noexcept;

// Native function 0x00479C45. Construct the native object base, install vtable
// 0x00487700, initialize both mode fields, assign the eleven-entry default
// layout array and clear the selected slot last.
void* __fastcall initialize_action_panel_object_479c45(
    void* object, void*) noexcept;

// Native function 0x0047AF8A. Construct a 0x60-byte action-panel object on the
// stack, open dialog resource 0xBA with the supplied instance and parent, then
// destroy the object in native order.
void __cdecl open_action_panel_dialog_47af8a(
    void* instance, void* parent) noexcept;

// Native function 0x0047AE9C. Action-panel dialog procedure: install the
// LPARAM object during WM_INITDIALOG, forward messages through vtable offset
// 0x24, and only handle WM_COMMAND/WM_DESTROY when that dispatch returns zero.
std::intptr_t __stdcall action_panel_dialog_proc_47ae9c(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

// Native function 0x00479728. Validate the action-record index, play the
// panel-open sound when the panel is hidden, refresh the panel for that action
// record, redraw its three native child controls, restore it, and select the
// primary drawing surface.
void __cdecl refresh_action_panel_479728(std::uint32_t action_index) noexcept;

// Native function 0x00479795. In mode three rebuild the split identity table
// with selector one, then retry with selector zero when the identity is absent.
// Publish the selected index and refresh the raw indexed table entry. The raw
// entry is intentionally read for index 0xFFFF as well.
void __cdecl select_action_identity_479795(std::uint32_t identity) noexcept;

// Native function 0x0047ADE4. For a nonnegative list index, query the UI
// item's action identifier, select it using the native low-12-bit mask, and
// optionally notify the fixed unit-status object with the matching unit index.
// The fixed secondary window is activated after every nonnegative path.
void __fastcall select_action_at_index_47ade4(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;

// Native function 0x00479A01. Process a secondary-panel record activation:
// remove an already selected identity from the mode-three list, repair the
// selected index when an earlier record was removed, and refresh the current
// matching action. The final refresh is deliberately outside the mode-three
// and unit-kind-three branches.
void __cdecl toggle_action_selection_479a01(std::uint32_t action_index) noexcept;

// Native function 0x00479954. Replace the action list with one identity and an
// immediate 0xFFFF terminator, reset the selected index, and refresh it.
void __cdecl replace_action_list_with_identity_479954(
    std::uint32_t identity) noexcept;

// Native function 0x004799B0. Select an action already present in the current
// table, or replace the table with that lone action when absent.
void __cdecl ensure_action_index_selected_4799b0(
    std::uint32_t action_index) noexcept;

}  // namespace caocao::native
