#include <caocao/native/window_paint_forwarders.hpp>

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
    void*, void*, std::uint32_t, const std::int32_t*, std::int32_t,
    std::int32_t*) noexcept {
  return 0;
}

void __cdecl default_draw_border(
    void*, void*, std::uint32_t, std::int32_t,
    std::int32_t*) noexcept {
}

constexpr WindowPaintForwarderDependencies kDefaultDependencies{
    &system_get_system_color,
    &default_draw_background,
    &default_draw_border,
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

void __cdecl draw_window_background_default_47109e(
    void* device_context, void* window, const std::int32_t* rectangle,
    std::int32_t mode, std::int32_t* point) noexcept {
  const auto color = dependencies.get_system_color(0x0f);
  (void)dependencies.draw_background(
      device_context, window, color, rectangle, mode, point);
}

void __cdecl draw_window_border_default_47128b(
    void* device_context, void* window, std::int32_t mode,
    std::int32_t* rectangle) noexcept {
  const auto color = dependencies.get_system_color(0x0f);
  dependencies.draw_border(device_context, window, color, mode, rectangle);
}

}  // namespace caocao::native
