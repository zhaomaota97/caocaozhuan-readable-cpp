#include <caocao/native/window_button_paint.hpp>

#include <caocao/native/direct_sound.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_paint_runtime.hpp>
#include <caocao/native/window_transition.hpp>

#include <bit>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kNativeFocusWindow = 0x004B68F8U;

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeControlRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

std::uint32_t __cdecl system_draw_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  return draw_window_background(
      device_context, window, color, rectangle, mode, point);
}

void* __stdcall system_create_solid_brush(std::uint32_t color) noexcept {
  return ::CreateSolidBrush(color);
}

std::int32_t __stdcall system_fill_rectangle(
    void* device_context, const void* rectangle, void* brush) noexcept {
  return ::FillRect(static_cast<HDC>(device_context),
                    static_cast<const RECT*>(rectangle),
                    static_cast<HBRUSH>(brush));
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

void __cdecl system_draw_image(
    void* device_context, void* holder, const std::int32_t* rectangle,
    std::int32_t enabled, std::uint32_t flags) noexcept {
  draw_window_image(device_context, holder, rectangle, enabled, flags);
}

bool __fastcall system_global_predicate(const void*) noexcept {
  const auto snapshot = global_state_snapshot();
  return first_u32_equals_one(&snapshot.value_system_global_predicate) != 0U;
}

std::int32_t __cdecl system_draw_caption(
    void* device_context, void* window, std::uint32_t format,
    std::uint32_t text_color, NativeControlRectangle* rectangle,
    void* parameters, std::int32_t shadow) noexcept {
  return draw_window_caption_text(device_context, window, format,
                                          text_color, rectangle, parameters,
                                          shadow);
}

void* __stdcall system_create_rectangle_region(
    const NativeControlRectangle* rectangle) noexcept {
  return ::CreateRectRgnIndirect(
      reinterpret_cast<const RECT*>(rectangle));
}

std::int32_t __stdcall system_select_clip_region(
    void* device_context, void* region) noexcept {
  return ::SelectClipRgn(static_cast<HDC>(device_context),
                         static_cast<HRGN>(region));
}

std::int32_t __stdcall system_exclude_clip_rectangle(
    void* device_context, std::int32_t left, std::int32_t top,
    std::int32_t right, std::int32_t bottom) noexcept {
  return ::ExcludeClipRect(
      static_cast<HDC>(device_context), left, top, right, bottom);
}

std::int32_t __stdcall system_get_device_caps(
    void* device_context, std::int32_t index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(device_context), index);
}

std::int32_t __stdcall system_mul_div(
    std::int32_t number, std::int32_t numerator,
    std::int32_t denominator) noexcept {
  return ::MulDiv(number, numerator, denominator);
}

std::uint32_t __stdcall system_get_base_units() noexcept {
  return static_cast<std::uint32_t>(::GetDialogBaseUnits());
}

void __cdecl system_play_activation_sound() noexcept {
  play_direct_sound_forced(
      reinterpret_cast<DirectSoundState*>(fixed_global_sound_state()),
      nullptr, 1);
}

void* focus_window = nullptr;

void*& focus_window_storage() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<void**>(kNativeFocusWindow);
  }
  return focus_window;
}

void* __cdecl system_get_focus_window() noexcept {
  return focus_window_storage();
}

void __cdecl system_set_focus_window(void* window) noexcept {
  focus_window_storage() = window;
}

const WindowButtonPaintDependencies kDefaultDependencies{
    &system_get_window_long,
    &system_get_client_rectangle,
    &system_send_message,
    &system_draw_background,
    &system_create_solid_brush,
    &system_fill_rectangle,
    &system_delete_object,
    &system_is_window_enabled,
    &system_draw_image,
    &system_global_predicate,
    &system_draw_caption,
    &system_create_rectangle_region,
    &system_select_clip_region,
    &system_exclude_clip_rectangle,
    &system_get_device_caps,
    &system_mul_div,
    &system_get_base_units,
    &system_play_activation_sound,
    &system_get_focus_window,
    &system_set_focus_window,
};

WindowButtonPaintDependencies dependencies = kDefaultDependencies;

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

NativeControlRectangle add_rectangle(
    const NativeControlRectangle& rectangle, std::int32_t left_top,
    std::int32_t right_bottom) noexcept {
  return {add_i32(rectangle.left, left_top),
          add_i32(rectangle.top, left_top),
          add_i32(rectangle.right, right_bottom),
          add_i32(rectangle.bottom, right_bottom)};
}

}  // namespace

WindowButtonPaintDependencies&
window_button_paint_dependencies() noexcept {
  return dependencies;
}

void reset_window_button_paint_dependencies() noexcept {
  dependencies = kDefaultDependencies;
  focus_window_storage() = nullptr;
}

