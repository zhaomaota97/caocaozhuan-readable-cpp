#include <caocao/native/window_paint_methods.hpp>

#include <caocao/native/window_paint_forwarders.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::int32_t __stdcall system_client_to_screen(
    void* window, std::int32_t* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall system_screen_to_client(
    void* window, std::int32_t* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

void __cdecl system_draw_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_border_default_47128b(device_context, window, mode, rectangle);
}

void __cdecl system_draw_styled_border(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_border_default_47158b(
      device_context, window, mode, rectangle);
}

const WindowPaintMethodDependencies kDefaultDependencies{
    &system_client_to_screen,
    &system_screen_to_client,
    &system_draw_border,
    &system_draw_styled_border,
};

WindowPaintMethodDependencies dependencies = kDefaultDependencies;

std::int32_t read_i32(const void* receiver, std::uintptr_t offset) noexcept {
  const auto address = reinterpret_cast<std::uintptr_t>(receiver) + offset;
  return *reinterpret_cast<const std::int32_t*>(address);
}

std::int32_t add_i32(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

}  // namespace

WindowPaintMethodDependencies& window_paint_method_dependencies() noexcept {
  return dependencies;
}

void reset_window_paint_method_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall draw_receiver_border_4705d4(
    void* receiver, void*, void* device_context, void* window) noexcept {
  auto* const rectangle = reinterpret_cast<std::int32_t*>(
      reinterpret_cast<std::uintptr_t>(receiver) + 0x18U);
  dependencies.draw_border(device_context, window, 1, rectangle);
}

void __fastcall draw_parent_relative_border_4705fa(
    void* receiver, void*, void* device_context, void* window) noexcept {
  std::int32_t point[2]{0, 0};
  (void)dependencies.client_to_screen(window, point);
  const auto parent = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(read_i32(receiver, 0x04U)));
  (void)dependencies.screen_to_client(parent, point);
  point[0] = add_i32(point[0], read_i32(receiver, 0x18U));
  point[1] = add_i32(point[1], read_i32(receiver, 0x1cU));
  dependencies.draw_styled_border(device_context, window, 1, point);
}

}  // namespace caocao::native
