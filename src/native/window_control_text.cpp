#include <caocao/native/window_control_text.hpp>

#include <bit>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t __stdcall system_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall system_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

void* __stdcall system_create_font(
    std::int32_t height, std::int32_t width, std::int32_t escapement,
    std::int32_t orientation, std::int32_t weight, std::uint32_t italic,
    std::uint32_t underline, std::uint32_t strike_out,
    std::uint32_t character_set, std::uint32_t output_precision,
    std::uint32_t clip_precision, std::uint32_t quality,
    std::uint32_t pitch_and_family, const char* face_name) noexcept {
  return ::CreateFontA(height, width, escapement, orientation, weight,
                       italic, underline, strike_out, character_set,
                       output_precision, clip_precision, quality,
                       pitch_and_family, face_name);
}

void* __stdcall system_select_object(
    void* device_context, void* object) noexcept {
  return ::SelectObject(static_cast<HDC>(device_context),
                        static_cast<HGDIOBJ>(object));
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

void __cdecl system_draw_native_text(
    void* device_context, const char* text, std::int32_t count,
    NativeTextRectangle* rectangle, std::uint32_t format,
    std::uint32_t text_color, std::uint32_t shadow_color,
    void* parameters) noexcept {
  draw_native_text_47130c(device_context, text, count, rectangle, format,
                          text_color, shadow_color, parameters);
}

std::int32_t __stdcall system_get_text_extent(
    void* device_context, const char* text, std::int32_t count,
    std::int32_t* size) noexcept {
  SIZE extent{};
  const auto result = ::GetTextExtentPoint32A(
      static_cast<HDC>(device_context), text, count, &extent);
  if (size != nullptr) {
    size[0] = extent.cx;
    size[1] = extent.cy;
  }
  return result;
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeControlRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_get_window_text(
    void* window, char* text, std::int32_t capacity) noexcept {
  return ::GetWindowTextA(static_cast<HWND>(window), text, capacity);
}

std::int32_t __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

constexpr char kControlFaceName[] = "\xcb\xce\xcc\xe5";

const WindowControlTextDependencies kDefaultDependencies{
    &system_get_device_caps,
    &system_mul_div,
    &system_create_font,
    &system_select_object,
    &system_get_system_color,
    &system_draw_native_text,
    &system_get_text_extent,
    &system_delete_object,
    &system_get_client_rectangle,
    &system_get_window_text,
    &system_is_window_enabled,
    &draw_window_control_text_471411,
};

WindowControlTextDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowControlTextDependencies&
window_control_text_dependencies() noexcept {
  return dependencies;
}

void reset_window_control_text_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl draw_window_control_text_471411(
    void* device_context, const char* text, std::int32_t count,
    std::uint32_t format, std::uint32_t text_color,
    NativeControlRectangle* rectangle, void* parameters,
    std::int32_t shadow) noexcept {
  auto& hooks = dependencies;
  const auto scaled_height = hooks.mul_div(
      9, hooks.get_device_caps(device_context, 0x5a), 0x48);
  const auto font_height = std::bit_cast<std::int32_t>(
      std::uint32_t{0U} - static_cast<std::uint32_t>(scaled_height));
  void* const font = hooks.create_font(
      font_height, 0, 0, 0, 400, 0, 0, 0, 0x86, 4, 0, 0, 0,
      kControlFaceName);
  void* const previous_font = hooks.select_object(device_context, font);
  const auto shadow_color = shadow != 0 ? hooks.get_system_color(0x14)
                                        : 0xffffffffU;
  hooks.draw_native_text(
      device_context, text, count,
      reinterpret_cast<NativeTextRectangle*>(rectangle), format, text_color,
      shadow_color, parameters);

  std::int32_t extent[2]{};
  (void)hooks.get_text_extent(device_context, text, count, extent);
  (void)hooks.select_object(device_context, previous_font);
  (void)hooks.delete_object(font);
  return extent[0];
}

std::int32_t __cdecl draw_window_caption_text_4714e4(
    void* device_context, void* window, std::uint32_t format,
    std::uint32_t text_color, NativeControlRectangle* rectangle,
    void* parameters, std::int32_t shadow) noexcept {
  auto& hooks = dependencies;
  NativeControlRectangle resolved{};
  if (rectangle == nullptr) {
    (void)hooks.get_client_rectangle(window, &resolved);
  } else {
    std::memcpy(&resolved, rectangle, sizeof(resolved));
  }

  char text[0x100]{};
  const auto length = hooks.get_window_text(window, text, 0x100);
  if (hooks.is_window_enabled(window) == 0) {
    text_color = hooks.get_system_color(0x10);
    shadow = 1;
  }
  return hooks.draw_471411(device_context, text, length, format, text_color,
                           &resolved, parameters, shadow);
}

}  // namespace caocao::native
