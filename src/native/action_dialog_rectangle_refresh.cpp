#include <caocao/native/action_dialog_rectangle_refresh.hpp>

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

void* __stdcall system_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __cdecl query_client_rectangle(
    void* window, NativeClientRectangle* rectangle) noexcept {
  return get_client_rectangle_in_parent_461b6a(window, rectangle);
}

std::int32_t __stdcall system_invalidate_rect(
    void* window, const NativeClientRectangle* rectangle,
    std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          reinterpret_cast<const RECT*>(rectangle), erase);
}

std::int32_t __stdcall system_update_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
}

constexpr ActionDialogRectangleRefreshDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &query_client_rectangle,
    &system_invalidate_rect,
    &system_update_window,
};

ActionDialogRectangleRefreshDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

}  // namespace

ActionDialogRectangleRefreshDependencies&
action_dialog_rectangle_refresh_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_rectangle_refresh_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall refresh_action_dialog_control_rectangles_469a5e(
    void* receiver, void*) noexcept {
  auto& hooks = dependencies;
  void* const dialog = load_pointer(receiver, kDialogOffset);
  NativeClientRectangle rectangle{};

  void* const first = hooks.get_dialog_item(dialog, 0x58E);
  (void)hooks.get_client_rectangle_in_parent_461b6a(first, &rectangle);
  (void)hooks.invalidate_rect(dialog, &rectangle, 0);

  void* const second = hooks.get_dialog_item(dialog, 0x58F);
  (void)hooks.get_client_rectangle_in_parent_461b6a(second, &rectangle);
  (void)hooks.invalidate_rect(dialog, &rectangle, 0);
  (void)hooks.update_window(dialog);
}

}  // namespace caocao::native
