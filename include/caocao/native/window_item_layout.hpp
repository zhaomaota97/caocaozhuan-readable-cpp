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

struct WindowItemLayoutDependencies {
  WindowLayoutIsWindowEntry is_window;
  WindowLayoutRectangleEntry get_window_rectangle;
  WindowLayoutRectangleEntry get_client_rectangle;
  WindowLayoutSetPositionEntry set_window_position;
  WindowLayoutResourceEntry query_resource;
  WindowLayoutMeasureItemEntry measure_item;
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

}  // namespace caocao::native
