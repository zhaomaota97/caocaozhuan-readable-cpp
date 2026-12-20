#pragma once

#include <cstdint>

namespace caocao::native {

struct NativeLayoutRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct NativeLayoutSize {
  std::int32_t width;
  std::int32_t height;
};

struct NativeLayoutPoint {
  std::int32_t x;
  std::int32_t y;
};

using WindowLayoutIsWindowEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowLayoutRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeLayoutRectangle* rectangle) noexcept;
using WindowLayoutSetPositionEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using WindowLayoutResourceEntry = std::uint32_t (__cdecl*)(
    std::uint32_t identifier) noexcept;
using WindowLayoutMeasureItemEntry = NativeLayoutSize* (__fastcall*)(
    void* receiver, void* unused_edx, NativeLayoutSize* size) noexcept;
using WindowLayoutDialogItemEntry = void* (__stdcall*)(
    void* parent, std::int32_t identifier) noexcept;
using WindowLayoutInstallTrackerEntry = void (__fastcall*)(
    void* holder, void* unused_edx, void* window) noexcept;
using WindowLayoutRecordByteEntry = std::uint32_t (__fastcall*)(
    void* record, void* unused_edx) noexcept;
using WindowLayoutReadU32Entry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using WindowLayoutMoveImageEntry = void (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t image_list,
    std::uint32_t image) noexcept;
using WindowLayoutPopulatePanelEntry = void (__fastcall*)(
    void* record, void* unused_edx, void* parent, std::uint32_t index,
    std::uint32_t offset_28, std::uint32_t offset_29) noexcept;
using WindowLayoutDrawStateEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;
using WindowLayoutInitializeRenderBlockEntry = void* (__fastcall*)(
    void* block, void* unused_edx, std::uint32_t first,
    std::uint32_t second, std::uint32_t third,
    std::uint32_t count) noexcept;
using WindowLayoutRenderStyledEntry = void (__fastcall*)(
    void* block, void* unused_edx, void* device_context,
    NativeLayoutRectangle* rectangle, void* text,
    std::uint32_t mode) noexcept;
using WindowLayoutActivationEntry = void (__fastcall*)(
    void* receiver, std::int32_t value) noexcept;
using WindowLayoutReadStateEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using WindowLayoutNotifyEntry = void (__cdecl*)(
    void* window, std::uint32_t field, std::uint8_t first,
    std::uint8_t second) noexcept;
using WindowLayoutDispatchBaseEntry = std::uint32_t (__fastcall*)(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;
using WindowLayoutGetCaptureEntry = void* (__stdcall*)() noexcept;
using WindowLayoutSetCaptureEntry = void* (__stdcall*)(void* window) noexcept;
using WindowLayoutReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;
using WindowLayoutClientToScreenEntry = std::int32_t (__stdcall*)(
    void* window, NativeLayoutPoint* point) noexcept;
using WindowLayoutPointInRectEntry = std::int32_t (__stdcall*)(
    const NativeLayoutRectangle* rectangle,
    const NativeLayoutPoint* point) noexcept;
using WindowLayoutSetDlgItemTextEntry = std::int32_t (__stdcall*)(
    void* dialog, std::int32_t identifier, const char* text) noexcept;
using WindowLayoutEnableWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t enabled) noexcept;
using WindowLayoutFormatTextEntry = std::int32_t (__cdecl*)(
    char* output, const char* format, std::uint32_t first,
    std::uint32_t second) noexcept;
using WindowLayoutFormatItemNameEntry = void (__cdecl*)(
    char* text, std::int32_t item_index) noexcept;
using WindowLayoutOpenItemEntry = std::intptr_t (__fastcall*)(
    void* slot, void* unused_edx, std::uint32_t ordinal,
    std::uint32_t item_index, void* parent) noexcept;
using WindowLayoutSetScrollPosEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept;
using WindowLayoutClientInParentEntry = std::int32_t (__cdecl*)(
    void* window, NativeLayoutRectangle* rectangle) noexcept;
using WindowLayoutGetParentEntry = void* (__stdcall*)(void* window) noexcept;
using WindowLayoutMoveWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;

