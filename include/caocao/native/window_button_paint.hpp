#pragma once

#include <caocao/native/window_control_text.hpp>

#include <cstdint>

namespace caocao::native {

using ButtonPaintGetWindowLongEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t index) noexcept;
using ButtonPaintGetClientRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeControlRectangle* rectangle) noexcept;
using ButtonPaintSendMessageEntry = std::intptr_t (__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ButtonPaintDrawBackgroundEntry = std::uint32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept;
using ButtonPaintCreateBrushEntry = void* (__stdcall*)(
    std::uint32_t color) noexcept;
using ButtonPaintFillRectangleEntry = std::int32_t (__stdcall*)(
    void* device_context, const void* rectangle, void* brush) noexcept;
using ButtonPaintDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using ButtonPaintIsWindowEnabledEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using ButtonPaintDrawImageEntry = void (__cdecl*)(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept;
using ButtonPaintGlobalPredicateEntry = bool (__fastcall*)(
    const void* state) noexcept;
using ButtonPaintDrawCaptionEntry = std::int32_t (__cdecl*)(
    void* device_context, void* window, std::uint32_t format,
    std::uint32_t text_color, NativeControlRectangle* rectangle,
    void* parameters, std::int32_t shadow) noexcept;
using ButtonPaintCreateRectangleRegionEntry = void* (__stdcall*)(
    const NativeControlRectangle* rectangle) noexcept;
using ButtonPaintSelectClipRegionEntry = std::int32_t (__stdcall*)(
    void* device_context, void* region) noexcept;
using ButtonPaintExcludeClipRectangleEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t left, std::int32_t top,
    std::int32_t right, std::int32_t bottom) noexcept;
using ButtonPaintGetDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using ButtonPaintMulDivEntry = std::int32_t (__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ButtonPaintBaseUnitsEntry = std::uint32_t (__stdcall*)() noexcept;
using ButtonPaintActivationSoundEntry = void (__cdecl*)() noexcept;
using ButtonPaintFocusWindowGetEntry = void* (__cdecl*)() noexcept;
using ButtonPaintFocusWindowSetEntry = void (__cdecl*)(void* window) noexcept;

struct WindowButtonPaintDependencies {
  ButtonPaintGetWindowLongEntry get_window_long;
  ButtonPaintGetClientRectangleEntry get_client_rectangle;
  ButtonPaintSendMessageEntry send_message;
  ButtonPaintDrawBackgroundEntry draw_background;
  ButtonPaintCreateBrushEntry create_solid_brush;
  ButtonPaintFillRectangleEntry fill_rectangle;
  ButtonPaintDeleteObjectEntry delete_object;
  ButtonPaintIsWindowEnabledEntry is_window_enabled;
  ButtonPaintDrawImageEntry draw_image;
  ButtonPaintGlobalPredicateEntry global_predicate;
  ButtonPaintDrawCaptionEntry draw_caption;
  ButtonPaintCreateRectangleRegionEntry create_rectangle_region;
  ButtonPaintSelectClipRegionEntry select_clip_region;
  ButtonPaintExcludeClipRectangleEntry exclude_clip_rectangle;
  ButtonPaintGetDeviceCapsEntry get_device_caps;
  ButtonPaintMulDivEntry mul_div;
  ButtonPaintBaseUnitsEntry get_base_units;
  ButtonPaintActivationSoundEntry play_activation_sound;
  ButtonPaintFocusWindowGetEntry get_focus_window;
  ButtonPaintFocusWindowSetEntry set_focus_window;
};

WindowButtonPaintDependencies&
window_button_paint_dependencies() noexcept;
void reset_window_button_paint_dependencies() noexcept;

// Native function 0x004719B4. Render every native button style, including
// push, stateful check/radio, group box, image icon and clipping branches, with
// the exact button-state, fallback-fill, caption, focus-sound and clip order.
void __cdecl draw_window_button_4719b4(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* image_holder,
    std::int32_t* point) noexcept;

}  // namespace caocao::native