void __cdecl draw_window_button(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* image_holder,
    std::int32_t* point) noexcept {
  auto& hooks = dependencies;
  const auto style = hooks.get_window_long(window, -0x10);

  NativeControlRectangle clip_rectangle{};
  NativeControlRectangle text_rectangle{};
  NativeControlRectangle bordered_client{};
  NativeControlRectangle client{};
  (void)hooks.get_client_rectangle(window, &client);
  auto content_left = client.left;
  auto content_top = client.top;
  auto content_right = client.right;
  auto content_bottom = client.bottom;
  NativeControlRectangle background_rectangle = client;
  std::uint32_t format = 0;
  const auto button_state = hooks.send_message(window, 0xf2U, 0U, 0);
  const bool not_pressed = (static_cast<std::uint32_t>(button_state) & 4U) != 4U;

  switch (style & 0xf) {
    case 1:
      if (not_pressed) {
        clip_rectangle = client;
        bordered_client = add_rectangle(client, 2, -3);
        background_rectangle = bordered_client;
        format = 1;
        if (window == hooks.get_focus_window()) hooks.set_focus_window(nullptr);
        break;
      }
      [[fallthrough]];
    case 0:
      clip_rectangle = client;
      if (not_pressed) {
        bordered_client = add_rectangle(client, 1, -2);
        background_rectangle = bordered_client;
        if (window == hooks.get_focus_window()) hooks.set_focus_window(nullptr);
      } else {
        content_left = add_i32(content_left, 1);
        content_top = add_i32(content_top, 1);
        content_right = add_i32(content_right, 1);
        content_bottom = add_i32(content_bottom, 1);
        bordered_client = add_rectangle(client, 2, -2);
        background_rectangle = bordered_client;
        if (window != hooks.get_focus_window()) {
          hooks.play_activation_sound();
          hooks.set_focus_window(window);
        }
      }
      format = 1;
      break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 9: {
      if ((style & 0x20) == 0x20) {
        clip_rectangle.left = subtract_i32(content_right, 0x0d);
        clip_rectangle.right = content_right;
        content_right = subtract_i32(content_right, 0x12);
      } else {
        clip_rectangle.left = content_left;
        clip_rectangle.right = add_i32(content_left, 0x0d);
        content_left = add_i32(content_left, 0x12);
      }
      clip_rectangle.top = add_i32(
          add_i32(content_top, -0x0d), content_bottom) / 2;
      clip_rectangle.bottom = add_i32(
          add_i32(content_top, 0x0d), content_bottom) / 2;
      format = 0;
      void* const region = hooks.create_rectangle_region(&client);
      (void)hooks.select_clip_region(device_context, region);
      (void)hooks.exclude_clip_rectangle(
          device_context, clip_rectangle.left, clip_rectangle.top,
          clip_rectangle.right, clip_rectangle.bottom);
      break;
    }
    case 7: {
      clip_rectangle = client;
      content_bottom = add_i32(
          add_i32(content_top, 2),
          hooks.mul_div(9, hooks.get_device_caps(device_context, 0x5a), 0x48));
      const auto base_units = hooks.get_base_units();
      if ((base_units & 0xffffU) < 9U) {
        content_left = add_i32(content_left, 9);
        content_right = subtract_i32(content_right, 9);
      } else {
        content_left = add_i32(content_left, 0x0b);
        content_right = subtract_i32(content_right, 0x0b);
      }
      text_rectangle = {content_left, content_top, content_right,
                        content_bottom};
      bordered_client = text_rectangle;
      background_rectangle = text_rectangle;
      format = 0;
      break;
    }
    default:
      return;
  }

  if ((style & 0x80) == 0x80) return;

  text_rectangle = {content_left, content_top, content_right, content_bottom};
  if (hooks.draw_background(device_context, window, primary_color,
                            reinterpret_cast<const std::int32_t*>(
                                &background_rectangle), mode, point) == 0U) {
    void* const brush = hooks.create_solid_brush(primary_color);
    (void)hooks.fill_rectangle(device_context, &background_rectangle, brush);
    (void)hooks.delete_object(brush);
  }

  const auto alignment = static_cast<std::uint32_t>(style) & 0x2f00U;
  if (alignment != 0x100U) {
    if (alignment == 0x200U) {
      format |= 2U;
    } else if (alignment == 0x300U) {
      format |= 1U;
      if ((style & 0xf) == 7) {
        content_left = subtract_i32(content_left, 5);
        content_right = add_i32(content_right, 5);
      }
    }
  }
  if ((static_cast<std::uint32_t>(style) & 0x2f00U) == 0x400U) {
    format |= 0x20U;
  } else if ((static_cast<std::uint32_t>(style) & 0x2f00U) == 0x800U) {
    format |= 0x28U;
  } else if ((style & 0xf) == 7) {
    format |= 0x20U;
  } else {
    format |= 0x24U;
  }

  text_rectangle = {content_left, content_top, content_right, content_bottom};
  if (image_holder != nullptr) {
    hooks.draw_image(device_context, image_holder,
                     reinterpret_cast<const std::int32_t*>(&text_rectangle),
                     hooks.is_window_enabled(window), 3U);
  }

  auto* const global_state = reinterpret_cast<const void*>(
      static_cast<std::uintptr_t>(0x00492e20U));
  const auto width = hooks.draw_caption(
      device_context, window, format, secondary_color, &text_rectangle,
      nullptr, hooks.global_predicate(global_state) ? 1 : 0);

  void* const region = hooks.create_rectangle_region(&clip_rectangle);
  (void)hooks.select_clip_region(device_context, region);
  if ((style & 0xf) == 7) {
    if ((static_cast<std::uint32_t>(style) & 0x2f00U) == 0x200U) {
      bordered_client.left = subtract_i32(
          subtract_i32(content_right, width), 2);
      bordered_client.right = add_i32(bordered_client.right, 2);
    } else if ((static_cast<std::uint32_t>(style) & 0x2f00U) == 0x300U) {
      bordered_client.left = add_i32(
          (subtract_i32(add_i32(content_left, content_right), width)) / 2, -2);
      bordered_client.right = add_i32(
          (add_i32(add_i32(content_left, content_right), width)) / 2, 2);
    } else {
      bordered_client.left = subtract_i32(bordered_client.left, 2);
      bordered_client.right = add_i32(add_i32(content_left, 2), width);
    }
    content_left = subtract_i32(content_left, 2);
    content_right = add_i32(content_right, 2);
  }
  (void)hooks.exclude_clip_rectangle(
      device_context, bordered_client.left, bordered_client.top,
      bordered_client.right, bordered_client.bottom);
  (void)hooks.delete_object(region);
}

}  // namespace caocao::native
