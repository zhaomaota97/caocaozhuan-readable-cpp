#include <caocao/native/window_paint_forwarders.hpp>

#include <caocao/native/window_paint_runtime.hpp>
#include <caocao/native/window_button_paint.hpp>
#include <caocao/native/window_static_control.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

std::uint32_t __stdcall system_get_system_color(
    std::int32_t index) noexcept {
  return static_cast<std::uint32_t>(::GetSysColor(index));
}

std::uint32_t __cdecl default_draw_background(
    void* device_context, void* window, std::uint32_t color,
    const std::int32_t* rectangle, std::int32_t mode,
    std::int32_t* point) noexcept {
  return draw_window_background(
      device_context, window, color, rectangle, mode, point);
}

void __cdecl default_draw_border(
    void* device_context, void* window, std::uint32_t color,
    std::int32_t mode, std::int32_t* rectangle) noexcept {
  draw_window_border(
      device_context, window, color, mode, rectangle);
}

void __cdecl default_draw_styled_border(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  draw_window_styled_control(
      device_context, window, primary_color, secondary_color, mode, rectangle);
}

void __cdecl default_draw_owner_draw_border(
    void* device_context, void* window, std::uint32_t primary_color,
    std::uint32_t secondary_color, std::int32_t mode, void* parameters,
    std::int32_t* point) noexcept {
  draw_window_button(device_context, window, primary_color,
                             secondary_color, mode, parameters, point);
}

constexpr WindowPaintForwarderDependencies kDefaultDependencies{
    &system_get_system_color,
    &default_draw_background,
    &default_draw_border,
    &default_draw_styled_border,
    &default_draw_owner_draw_border,
};

WindowPaintForwarderDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowPaintForwarderDependencies&
window_paint_forwarder_dependencies() noexcept {
  return dependencies;
}

void reset_window_paint_forwarder_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __cdecl draw_window_background_default(
    void* device_context, void* window, const std::int32_t* rectangle,
    std::int32_t mode, std::int32_t* point) noexcept {
  const auto color = dependencies.get_system_color(0x0f);
  (void)dependencies.draw_background(
      device_context, window, color, rectangle, mode, point);
}

void __cdecl draw_window_border_default(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  const auto color = dependencies.get_system_color(0x0f);
  dependencies.draw_border(device_context, window, color, mode, rectangle);
}

void __cdecl draw_window_styled_border_default(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  const auto secondary_color = dependencies.get_system_color(8);
  const auto primary_color = dependencies.get_system_color(0x0f);
  dependencies.draw_styled_border(
      device_context, window, primary_color, secondary_color, mode, rectangle);
}

void __cdecl draw_window_owner_draw_default(
    void* device_context, void* window, std::int32_t mode, void* parameters,
    std::int32_t* rectangle) noexcept {
  const auto secondary_color = dependencies.get_system_color(8);
  const auto primary_color = dependencies.get_system_color(0x0f);
  dependencies.draw_owner_draw_border(
      device_context, window, primary_color, secondary_color, mode, parameters,
      rectangle);
}

}  // namespace caocao::native
