#pragma once

#include <caocao/native/window_item_layout.hpp>

#include <cstdint>

namespace caocao::native {

struct NativeScrollInfo {
  std::uint32_t size;
  std::uint32_t mask;
  std::int32_t minimum;
  std::int32_t maximum;
  std::uint32_t page;
  std::int32_t position;
  std::int32_t track_position;
};

using WindowScrollPositionEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t bar) noexcept;
using WindowScrollSetPositionEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t bar, std::int32_t position,
    std::int32_t redraw) noexcept;
using WindowScrollRangeEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t bar, std::int32_t* minimum,
    std::int32_t* maximum) noexcept;
using WindowScrollSetInfoEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t bar, NativeScrollInfo* information,
    std::int32_t redraw) noexcept;
using WindowScrollLockEntry = std::int32_t (__stdcall*)(void* window) noexcept;
using WindowScrollExEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t x, std::int32_t y,
    const NativeLayoutRectangle* scroll_rectangle,
    const NativeLayoutRectangle* clip_rectangle, void* update_region,
    NativeLayoutRectangle* update_rectangle, std::uint32_t flags) noexcept;
using WindowScrollInvalidateEntry = std::int32_t (__stdcall*)(
    void* window, const NativeLayoutRectangle* rectangle,
    std::int32_t erase) noexcept;
using WindowScrollMoveItemEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, std::int32_t x,
    std::int32_t y) noexcept;

struct WindowScrollLayoutDependencies {
  WindowLayoutMeasureItemEntry measure_item;
  WindowScrollMoveItemEntry move_item;
  WindowScrollPositionEntry get_scroll_position;
  WindowScrollSetPositionEntry set_scroll_position;
  WindowScrollRangeEntry get_scroll_range;
  WindowScrollSetInfoEntry set_scroll_info;
  WindowScrollLockEntry lock_window_update;
  WindowLayoutRectangleEntry get_client_rectangle;
  WindowScrollExEntry scroll_window_ex;
  WindowScrollInvalidateEntry invalidate_rectangle;
};

WindowScrollLayoutDependencies& window_scroll_layout_dependencies() noexcept;
void reset_window_scroll_layout_dependencies() noexcept;

// Native function 0x00470B00. Recompute columns and visible pages from the
// packed 16-bit dimensions, retain a proportional scroll position, reposition
// all fifty item slots while window updates are locked, and publish the native
// scroll-info record.
void __fastcall layout_scroll_items_470b00(
    void* receiver, void* unused_edx, std::int32_t width,
    std::int32_t height) noexcept;

// Native function 0x00470C62. Clamp a requested scroll position, scroll the
// item client rectangle with the native signed arithmetic, invalidate the
// partial and following rows at the end boundary, and update the scroll bar.
void __fastcall scroll_items_to_470c62(
    void* receiver, void* unused_edx, std::int32_t position) noexcept;

// Native function 0x00470DF3. Translate native scroll-bar actions zero through
// seven into a target position, using the signed low 16 bits for action five,
// then dispatch to 0x00470C62.
void __fastcall dispatch_scroll_action_470df3(
    void* receiver, void* unused_edx, std::int32_t action,
    std::int16_t position) noexcept;

}  // namespace caocao::native
