#pragma once

#include <caocao/native/character_glyph.hpp>

#include <cstdint>

namespace caocao::native {

struct NativeControlRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

using ControlTextGetDeviceCapsEntry = std::int32_t (__stdcall*)(
    void* device_context, std::int32_t index) noexcept;
using ControlTextMulDivEntry = std::int32_t (__stdcall*)(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept;
using ControlTextCreateFontEntry = void* (__stdcall*)(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept;
using ControlTextSelectObjectEntry = void* (__stdcall*)(
    void* device_context, void* object) noexcept;
using ControlTextGetSystemColorEntry = std::uint32_t (__stdcall*)(
    std::int32_t index) noexcept;
using ControlTextDrawNativeTextEntry = void (__cdecl*)(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t format,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept;
using ControlTextGetExtentEntry = std::int32_t (__stdcall*)(
    void* device_context, const char* text, std::int32_t count,
    std::int32_t* size) noexcept;
using ControlTextDeleteObjectEntry = std::int32_t (__stdcall*)(
    void* object) noexcept;
using ControlTextGetClientRectangleEntry = std::int32_t (__stdcall*)(
    void* window, NativeControlRectangle* rectangle) noexcept;
using ControlTextGetWindowTextEntry = std::int32_t (__stdcall*)(
    void* window, char* text, std::int32_t capacity) noexcept;
using ControlTextIsWindowEnabledEntry = std::int32_t (__stdcall*)(
    void* window) noexcept;
using ControlTextDraw471411Entry = std::int32_t (__cdecl*)(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t format, std::uint32_t text_color,
    NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept;

struct WindowControlTextDependencies {
  ControlTextGetDeviceCapsEntry get_device_caps;
  ControlTextMulDivEntry mul_div;
  ControlTextCreateFontEntry create_font;
  ControlTextSelectObjectEntry select_object;
  ControlTextGetSystemColorEntry get_system_color;
  ControlTextDrawNativeTextEntry draw_native_text;
  ControlTextGetExtentEntry get_text_extent;
  ControlTextDeleteObjectEntry delete_object;
  ControlTextGetClientRectangleEntry get_client_rectangle;
  ControlTextGetWindowTextEntry get_window_text;
  ControlTextIsWindowEnabledEntry is_window_enabled;
  ControlTextDraw471411Entry draw_window_control_text_dependencies;
};

WindowControlTextDependencies&
window_control_text_dependencies() noexcept;
void reset_window_control_text_dependencies() noexcept;

// Native function 0x00471411. Create the native 9-point control font,
// select it, render optional system-highlight shadowed text through
// 0x0047130C, measure the rendered text, then restore and delete the font.
std::int32_t __cdecl draw_window_control_text(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t format, std::uint32_t text_color,
    NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept;

// Native function 0x004714E4. Resolve the native client or supplied
// rectangle, read the window caption, substitute system color 16 and shadow
// mode when disabled, then render through 0x00471411.
std::int32_t __cdecl draw_window_caption_text(
    void* device_context, void* window, std::uint32_t format,
    std::uint32_t text_color, NativeControlRectangle* rectangle,
    void* parameters, std::int32_t shadow) noexcept;

}  // namespace caocao::native
