#include <caocao/native/settings_window_position.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/game_globals.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x00U;
constexpr std::size_t kDesiredXOffset = 0x08U;
constexpr std::size_t kDesiredYOffset = 0x0CU;
constexpr std::uint32_t kHorizontalInset = 0x40U;
constexpr std::uint32_t kRightMargin = 0x10U;
constexpr std::uint32_t kVerticalInset = 0x30U;
constexpr std::uint32_t kPositionFlags = 0x0DU;

std::uint32_t __fastcall default_read_viewport_width(
    void*, void*) noexcept {
  return field_u32_455e44(window_layout_object_4b4250());
}

std::uint32_t __fastcall default_read_viewport_height(
    void*, void*) noexcept {
  return field_u32_455e6b(window_layout_object_4b4250());
}

std::int32_t __stdcall default_get_window_rectangle(
    void* window, SettingsWindowRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

void* __stdcall default_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

std::int32_t __stdcall default_client_to_screen(
    void* window, SettingsWindowPoint* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          reinterpret_cast<POINT*>(point));
}

std::int32_t __stdcall default_set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(
      static_cast<HWND>(window), static_cast<HWND>(insert_after), x, y,
      width, height, flags);
}

constexpr SettingsWindowPositionDependencies kDefaultDependencies = {
    &default_read_viewport_width,
    &default_read_viewport_height,
    &default_get_window_rectangle,
    &default_get_parent,
    &default_client_to_screen,
    &default_set_window_position,
};

SettingsWindowPositionDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::uint32_t load_u32(const void* object, std::size_t offset) noexcept {
  std::uint32_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t wrapping_add(std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}

std::int32_t wrapping_subtract(
    std::int32_t left, std::int32_t right) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}

std::int32_t divide_by_two(std::int32_t value) noexcept {
  return static_cast<std::int32_t>(
      static_cast<std::int64_t>(value) / 2);
}

}  // namespace

SettingsWindowPositionDependencies&
settings_window_position_dependencies() noexcept {
  return dependencies;
}

void reset_settings_window_position_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall position_settings_window(void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  const auto window = reinterpret_cast<void*>(
      load_pointer(receiver, kWindowOffset));

  SettingsWindowRectangle rectangle{};
  (void)hooks.get_window_rectangle(window, &rectangle);

  auto x = static_cast<std::int32_t>(load_u32(receiver, kDesiredXOffset));
  auto y = static_cast<std::int32_t>(load_u32(receiver, kDesiredYOffset));
  const auto half_width = divide_by_two(static_cast<std::int32_t>(
      hooks.read_viewport_width(nullptr, nullptr)));

  if (x < half_width) {
    x = wrapping_add(x, static_cast<std::int32_t>(kHorizontalInset));
  } else {
    const auto framed_width = wrapping_subtract(
        wrapping_add(rectangle.right, static_cast<std::int32_t>(kRightMargin)),
        rectangle.left);
    x = wrapping_subtract(x, framed_width);
  }

  const auto window_height = wrapping_subtract(
      rectangle.bottom, rectangle.top);
  y = wrapping_subtract(
      y, divide_by_two(wrapping_subtract(
             window_height, static_cast<std::int32_t>(kVerticalInset))));

  const auto projected_bottom = wrapping_add(y, window_height);
  const auto screen_height = static_cast<std::int32_t>(
      hooks.read_viewport_height(nullptr, nullptr));
  if (screen_height < projected_bottom) {
    y = wrapping_subtract(
        static_cast<std::int32_t>(
            hooks.read_viewport_height(nullptr, nullptr)),
        window_height);
  }
  if (y < 0) y = 0;

  const auto parent = hooks.get_parent(window);
  SettingsWindowPoint point{x, y};
  (void)hooks.client_to_screen(parent, &point);
  (void)hooks.set_window_position(
      window, nullptr, point.x, point.y, 0, 0, kPositionFlags);
}

}  // namespace caocao::native