struct WindowItemLayoutDependencies {
  WindowLayoutIsWindowEntry is_window;
  WindowLayoutRectangleEntry get_window_rectangle;
  WindowLayoutRectangleEntry get_client_rectangle;
  WindowLayoutSetPositionEntry set_window_position;
  WindowLayoutResourceEntry query_resource;
  WindowLayoutMeasureItemEntry measure_item;
  WindowLayoutDialogItemEntry get_dialog_item;
  WindowLayoutInstallTrackerEntry install_window_tracker;
  WindowLayoutRecordByteEntry read_record_byte;
  WindowLayoutReadU32Entry read_global_u32;
  WindowLayoutMoveImageEntry move_window_image;
  WindowLayoutPopulatePanelEntry populate_panel;
  WindowLayoutDrawStateEntry draw_item_state;
  WindowLayoutInitializeRenderBlockEntry initialize_render_block;
  WindowLayoutRenderStyledEntry render_styled_text;
  WindowLayoutActivationEntry set_activation;
  WindowLayoutReadStateEntry read_state;
  WindowLayoutNotifyEntry notify_40bef7;
  WindowLayoutDispatchBaseEntry dispatch_base;
  WindowLayoutGetCaptureEntry get_capture;
  WindowLayoutSetCaptureEntry set_capture;
  WindowLayoutReleaseCaptureEntry release_capture;
  WindowLayoutClientToScreenEntry client_to_screen;
  WindowLayoutPointInRectEntry point_in_rectangle;
  WindowLayoutSetDlgItemTextEntry set_dialog_item_text;
  WindowLayoutEnableWindowEntry enable_window;
  WindowLayoutFormatTextEntry format_text;
  WindowLayoutFormatItemNameEntry format_item_name;
  WindowLayoutRecordByteEntry record_visible;
  WindowLayoutOpenItemEntry open_item;
  WindowLayoutSetScrollPosEntry set_scroll_position;
  WindowLayoutClientInParentEntry get_client_in_parent;
  WindowLayoutGetParentEntry get_parent;
  WindowLayoutMoveWindowEntry move_window;
};

WindowItemLayoutDependencies& window_item_layout_dependencies() noexcept;
void reset_window_item_layout_dependencies() noexcept;

// Native function 0x004703F5. Store the native item origin and move the item
// window without resizing or changing its Z-order.
void __fastcall move_item_4703f5(
    void* receiver, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept;

// Native function 0x00470431. Return zero dimensions for an invalid window;
// otherwise subtract the signed window rectangle edges and write the wrapped
// 32-bit width and height to the caller buffer.
NativeLayoutSize* __fastcall measure_item_470431(
    void* receiver, void* unused_edx, NativeLayoutSize* size) noexcept;

// Native function 0x00470664. Query resource receiver[0x10] + 3 and return
// only the zero-extended low byte of the native result.
std::uint8_t __fastcall item_visible_470664(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0047024B. Store the stack value at receiver +0x14 only
// when the item-visible query returns a nonzero byte.
void __fastcall set_item_activation_47024b(
    void* receiver, std::int32_t value) noexcept;

// Native function 0x004708F1. Subtract the non-client window border from the
// target rectangle, use signed native quotient/remainder arithmetic against
// the measured item size, and align one of the eight supported edges.
std::int32_t __fastcall align_item_rectangle_4708f1(
    void* receiver, void* unused_edx, std::int32_t mode,
    NativeLayoutRectangle* target) noexcept;

// Native function 0x00470103. Resolve dialog item 0x415, install it as the
// tracked window for receiver +0x2C, select the 0x19-byte record at receiver
// +0x24, move image-list slot 0x00492E14 to the record byte at +0x13 and then
// populate the product panel with the parent, full index and two byte fields.
void __fastcall refresh_item_product_panel_470103(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0047018C. Draw the item state, resolve dialog item 0x565
// and, only when the supplied window is that item, initialize a 0x20-byte
// render block with receiver byte 0x29 and constants 100/100/0x26, query the
// window client rectangle and render mode five over it.
void __fastcall paint_item_state_47018c(
    void* receiver, void* unused_edx, void* device_context,
    void* window) noexcept;

// Native function 0x00470493. Refresh the selected item's two labels and image
// according to item visibility while preserving native formatting and call
// order.
void __fastcall refresh_item_details_470493(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0047026D. Apply the item mouse-capture state machine for
// messages 0x0200, 0x0201, 0x0202, 0x0204, 0x0205 and 0x0215, then dispatch
// every message through virtual slot [receiver vtable + 4] in native order.
std::uint32_t __fastcall dispatch_item_mouse_message_47026d(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

// Native function 0x0047072D. Rebuild all 0x68 item rows, count created and
// visible rows, then size and center the item dialog from the measured first
// row using native wrapping arithmetic.
void __fastcall rebuild_item_list_47072d(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
