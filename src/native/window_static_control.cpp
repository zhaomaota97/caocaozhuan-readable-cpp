#include <caocao/native/window_static_control.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/readable_runtime_wiring.hpp>
#include <caocao/native/scalar_fields.hpp>
#include <caocao/native/window_button_paint.hpp>
#include <caocao/native/window_paint_runtime.hpp>

#include <bit>
#include <cstdio>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

std::int32_t __stdcall system_get_class_name(
    void* window, char* name, std::int32_t capacity) noexcept {
  return ::GetClassNameA(static_cast<HWND>(window), name, capacity);
}

std::int32_t __cdecl system_compare_class_name(
    const char* left, const char* right) noexcept {
  return ::_stricmp(left, right);
}

std::int32_t __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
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

void __cdecl default_draw_button(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* point) noexcept {
  draw_window_button(device_context, window, primary_color,
                             secondary_color, mode, parameters, point);
}

std::int32_t __stdcall system_get_client_rectangle(
    void* window, NativeControlRectangle* rectangle) noexcept {
  return ::GetClientRect(
      static_cast<HWND>(window), reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_get_icon_info(
    void* icon, NativeIconInfo* information) noexcept {
  return ::GetIconInfo(
      static_cast<HICON>(icon), reinterpret_cast<ICONINFO*>(information));
}

std::int32_t __stdcall system_get_object(
    void* object, std::int32_t size, void* output) noexcept {
  return ::GetObjectA(static_cast<HANDLE>(object), size, output);
}

std::int32_t __stdcall system_delete_object(void* object) noexcept {
  return ::DeleteObject(static_cast<HGDIOBJ>(object));
}

std::int32_t __stdcall system_draw_state(
    void* device_context, void* brush, void* callback, std::intptr_t data,
    std::uintptr_t data_parameter, std::int32_t x, std::int32_t y,
    std::int32_t width,
    std::int32_t height, std::uint32_t flags) noexcept {
  return ::DrawStateA(
      static_cast<HDC>(device_context), static_cast<HBRUSH>(brush),
      static_cast<DRAWSTATEPROC>(callback), data, data_parameter, x, y, width,
      height, flags);
}

std::int32_t __stdcall system_draw_icon(
    void* device_context, std::int32_t x, std::int32_t y,
    void* icon) noexcept {
  return ::DrawIcon(static_cast<HDC>(device_context), x, y,
                    static_cast<HICON>(icon));
}

bool __fastcall system_global_predicate(const void*) noexcept {
  const auto snapshot = global_state_snapshot();
  return first_u32_equals_one(&snapshot.value_system_global_predicate) != 0U;
}

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

void* __stdcall system_create_rectangle_region(
    std::int32_t left, std::int32_t top, std::int32_t right,
    std::int32_t bottom) noexcept {
  return ::CreateRectRgn(left, top, right, bottom);
}

std::int32_t __stdcall system_select_clip_region(
    void* device_context, void* region) noexcept {
  return ::SelectClipRgn(static_cast<HDC>(device_context),
                         static_cast<HRGN>(region));
}

const WindowStaticControlDependencies kDefaultDependencies{
    &system_get_window_long,
    &system_get_class_name,
    &system_compare_class_name,
    &system_is_window_enabled,
    &system_send_message,
    &system_draw_background,
    &default_draw_button,
    &system_get_client_rectangle,
    &system_get_icon_info,
    &system_get_object,
    &system_delete_object,
    &system_draw_state,
    &system_draw_icon,
    &system_global_predicate,
    &system_get_system_color,
    &draw_window_caption_text,
    &system_create_rectangle_region,
    &system_select_clip_region,
};

WindowStaticControlDependencies dependencies = kDefaultDependencies;

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t subtract_i32(std::int32_t left, std::int32_t right) noexcept {
  return std::bit_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

}  // namespace

WindowStaticControlDependencies&
window_static_control_dependencies() noexcept {
  return dependencies;
}

void reset_window_static_control_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_window_styled_control(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* point) noexcept {
  auto& hooks = dependencies;
  const auto diagnostic =
      readable_runtime_trace_enabled() ||
      readable_native_diagnostic_enabled();
  const auto style = hooks.get_window_long(window, -0x10);
  char class_name[8]{};
  (void)hooks.get_class_name(window, class_name, 8);
  if (diagnostic) {
    std::fprintf(stderr,
                 "styled-control begin dc=%p window=%p class=%s style=%08lx "
                 "mode=%ld point=%p\n",
                 device_context, window, class_name,
                 static_cast<unsigned long>(style), static_cast<long>(mode),
                 point);
    std::fflush(stderr);
  }

  if (hooks.compare_class_name(class_name, "BUTTON") == 0) {
    if (diagnostic) std::fprintf(stderr, "styled-control stage=button\n");
    hooks.draw_button(device_context, window, primary_color, secondary_color,
                      mode, nullptr, point);
    if (diagnostic) std::fprintf(stderr, "styled-control end=button\n");
    return;
  }
  if (hooks.compare_class_name(class_name, "STATIC") != 0) {
    if (diagnostic) {
      std::fprintf(stderr, "styled-control end=not-static\n");
      std::fflush(stderr);
    }
    return;
  }

  std::int32_t paint = 0;
  if (hooks.is_window_enabled(window) == 0) paint = 1;
  switch (style & 0x1f) {
    case 7:
    case 8:
    case 9:
    case 0x12:
      paint = 0;
      break;
    case 0x0e:
      if (hooks.send_message(window, 0x173U, 0U, 0) == 0) paint = 1;
      break;
    case 0x0f:
      if (hooks.send_message(window, 0x173U, 3U, 0) == 0) paint = 1;
      break;
    default:
      paint = 1;
      break;
  }

  if (diagnostic) {
    std::fprintf(stderr, "styled-control stage=paint-%ld style-kind=%ld\n",
                 static_cast<long>(paint), static_cast<long>(style & 0x1f));
    std::fflush(stderr);
  }

  if (paint == 0 ||
      hooks.draw_background(device_context, window, primary_color, nullptr,
                            mode, point) == 0U) {
    if (diagnostic) {
      std::fprintf(stderr, "styled-control end=background-paint=%ld\n",
                   static_cast<long>(paint));
      std::fflush(stderr);
    }
    return;
  }

  if (diagnostic) {
    std::fprintf(stderr, "styled-control stage=content style-kind=%ld\n",
                 static_cast<long>(style & 0x1f));
    std::fflush(stderr);
  }

  switch (style & 0x1f) {
    case 3: {
      void* const icon = reinterpret_cast<void*>(
          static_cast<std::uintptr_t>(hooks.send_message(
              window, 0x173U, 1U, 0)));
      NativeControlRectangle rectangle{};
      (void)hooks.get_client_rectangle(window, &rectangle);
      NativeIconInfo information{};
      (void)hooks.get_icon_info(icon, &information);
      NativeBitmapHeader bitmap{};
      (void)hooks.get_object(information.color_bitmap, 0x18, &bitmap);
      (void)hooks.delete_object(information.mask_bitmap);
      (void)hooks.delete_object(information.color_bitmap);

      std::int32_t x = 0;
      std::int32_t y = 0;
      if ((style & 0x600) == 0x200) {
        x = (subtract_i32(rectangle.right, rectangle.left) - bitmap.width) / 2;
        y = (subtract_i32(rectangle.bottom, rectangle.top) - bitmap.height) / 2;
      } else if ((style & 0x600) == 0x400) {
        x = subtract_i32(rectangle.right, bitmap.width);
        y = subtract_i32(rectangle.bottom, bitmap.height);
      }

      if (hooks.is_window_enabled(window) == 0) {
        (void)hooks.delete_object(information.mask_bitmap);
        (void)hooks.delete_object(information.color_bitmap);
        (void)hooks.draw_state(device_context, nullptr, nullptr,
                               reinterpret_cast<std::intptr_t>(icon), 0, x,
                               y, bitmap.width, bitmap.height, 0x23U);
      } else {
        (void)hooks.draw_icon(device_context, x, y, icon);
      }
      break;
    }
    case 4:
    case 5:
    case 6:
    case 0x0e:
    case 0x0f:
      break;
    default: {
      std::uint32_t format = 0;
      switch (style & 0xf) {
        case 0:
          format = 0x10U;
          break;
        case 1:
          format = 0x11U;
          break;
        case 2:
          format = 0x12U;
          break;
        case 0x0c:
          format = 0;
          break;
        default:
          break;
      }
      auto* const global_state = reinterpret_cast<const void*>(
          static_cast<std::uintptr_t>(0x00492e20U));
      if (!hooks.global_predicate(global_state)) {
        if (diagnostic) {
          std::fprintf(stderr, "styled-control stage=caption-default\n");
          std::fflush(stderr);
        }
        hooks.draw_caption_text(device_context, window, format, secondary_color,
                                nullptr, nullptr, 0);
      } else {
        const auto system_color = hooks.get_system_color(0x0f);
        if (diagnostic) {
          std::fprintf(stderr,
                       "styled-control stage=caption-global color=%08lx "
                       "system=%08lx\n",
                       static_cast<unsigned long>(primary_color),
                       static_cast<unsigned long>(system_color));
          std::fflush(stderr);
        }
        hooks.draw_caption_text(
            device_context, window, format, secondary_color, nullptr, nullptr,
            primary_color == system_color ? 1 : 0);
      }
      break;
    }
  }

  void* const region = hooks.create_rectangle_region(0, 0, 0, 0);
  (void)hooks.select_clip_region(device_context, region);
  (void)hooks.delete_object(region);
  if (diagnostic) {
    std::fprintf(stderr, "styled-control end=complete\n");
    std::fflush(stderr);
  }
}

}  // namespace caocao::native
