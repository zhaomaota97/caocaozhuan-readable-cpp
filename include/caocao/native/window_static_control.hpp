#pragma once

#include <caocao/native/window_control_text.hpp>

#include <cstdint>

namespace caocao::native {

struct NativeBitmapHeader {
  std::int32_t type;
  std::int32_t width;
  std::int32_t height;
  std::uint16_t width_bytes;
  std::uint16_t planes;
  std::uint16_t bits_per_pixel;
  void* bits;
};

struct NativeIconInfo {
  std::int32_t icon;
  std::uint32_t hotspot_x;
  std::uint32_t hotspot_y;
  void* mask_bitmap;
  void* color_bitmap;
};

using StaticControlGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using StaticControlGetClassNameEntry = std::int32_t (__stdcall*)(
    void* window, char* name, std::int32_t capacity) noexcept;
using StaticControlCompareClassNameEntry = std::int32_t (__cdecl*)(
    const char* left, const char* right) noexcept;
using StaticControlIsWindowEnabledEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using StaticControlSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using StaticControlDrawBackgroundEntry = std::uint32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept;
using StaticControlDrawButtonEntry = void (__cdecl*)(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept;
using StaticControlGetClientRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeControlRectangle* rectangle) noexcept;
using StaticControlGetIconInfoEntry = std::int32_t (__stdcall*)(
    void* icon, NativeIconInfo* information) noexcept;
using StaticControlGetObjectEntry = std::int32_t (__stdcall*)(
    void* object, std::int32_t size, void* output) noexcept;
using StaticControlDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using StaticControlDrawStateEntry = std::int32_t (__stdcall*)(
    void* device_context, void* brush, void* callback, std::intptr_t data,
    std::uintptr_t data_parameter, std::int32_t x, std::int32_t y,
    std::int32_t width,
    std::int32_t height, std::uint32_t flags) noexcept;
using StaticControlDrawIconEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t x, std::int32_t y,
    void* icon) noexcept;
using StaticControlGlobalPredicateEntry = bool (__fastcall*)(
    const void* state) noexcept;
using StaticControlGetSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using StaticControlDrawCaptionTextEntry = std::int32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t format,
    std::uint32_t text_color, NativeControlRectangle* rectangle,
    void* parameters, std::int32_t shadow) noexcept;
using StaticControlCreateRectangleRegionEntry = void* (__stdcall*)(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept;
using StaticControlSelectClipRegionEntry = std::int32_t (__stdcall*)(
    void* device_context, void* region) noexcept;

struct WindowStaticControlDependencies {
  StaticControlGetWindowLongEntry get_window_long;
  StaticControlGetClassNameEntry get_class_name;
  StaticControlCompareClassNameEntry compare_class_name;
  StaticControlIsWindowEnabledEntry is_window_enabled;
  StaticControlSendMessageEntry send_message;
  StaticControlDrawBackgroundEntry draw_background;
  StaticControlDrawButtonEntry draw_button;
  StaticControlGetClientRectangleEntry get_client_rectangle;
  StaticControlGetIconInfoEntry get_icon_info;
  StaticControlGetObjectEntry get_object;
  StaticControlDeleteObjectEntry delete_object;
  StaticControlDrawStateEntry draw_state;
  StaticControlDrawIconEntry draw_icon;
  StaticControlGlobalPredicateEntry global_predicate;
  StaticControlGetSystemColorEntry get_system_color;
  StaticControlDrawCaptionTextEntry draw_caption_text;
  StaticControlCreateRectangleRegionEntry create_rectangle_region;
  StaticControlSelectClipRegionEntry select_clip_region;
};

WindowStaticControlDependencies&
window_static_control_dependencies() noexcept;
void reset_window_static_control_dependencies() noexcept;

// Native function 0x004715BA. Dispatch BUTTON controls directly to the
// owner-draw button renderer and STATIC controls through the exact style,
// icon, background, caption and clipping branches before clearing the region.
void __cdecl draw_window_styled_control_4715ba(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* point) noexcept;

}  // namespace caocao::native
