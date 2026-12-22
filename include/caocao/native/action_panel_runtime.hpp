#pragma once

#include <cstdint>

namespace caocao::native {

using ActionPanelRuntimeFreeEntry = void (__cdecl*)(void* block) noexcept;
using ActionPanelRuntimeSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ActionPanelRuntimeUpdateWindowEntry =
    std::int32_t (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeCursorPositionEntry =
    std::int32_t (__stdcall*)(void* point) noexcept;
using ActionPanelRuntimeWindowFromPointEntry = void* (__stdcall*)(
    std::int32_t x, std::int32_t y) noexcept;
using ActionPanelRuntimeScreenToClientEntry =
    std::int32_t (__stdcall*)(void* window, void* point) noexcept;
using ActionPanelRuntimeAvailabilityEntry =
    std::uint32_t (__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionPanelRuntimeCurrentItemEntry =
    std::uint32_t (__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionPanelRuntimeItemCountEntry =
    std::uint32_t (__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionPanelRuntimeCaptureEntry = void* (__stdcall*)() noexcept;
using ActionPanelRuntimeReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;
using ActionPanelRuntimeSetCaptureEntry =
    void* (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeWindowLongEntry =
    std::int32_t (__stdcall*)(void* window, int index) noexcept;
using ActionPanelRuntimeWindowEntry = void* (__stdcall*)() noexcept;
using ActionPanelRuntimeObjectWindowEntry =
    void* (__stdcall*)(void* object) noexcept;
using ActionPanelRuntimeParentEntry =
    void* (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeSetFocusEntry =
    void* (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeVirtualWordEntry =
    void (*)(void* object, std::uint32_t argument) noexcept;
using ActionPanelRuntimeVirtualWordReturnEntry =
    std::uint32_t (*)(void* object, std::uint32_t argument) noexcept;
using ActionPanelRuntimeVirtualWords3Entry =
    void (*)(void* object, std::uint32_t first, std::uint32_t second,
             std::uint32_t third) noexcept;
using ActionPanelRuntimeVirtualWords3ReturnEntry =
    std::uint32_t (*)(void* object, std::uint32_t first, std::uint32_t second,
                      std::uint32_t third) noexcept;
using ActionPanelRuntimeVirtualNoArgsEntry =
    void (*)(void* object) noexcept;
using ActionPanelRuntimeVirtualReturnEntry =
    std::uint32_t (*)(void* object) noexcept;
using ActionPanelRuntimePaletteEntry =
    void (__fastcall*)(void* palette_state, void* unused_edx,
                       void* device_context, int background) noexcept;
using ActionPanelRuntimeDrawEntry =
    void (__fastcall*)(void* object, void* unused_edx,
                       void* device_context) noexcept;
using ActionPanelRuntimeFindChildEntry =
    void* (__cdecl*)(void* parent) noexcept;
using ActionPanelRuntimeAttachChildEntry =
    void (__fastcall*)(void* secondary, void* unused_edx,
                       void* child) noexcept;
using ActionPanelRuntimeObjectDestroyEntry =
    void (__fastcall*)(void* object, void* unused_edx) noexcept;
using ActionPanelRuntimeRangeDestroyEntry = void (__cdecl*)(
    void* base, std::uint32_t stride, std::int32_t count,
    ActionPanelRuntimeObjectDestroyEntry destroy) noexcept;
using ActionPanelRuntimeWindowPredicateEntry =
    std::int32_t (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeGetClientRectEntry =
    std::int32_t (__stdcall*)(void* window, void* rectangle) noexcept;
using ActionPanelRuntimeLayoutEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t first,
    std::uint32_t second) noexcept;
using ActionPanelRuntimeLayoutEndEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t argument) noexcept;
using ActionPanelRuntimeDrawRowEntry = void (__fastcall*)(
    void* object, void* unused_edx, void* device_context,
    std::uint32_t row_index, std::uint32_t row_color) noexcept;
using ActionPanelRuntimeSetTextColorEntry =
    std::uint32_t (__stdcall*)(void* device_context,
                               std::uint32_t color) noexcept;
using ActionPanelRuntimeShowScrollBarEntry =
    std::int32_t (__stdcall*)(void* window, int bar, std::int32_t show) noexcept;
using ActionPanelRuntimeGetWindowRectEntry =
    std::int32_t (__stdcall*)(void* window, void* rectangle) noexcept;
using ActionPanelRuntimeSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using ActionPanelRuntimeLockWindowEntry =
    std::int32_t (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeOwnerLookupEntry =
    void* (__cdecl*)(void* window) noexcept;
using ActionPanelRuntimeShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionPanelRuntimeDestroyWindowEntry =
    std::int32_t (__stdcall*)(void* window) noexcept;
using ActionPanelRuntimeRepaintWindowEntry = void (__cdecl*)(
    void* window, std::uint32_t context) noexcept;
using ActionPanelRuntimeDirectSoundEntry = void (__fastcall*)(
    void* state, void* unused_edx, std::uint32_t sound) noexcept;

struct ActionPanelRuntimeDependencies {
  ActionPanelRuntimeFreeEntry free_block;
  ActionPanelRuntimeSendMessageEntry send_message;
  ActionPanelRuntimeUpdateWindowEntry update_window;
  ActionPanelRuntimeCursorPositionEntry get_cursor_position;
  ActionPanelRuntimeWindowFromPointEntry window_from_point;
  ActionPanelRuntimeScreenToClientEntry screen_to_client;
  ActionPanelRuntimeAvailabilityEntry panel_available;
  ActionPanelRuntimeCurrentItemEntry current_item;
  ActionPanelRuntimeItemCountEntry item_count;
  ActionPanelRuntimeCaptureEntry get_capture;
  ActionPanelRuntimeReleaseCaptureEntry release_capture;
  ActionPanelRuntimeSetCaptureEntry set_capture;
  ActionPanelRuntimeWindowLongEntry get_window_long;
  ActionPanelRuntimeWindowEntry get_active_window;
  ActionPanelRuntimeParentEntry get_parent;
  ActionPanelRuntimeSetFocusEntry set_focus;
  ActionPanelRuntimeVirtualWords3ReturnEntry virtual_04;
  ActionPanelRuntimeVirtualWordReturnEntry virtual_08;
  ActionPanelRuntimeVirtualReturnEntry virtual_10;
  ActionPanelRuntimeVirtualWordReturnEntry virtual_20;
  ActionPanelRuntimeVirtualWordEntry virtual_30;
  ActionPanelRuntimeVirtualWordEntry virtual_34;
  ActionPanelRuntimeVirtualWordEntry virtual_38;
  ActionPanelRuntimeVirtualNoArgsEntry virtual_40;
  ActionPanelRuntimeVirtualWords3ReturnEntry virtual_48;
  ActionPanelRuntimeVirtualWords3ReturnEntry virtual_4c;
  ActionPanelRuntimeVirtualWords3Entry virtual_50;
  ActionPanelRuntimeVirtualWordReturnEntry secondary_10;
  ActionPanelRuntimePaletteEntry apply_palette;
  ActionPanelRuntimeDrawEntry draw_panel;
  ActionPanelRuntimeFindChildEntry find_child_at_origin;
  ActionPanelRuntimeAttachChildEntry attach_child;
  ActionPanelRuntimeObjectDestroyEntry destroy_action_object;
  ActionPanelRuntimeRangeDestroyEntry destroy_action_objects;
  ActionPanelRuntimeObjectWindowEntry get_secondary_window;
  ActionPanelRuntimeWindowPredicateEntry is_window;
  ActionPanelRuntimeGetClientRectEntry get_client_rect;
  ActionPanelRuntimeLayoutEntry begin_suppressed_layout;
  ActionPanelRuntimeLayoutEndEntry end_suppressed_layout;
  ActionPanelRuntimeDrawRowEntry draw_action_row;
  ActionPanelRuntimeSetTextColorEntry set_text_color;
  ActionPanelRuntimeShowScrollBarEntry show_scroll_bar;
  ActionPanelRuntimeGetWindowRectEntry get_window_rect;
  ActionPanelRuntimeSetWindowPosEntry set_window_pos;
  ActionPanelRuntimeLockWindowEntry lock_window_update;
  ActionPanelRuntimeOwnerLookupEntry find_dialog_owner;
  ActionPanelRuntimeShowWindowEntry show_window;
  ActionPanelRuntimeDestroyWindowEntry destroy_window;
  ActionPanelRuntimeRepaintWindowEntry repaint_window;
  ActionPanelRuntimeDirectSoundEntry play_direct_sound;
};

ActionPanelRuntimeDependencies& action_panel_runtime_dependencies() noexcept;
void reset_action_panel_runtime_dependencies() noexcept;

// Native function 0x00463FDA. Find a list-view item whose item data equals the
// supplied value and return the control's index or 0xFFFFFFFF.
std::uint32_t __fastcall find_action_item_by_value_463fda(
    void* object, void*, std::uint32_t value) noexcept;

// Native function 0x00464060. Find an item by value, redraw that single item
// through message 0x1015 and call UpdateWindow; report whether it was found.
bool __fastcall redraw_action_item_by_value_464060(
    void* object, void*, std::uint32_t value) noexcept;

// Native function 0x00463DFA. Find an item by value, bracket deletion and the
// zero-argument 0x102A notification with the native window-update scope, and
// report whether the item existed.
bool __fastcall delete_action_item_by_value_463dfa(
    void* object, void*, std::uint32_t value) noexcept;

// Native function 0x004644A6. Resolve the current cursor through the action
// control, reject points above the laid-out rectangle, and send the remaining
// client position through message 0x1012. The native success path returns an
// uninitialized stack local; only its 0xFFFFFFFF failure paths are stable.
std::uint32_t __fastcall handle_action_panel_cursor_4644a6(
    void* object, void*) noexcept;

// Native function 0x00464535. Re-query the control result before each item
// probe, stop only when message 0x102C returns exactly two, query the count once
// more and return -1 when the final WPARAM equals that count.
std::uint32_t __fastcall find_action_panel_selected_item_464535(
    void* object, void*) noexcept;

// Native function 0x00464599. Select the action row's text and row colors from
// the exact 0x102C state and vtable +0x20 result, then draw the row.
void __fastcall draw_action_panel_item_464599(
    void* object, void*, void* item) noexcept;

// Native function 0x004643DF. Hide the horizontal scroll bar, calculate the
// positive-row or full-page vertical delta from the action and client heights,
// then grow or shrink the control window by that delta.
std::int32_t __fastcall resize_action_panel_4643df(
    void* object, void*, std::int32_t rows) noexcept;

// Native function 0x0046403F. Send zero-argument message 0x102A to the action
// control.
void __fastcall notify_action_panel_changed(void* object, void*) noexcept;

// Native function 0x00463ECD. Walk the child-window style chain to its top
// level, then allow the panel only when capture depth is zero and the exact
// native dialog-owner lookup finds no registered owner.
std::uint32_t __fastcall action_panel_available_463ecd(
    void* object, void*) noexcept;

// Native function 0x00463636. Forward a child window to the verified native
// attach routine with the receiver as the secondary object.
void __fastcall attach_action_window_child_463636(
    void* object, void*, void* child) noexcept;

// Native function 0x0046364F. Destroy the child window at offset 0x08, ignore
// the DestroyWindow result, then clear the dialog and control handles.
void __fastcall destroy_action_window_46364f(void* object, void*) noexcept;

// Native function 0x00463691. Handle action-window sizing, click-record
// probing and command repaint before falling back to vtable offset 0x04.
std::uint32_t __fastcall route_action_window_message_463691(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

// Native function 0x0046305A. Hide the child window for a zero selector and
// show it with SW_SHOW for every nonzero selector, observing the full dword.
void __fastcall set_action_window_visible_46305a(
    void* object, void*, std::int32_t visible) noexcept;

// Native function 0x00463E67. Increment the unsigned capture-depth counter and
// release mouse capture only when the action control currently owns it.
void __fastcall begin_action_panel_capture_463e67(void* object, void*) noexcept;

// Native function 0x00463F36. Increment the window-update counter and lock
// painting on the first nesting level using the dialog window at offset 0x0C.
void __fastcall begin_action_panel_update_463f36(void* object, void*) noexcept;

// Native function 0x00463F67. Decrement the window-update counter, clamp every
// non-positive result to zero and unlock painting when the count reaches zero.
void __fastcall end_action_panel_update_463f67(void* object, void*) noexcept;

// Native function 0x00464FEF. Clear the dialog and control handles, byte 0x14,
// the item array and capture-related state, releasing the array first when set.
void __fastcall reset_action_panel_state_464fef(void* object, void*) noexcept;

// Native function 0x00464E1F. Toggle the selected item, publish the item object
// through message 0x1030, then store the item or -1 as the previous selection.
void __fastcall update_action_panel_item_464e1f(
    void* object, void*, std::int32_t item_index) noexcept;

// Native function 0x00464F8E. If the panel is available and has an item, send
// the draw request and forward the terminal selection value 0xFFFFFFFF.
void __fastcall select_action_panel_current_item_464f8e(
    void* object, void*) noexcept;

// Native function 0x00465225. Validate a captured action control and redraw its
// current item when the native query result is not the selected state.
std::uint32_t __fastcall validate_action_panel_capture_465225(
    void* object, void*) noexcept;

// Native function 0x00464E90. Route an action-control pointer event through
// availability, item selection, redraw and capture setup. Preserve the
// native ineffective 16-bit key guard and 0x205 terminal area cleanup path.
std::uint32_t __fastcall handle_action_panel_pointer_464e90(
    void* object, void*, void* pointer_window, std::uint32_t key_flags,
    std::uint16_t area_code) noexcept;

// Native function 0x004652B9. Walk the dialog to its top-level window, handle
// active-panel down/activate messages around a capture-depth guard, and forward
// every other message to the top-level window.
void __fastcall relay_action_panel_pointer_4652b9(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

// Native function 0x00465053. Dispatch the action panel's resize, close,
// keyboard, command, pointer and activation messages through their native
// virtual methods, with exact fallback and focus behavior.
std::uint32_t __fastcall dispatch_action_panel_input_465053(
    void* object, void*, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

// Native function 0x004651F7. Apply the shared palette to the supplied DC and
// then run the native action-panel drawing pass, returning one unconditionally.
std::uint32_t __fastcall paint_action_panel_4651f7(
    void* object, void*, void* device_context) noexcept;

// Native function 0x00464994. Destroy the four fixed 0x10C-byte action-panel
// objects at 0x004B6168 through the verified range-destruction primitive.
void __cdecl destroy_fixed_action_panel_objects_464994() noexcept;

// Native function 0x00464A44. Find the child at the control origin and attach
// it to the embedded selection object only when it is non-null and not the
// control window itself.
void __fastcall attach_action_child_at_origin_464a44(void* object, void*) noexcept;

// Native function 0x0046400E. Send 0x1004 to the control and, only when that
// result is non-zero, query the control count with message 0x1027.
std::intptr_t __fastcall query_action_panel_item_count_46400e(
    void* object, void*) noexcept;

// Native function 0x00464239. Query the control rectangle, apply the special
// fixed-height or suppressed-layout branches, and update the cached height only
// when message 0x100E returns non-zero.
std::intptr_t __fastcall layout_action_panel_rectangle_464239(
    void* object, void*, void* rectangle) noexcept;

// Native function 0x004649AF. Query the client and row rectangles, derive the
// first and exclusive ending row from the control count, select each row color
// by the native absolute-parity rule and draw every visible row.
void __fastcall draw_action_panel_rows_4649af(
    void* object, void*, void* device_context) noexcept;

}  // namespace caocao::native
