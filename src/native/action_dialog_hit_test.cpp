#include <caocao/native/action_dialog_hit_test.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogOffset = 0x04U;
constexpr std::array<std::int32_t, 3> kControls = {0x590, 0x591, 0x592};

std::int32_t __stdcall system_get_cursor_position(
    ActionDialogPoint* point) noexcept {
  return ::GetCursorPos(reinterpret_cast<POINT*>(point));
}

void* __stdcall system_window_from_point(
    std::int32_t x, std::int32_t y) noexcept {
  return static_cast<void*>(::WindowFromPoint(POINT{x, y}));
}

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return ::GetWindowLongA(static_cast<HWND>(window), index);
}

void* __stdcall system_get_parent(void* window) noexcept {
  return static_cast<void*>(::GetParent(static_cast<HWND>(window)));
}

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, ActionDialogRectangle* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         reinterpret_cast<RECT*>(rectangle));
}

std::int32_t __stdcall system_point_in_rectangle(
    const ActionDialogRectangle* rectangle, std::int32_t x,
    std::int32_t y) noexcept {
  return ::PtInRect(reinterpret_cast<const RECT*>(rectangle), POINT{x, y});
}

constexpr ActionDialogHitTestDependencies kDefaultDependencies = {
    &system_get_cursor_position,
    &system_window_from_point,
    &system_get_window_long,
    &system_get_parent,
    &system_get_dialog_item,
    &system_is_window_enabled,
    &system_get_window_rectangle,
    &system_point_in_rectangle,
};

ActionDialogHitTestDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

}  // namespace

ActionDialogHitTestDependencies& action_dialog_hit_test_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_hit_test_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::uint8_t __fastcall hit_test_action_dialog_controls_469b7e(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  ActionDialogPoint cursor{};
  (void)hooks.get_cursor_position(&cursor);
  void* window = hooks.window_from_point(cursor.x, cursor.y);
  while ((static_cast<std::uint32_t>(hooks.get_window_long(window, -16)) &
          0x40000000U) == 0x40000000U) {
    window = hooks.get_parent(window);
  }

  void* const dialog = load_pointer(receiver, kDialogOffset);
  const auto enabled = hooks.is_window_enabled(
      hooks.get_dialog_item(dialog, kControls[0]));
  if (!enabled || window != dialog) return 3;

  for (std::uint8_t index = 0; index < 3U; ++index) {
    ActionDialogRectangle rectangle{};
    void* const control = hooks.get_dialog_item(dialog, kControls[index]);
    (void)hooks.get_window_rectangle(control, &rectangle);
    if (hooks.point_in_rectangle(&rectangle, cursor.x, cursor.y)) {
      return index;
    }
  }
  return 3;
}

}  // namespace caocao::native
