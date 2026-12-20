#pragma once

#include <cstdint>

namespace caocao::native {

using WindowTransitionIsWindowEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowTransitionIsWindowVisibleEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using WindowTransitionLockEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowTransitionGetDeviceContextEntry = void* (__stdcall*)(
    void* window) noexcept;
using WindowTransitionReleaseDeviceContextEntry = std::int32_t (__stdcall*)(
    void* window, void* device_context) noexcept;
using WindowTransitionInvalidateRectEntry = std::int32_t (__stdcall*)(
    void* window, const void* rectangle, std::int32_t erase) noexcept;
using WindowTransitionUpdateWindowEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using WindowTransitionGetClientRectEntry = std::int32_t (__stdcall*)(
    void* window, void* rectangle) noexcept;
using WindowTransitionSendMessageEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;
using WindowTransitionShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using WindowTransitionSetWindowPosEntry = std::int32_t (__stdcall*)(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept;
using WindowTransitionSwapHeapRetryEntry = std::uint32_t (__cdecl*)(
    std::uint32_t value) noexcept;
using WindowTransitionAllocateEntry = void* (__cdecl*)(
    std::uint32_t size) noexcept;
using WindowTransitionFreeEntry = void (__cdecl*)(void* block) noexcept;
using WindowTransitionSelectSurfaceEntry = void (__cdecl*)(
    std::int32_t surface_index) noexcept;
using WindowTransitionCaptureSurfaceEntry = void (__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, std::uint8_t* bitmap) noexcept;
using WindowTransitionInitializeSurfacePayloadEntry = std::int32_t (__cdecl*)(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept;
using WindowTransitionResizeSurfaceEntry = std::int32_t (__cdecl*)(
    void* surface, const void* bits, std::uint32_t width,
    std::uint32_t height) noexcept;
using WindowTransitionSurfaceU32Entry = std::uint32_t (__cdecl*)(
    const void* surface) noexcept;
using WindowTransitionSurfaceDestroyEntry = void (__cdecl*)(
    void* surface) noexcept;
using WindowTransitionMethodEntry = void (__cdecl*)(void* object) noexcept;
using WindowTransitionSurfaceInitializeEntry = void* (__cdecl*)(
    void* object, void* device_context) noexcept;
using WindowTransitionSurfaceRefreshEntry = void* (__cdecl*)(
    void* object) noexcept;
using WindowTransitionImageListMeasureEntry =
    std::int32_t (__fastcall*)(void* holder, void* unused_edx) noexcept;
using WindowTransitionImageListRenderEntry = std::int32_t (__fastcall*)(
    void* surface, void* unused_edx, void* device_context, std::int32_t x,
    std::int32_t y, std::uint32_t mask_flag,
    std::uint32_t draw_flags) noexcept;
using WindowTransitionCreateCompatibleDcEntry = void* (__stdcall*)(
    void* device_context) noexcept;
using WindowTransitionObjectFieldEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using WindowTransitionSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using WindowTransitionBitBltEntry = std::int32_t (__stdcall*)(
    void* destination, std::int32_t destination_x, std::int32_t destination_y,
    std::int32_t width, std::int32_t height, void* source,
    std::int32_t source_x, std::int32_t source_y,
    std::uint32_t raster_operation) noexcept;
using WindowTransitionDeleteDeviceContextEntry = std::int32_t (__stdcall*)(
    void* device_context) noexcept;
using WindowTransitionBeginPaintEntry = void* (__stdcall*)(
    void* window, void* paint) noexcept;
using WindowTransitionEndPaintEntry = std::int32_t (__stdcall*)(
    void* window, const void* paint) noexcept;
using WindowTransitionDispatchEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::int32_t message,
    void* device_context, std::uint32_t parameter) noexcept;
using WindowTransitionAttachToolbarEntry = void (__fastcall*)(
    void* object, void* unused_edx, void* window) noexcept;
using WindowTransitionCreateToolbarEntry = void* (__stdcall*)(
    void* parent, std::uint32_t style, std::uint32_t id,
    std::int32_t bitmap_count, void* bitmap_instance,
    std::uint32_t bitmap_id, void* buttons, std::int32_t button_count,
    std::int32_t button_width, std::int32_t button_height,
    std::int32_t bitmap_width, std::int32_t bitmap_height,
    std::uint32_t structure_size) noexcept;
using WindowTransitionCreateWindowExEntry = void* (__stdcall*)(
    std::uint32_t extended_style, const void* class_name,
    const void* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height, void* parent,
    void* menu, void* instance, void* parameter) noexcept;
using WindowTransitionSetParentEntry = void* (__stdcall*)(
    void* child, void* parent) noexcept;
using WindowTransitionMoveWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y, std::int32_t width,
    std::int32_t height, std::int32_t repaint) noexcept;
using WindowTransitionLoadSurfaceResourceEntry = std::uint32_t (__fastcall*)(
    void* surface, void* unused_edx, void* instance,
    std::uint32_t resource_id) noexcept;
using WindowTransitionCreateTextWindowEntry = void* (__fastcall*)(
    void* object, void* unused_edx, void* parent, void* companion,
    std::uint32_t field_value, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t selector) noexcept;
using WindowTransitionCreateActionWindowEntry = void* (__fastcall*)(
    void* object, void* unused_edx, void* parent, std::uint32_t bitmap_id,
    std::int32_t x, std::int32_t y, std::int32_t visible) noexcept;
using WindowTransitionIsWindowEnabledEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using WindowTransitionImageListIconEntry = void* (__fastcall*)(
    void* holder, void* unused_edx) noexcept;
using WindowTransitionImageListSizeEntry = void (__fastcall*)(
    void* holder, void* unused_edx, std::int32_t* width,
    std::int32_t* height) noexcept;
using WindowTransitionImageListDrawEntry = void (__fastcall*)(
    void* holder, void* unused_edx, void* device_context,
    std::int32_t x, std::int32_t y) noexcept;
using WindowTransitionDrawStateEntry = std::int32_t (__stdcall*)(
    void* device_context, void* brush, void* callback, void* data,
    std::uint32_t parameter, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::uint32_t flags) noexcept;
using WindowTransitionDestroyIconEntry = std::int32_t (__stdcall*)(
    void* icon) noexcept;
using WindowTransitionGetSysColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using WindowTransitionCreateSolidBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using WindowTransitionFillRectEntry = std::int32_t (__stdcall*)(
    void* device_context, const void* rectangle, void* brush) noexcept;
using WindowTransitionDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using WindowTransitionEraseBackgroundEntry = std::uint32_t (__cdecl*)(
    void* device_context, void* window, const void* rectangle,
    std::int32_t flags, const void* point) noexcept;

struct WindowTransitionDependencies {
  WindowTransitionIsWindowEntry is_window;
  WindowTransitionLockEntry lock_window_update;
  WindowTransitionMethodEntry release_string_object_462d7c;
  WindowTransitionMethodEntry deactivate_string_object_462dc9;
  WindowTransitionMethodEntry release_secondary_object_46308d;
  WindowTransitionMethodEntry deactivate_secondary_object_463111;
  WindowTransitionIsWindowVisibleEntry is_window_visible;
  WindowTransitionGetDeviceContextEntry get_device_context;
  WindowTransitionReleaseDeviceContextEntry release_device_context;
  WindowTransitionInvalidateRectEntry invalidate_rect;
  WindowTransitionUpdateWindowEntry update_window;
  WindowTransitionMethodEntry begin_visible_462bde;
  WindowTransitionMethodEntry end_visible_462cf4;
  WindowTransitionSurfaceInitializeEntry initialize_surface_409b08;
  WindowTransitionSurfaceRefreshEntry refresh_surface_40a51c;
  WindowTransitionGetClientRectEntry get_client_rect;
  WindowTransitionSendMessageEntry send_message;
  WindowTransitionShowWindowEntry show_window;
  WindowTransitionSetWindowPosEntry set_window_pos;
  WindowTransitionSwapHeapRetryEntry swap_heap_retry_480ff0;
  WindowTransitionAllocateEntry allocate_heap_block_480fe0;
  WindowTransitionFreeEntry free_heap_block_481020;
  WindowTransitionSelectSurfaceEntry select_surface_47cae3;
  WindowTransitionCaptureSurfaceEntry capture_surface_47e251;
  WindowTransitionInitializeSurfacePayloadEntry initialize_surface_payload_40979d;
  WindowTransitionResizeSurfaceEntry resize_surface_40995f;
  WindowTransitionSurfaceU32Entry surface_height_409c11;
  WindowTransitionSurfaceU32Entry surface_width_409bf2;
  WindowTransitionSurfaceDestroyEntry destroy_surface_409caa;
  WindowTransitionImageListMeasureEntry image_list_height_40b7bc;
  WindowTransitionImageListMeasureEntry image_list_width_40b78d;
  WindowTransitionImageListRenderEntry render_image_list_40a1c2;
  WindowTransitionCreateCompatibleDcEntry create_compatible_dc;
  WindowTransitionObjectFieldEntry object_field_472840;
  WindowTransitionSelectObjectEntry select_object;
  WindowTransitionBitBltEntry bit_blt;
  WindowTransitionDeleteDeviceContextEntry delete_compatible_dc;
  WindowTransitionBeginPaintEntry begin_paint;
  WindowTransitionEndPaintEntry end_paint;
  WindowTransitionDispatchEntry dispatch_window_message;
  WindowTransitionCreateToolbarEntry create_toolbar;
  WindowTransitionAttachToolbarEntry attach_toolbar_46280a;
  WindowTransitionCreateWindowExEntry create_window_ex;
  WindowTransitionSetParentEntry set_parent;
  WindowTransitionMoveWindowEntry move_window;
  WindowTransitionLoadSurfaceResourceEntry load_surface_resource_40971d;
  WindowTransitionCreateTextWindowEntry create_text_window_462a32;
  WindowTransitionCreateActionWindowEntry create_action_window_462f79;
  WindowTransitionIsWindowEnabledEntry is_window_enabled;
  WindowTransitionImageListSizeEntry image_list_size_40b7eb;
  WindowTransitionImageListIconEntry image_list_icon_40b80c;
  WindowTransitionImageListDrawEntry image_list_draw_40b75f;
  WindowTransitionDrawStateEntry draw_state;
  WindowTransitionDestroyIconEntry destroy_icon;
  WindowTransitionGetSysColorEntry get_sys_color;
  WindowTransitionCreateSolidBrushEntry create_solid_brush;
  WindowTransitionFillRectEntry fill_rect;
  WindowTransitionDeleteObjectEntry delete_object;
  WindowTransitionEraseBackgroundEntry erase_background_47109e;
};

WindowTransitionDependencies& window_transition_dependencies() noexcept;
void reset_window_transition_dependencies() noexcept;

// Readable backing storage for the native fixed window object at 0x004B6A98.
void* transition_window_object_4b6a98() noexcept;

// Native function 0x00462BDE. Query the client rectangle, allocate exactly
// width * height bytes with the retry flag suspended, capture that client area
// into the object's bitmap surface, attach the created bitmap to the window and
// hide the companion visibility window before restoring renderer state.
void begin_visible_window_462bde(void* object) noexcept;

// Native function 0x00462CF4. Ask the window whether it may become visible. On
// a nonzero result show the companion window, clear the attached bitmap and
// resize the window to the surface dimensions plus the native two-pixel border.
// The surface teardown is unconditional.
void end_visible_window_462cf4(void* object) noexcept;

// Native function 0x00462D7C. Initialize the window once when it and its
// visibility window are valid and the native activation counter is zero, then
// increment that counter with 32-bit wraparound.
void retain_window_activation_462d7c(void* object) noexcept;

// Native function 0x00462DC9. Decrement the activation counter, deactivate on
// an exact zero-to-zero transition when the window is valid, and clamp only a
// negative result back to zero.
void release_window_activation_462dc9(void* object) noexcept;

// Native function 0x0046308D. Initialize the bitmap surface once when the
// window is valid and its counter is zero, refresh the window, then increment.
void retain_window_surface_46308d(void* object) noexcept;

// Native function 0x00463111. Decrement the surface counter and, on an exact
// zero-to-zero transition when the window is valid, rebuild the bitmap surface
// and refresh the window. Only a negative result is clamped back to zero.
void release_window_surface_463111(void* object) noexcept;

// Native function 0x0046337D. Store an optional image list and, when present,
// resize the object window to its queried icon width and height plus two.
void set_window_image_list_46337d(
    void* object, void*, std::uint32_t image_list) noexcept;

// Native function 0x004633CF. Store the image object and, when an image list is
// attached and the window visible, invalidate and update the complete window.
void set_window_image_4633cf(
    void* object, void*, std::uint32_t image) noexcept;

// Native function 0x0046341D. Apply the image-list/window geometry selector and
// then the image selector in the native call order.
void move_window_image_46341d(
    void* object, void*, std::uint32_t image_list,
    std::uint32_t image) noexcept;

// Native function 0x0046359E. Return the existing window unchanged when
// IsWindow succeeds. Otherwise pass all thirteen arguments to CreateToolbarEx,
// attach a successfully created toolbar, and initialize the three toolbar
// fields even when creation fails.
void* create_toolbar_46359e(
    void* object, void*, void* parent, std::uint32_t style,
    std::uint32_t id, std::int32_t bitmap_count, void* bitmap_instance,
    std::uint32_t bitmap_id, void* buttons, std::int32_t button_count,
    std::int32_t button_width, std::int32_t button_height,
    std::int32_t bitmap_width, std::int32_t bitmap_height,
    std::uint32_t structure_size) noexcept;

// Native function 0x00462A32. Create the fixed child-window class, attach it,
// and when the companion is valid reparent and size it before activating the
// selected content.
void* __fastcall create_text_window_462a32(
    void* object, void* unused_edx, void* parent, void* companion,
    std::uint32_t field_value, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height,
    std::int32_t selector) noexcept;

// Native function 0x00462F79. Load the fixed bitmap resource, create the
// fixed action-window class at its surface dimensions, attach it, initialize
// the nested surface through the empty or window-DC branch, and set visibility.
void* __fastcall create_action_window_462f79(
    void* object, void* unused_edx, void* parent, std::uint32_t bitmap_id,
    std::int32_t x, std::int32_t y, std::int32_t visible) noexcept;

// Native functions 0x00475D21 and 0x00476063. Construct the fixed window
// module used by the title and session screens while preserving window reuse,
// toolbar creation, child-window order and the initial module fields.
void* __fastcall construct_session_window_475d21(
    void* object, void* unused_edx, void* parent) noexcept;
void* __fastcall construct_title_window_476063(
    void* object, void* unused_edx, void* parent) noexcept;

// Native function 0x00472403. Center the selected image-list icon horizontally
// in a rectangle and vertically between its top and bottom edges. Draw the
// enabled image through 0x0040B75F, or render a disabled icon through DrawStateA
// and destroy it afterwards. Flag bit one mirrors the image at the left edge;
// the original disabled path deliberately uses the queried width for the first
// square draw and the queried height for the mirrored square draw.
void __cdecl draw_window_image_472403(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept;

// Native function 0x00463442. Invalidate on WM_SETREDRAW, paint the enabled
// image list or disabled icon through DrawStateA on WM_PAINT, and clear the
// client area with the system face color on WM_ERASEBKGND when the native
// background helper reports false. Other messages use vtable +0x04.
std::uint32_t handle_toolbar_window_message_463442(
    void* object, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept;

// Native function 0x0046337D's sibling drawing selector 0x00463183. Draw the
// attached surface directly for selector zero, or perform the native
// compatible-DC blend sequence for every nonzero selector.
void render_window_image_463183(void* object, std::int32_t mode) noexcept;

// Native function 0x004632B1. Handle paint message 0x0F through the attached
// surface, otherwise forward all three arguments to virtual method +0x04.
std::uint32_t handle_window_message_4632b1(
    void* object, std::int32_t message, void* device_context,
    std::uint32_t parameter) noexcept;

// Native function 0x00462B2C. Selector zero hides the companion window and
// conditionally restores the captured item bitmap and shrinks the window to
// its surface dimensions plus two. Nonzero selectors show an empty companion
// or begin the captured visibility transition.
void __fastcall activate_window_content_462b2c(
    void* object, void* unused_edx, std::int32_t selector) noexcept;

// Native function 0x00462E1A. When the activation count is positive, capture
// the complete client rectangle into the nested surface, repaint it into the
// companion window and hide that companion before restoring renderer state.
void __fastcall refresh_window_surface_462e1a(
    void* object, void* unused_edx) noexcept;

// Native function 0x00475E67. Lock the top-level window, switch the three
// text-group objects and two action-panel objects to the requested selector,
// unlock paint and store the selector at +0x10C.
void __fastcall set_window_content_visible_475e67(
    void* object, void* unused_edx, std::int32_t selector) noexcept;

// Native function 0x00475FC7. When the top-level window is valid, refresh the
// text group selected by an exact selector of zero, one or two.
void __fastcall refresh_selected_window_surface_475fc7(
    void* object, void* unused_edx, std::int32_t selector) noexcept;

// Native function 0x00475EFA. Invoke three 0x00462D7C releases followed by
// two 0x0046308D releases on fixed subobjects of the supplied window object.
void release_transition_object_475efa(void* object) noexcept;

// Native function 0x00475F45. Lock the object window, invoke three 0x00462DC9
// operations, unlock, then invoke two 0x00463111 operations. Each lock is
// guarded by a separate IsWindow call against the same object handle.
void flush_transition_object_475f45(void* object) noexcept;

}  // namespace caocao::native
