#include <caocao/native/dialog_window_positioning.hpp>

#include <caocao/native/exact_helpers.hpp>
#include <caocao/native/window_state.hpp>

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kWindowOffset = 0x04U;
constexpr std::size_t kNestedOffset = 0x0cU;
constexpr std::uint32_t kPositionFlags = 5U;

std::int32_t __stdcall get_window_rect(
    void* window, DialogWindowRect* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall set_window_position(
    void* window, void* insert_after, std::int32_t x, std::int32_t y,
    std::int32_t width, std::int32_t height, std::uint32_t flags) noexcept {
  return ::SetWindowPos(static_cast<HWND>(window), static_cast<HWND>(insert_after),
                        x, y, width, height, flags);
}

constexpr DialogWindowPositioningDependencies kDefaultDependencies = {
    &get_window_rect,
    &set_window_position,
};

DialogWindowPositioningDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::int32_t divide_by_two(std::uint32_t left, std::uint32_t right,
                           std::uint32_t width) noexcept {
  const auto numerator = static_cast<std::int32_t>(
      (left + right) - width);
  return static_cast<std::int32_t>(
      static_cast<std::int64_t>(numerator) / 2);
}

}  // namespace

DialogWindowPositioningDependencies&
dialog_window_positioning_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_window_positioning_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall position_dialog_over_parent_46db60(
    void* receiver, void* unused_edx) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  DialogWindowRect parent{};
  DialogWindowRect dialog{};
  (void)hooks.get_window_rect(
      reinterpret_cast<void*>(game_window_handle_4b6a68()), &parent);
  auto* const window = reinterpret_cast<void*>(
      load_pointer(receiver, kWindowOffset));
  (void)hooks.get_window_rect(window, &dialog);

  const auto x = divide_by_two(
      static_cast<std::uint32_t>(parent.left),
      static_cast<std::uint32_t>(parent.right),
      static_cast<std::uint32_t>(dialog.right) -
          static_cast<std::uint32_t>(dialog.left));
  auto y = divide_by_two(
      static_cast<std::uint32_t>(parent.top),
      static_cast<std::uint32_t>(parent.bottom),
      static_cast<std::uint32_t>(dialog.bottom) -
          static_cast<std::uint32_t>(dialog.top));

  const auto nested = static_cast<std::uintptr_t>(load_pointer(
      receiver, kNestedOffset));
  const auto child = reinterpret_cast<void*>(static_cast<std::uintptr_t>(
      field_u32_41a170(reinterpret_cast<const void*>(nested))));
  DialogWindowRect child_rectangle{};
  (void)hooks.get_window_rect(child, &child_rectangle);
  if (y < child_rectangle.bottom) y = child_rectangle.bottom;

  (void)hooks.set_window_pos(window, nullptr, x, y, 0, 0, kPositionFlags);
}

}  // namespace caocao::native
