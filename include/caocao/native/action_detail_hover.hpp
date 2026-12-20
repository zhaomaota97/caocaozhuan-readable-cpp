#pragma once

#include <cstdint>

namespace caocao::native {

using ActionHoverGetCursorPosEntry = std::int32_t (__stdcall*)(
    std::int32_t*) noexcept;
using ActionHoverWindowFromPointEntry = void* (__stdcall*)(
    std::int32_t, std::int32_t) noexcept;
using ActionHoverWindowEntry = void* (__stdcall*)(void*) noexcept;
using ActionHoverGetDlgItemEntry = void* (__stdcall*)(
    void*, std::int32_t) noexcept;
using ActionHoverGetWindowRectEntry = std::int32_t (__stdcall*)(
    void*, std::int32_t*) noexcept;
using ActionHoverPtInRectEntry = std::int32_t (__stdcall*)(
    const std::int32_t*, std::int32_t, std::int32_t) noexcept;
using ActionHoverSetCaptureEntry = void* (__stdcall*)(void*) noexcept;
using ActionHoverRedrawWindowEntry = std::int32_t (__stdcall*)(
    void*, const void*, void*, std::uint32_t) noexcept;
using ActionHoverGetCaptureEntry = void* (__stdcall*)() noexcept;
using ActionHoverReleaseCaptureEntry = std::int32_t (__stdcall*)() noexcept;

struct ActionDetailHoverDependencies {
  ActionHoverGetCursorPosEntry get_cursor_pos;
  ActionHoverWindowFromPointEntry window_from_point;
  ActionHoverWindowEntry get_parent;
  ActionHoverGetDlgItemEntry get_dlg_item;
  ActionHoverGetWindowRectEntry get_window_rect;
  ActionHoverPtInRectEntry point_in_rectangle;
  ActionHoverSetCaptureEntry set_capture;
  ActionHoverRedrawWindowEntry redraw_window;
  ActionHoverGetCaptureEntry get_capture;
  ActionHoverReleaseCaptureEntry release_capture;
};

ActionDetailHoverDependencies& action_detail_hover_dependencies() noexcept;
void reset_action_detail_hover_dependencies() noexcept;

// Native function 0x0047733C. Resolve the cursor window, then test the three
// action-detail rows assembled from controls 0x56F/0x572/0x575 and their paired
// description controls 0x579/0x578/0x57A. Return 0xFF when no row is hit.
std::uint8_t __cdecl action_detail_hover_index_47733c(void* parent) noexcept;

// Native function 0x00477442. Preserve the native comparison that masks the
// selector to 16 bits and then compares it with 32-bit 0xFFFFFFFF, which cannot
// match; resolve the hovered row and capture only for rows zero through two.
std::int32_t __cdecl begin_action_detail_hover_477442(
    void* parent, std::uint32_t selector) noexcept;

// Native function 0x0047748B. When the hovered row changes, redraw the old and
// new controls in native order, release capture when leaving all rows and store
// the new row byte.
void __cdecl update_action_detail_hover_47748b(
    void* parent, std::uint8_t* state) noexcept;

}  // namespace caocao::native
