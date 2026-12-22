#include <caocao/native/action_dialog_navigation.hpp>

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

std::int32_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

void __fastcall native_notify_selection(
    void* receiver, void* unused_edx, std::int16_t code, void* window) noexcept {
  using Entry = void(__fastcall*)(void*, void*, std::int16_t, void*);
  (void)unused_edx;
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00469ECBU))(
      receiver, nullptr, code, window);
}

constexpr ActionDialogNavigationDependencies kDefaultDependencies = {
    &system_get_dialog_item,
    &system_send_message,
    &native_notify_selection,
};

ActionDialogNavigationDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

std::int32_t add_wrapping(std::int32_t left, std::int32_t right) noexcept {
  const auto bits = static_cast<std::uint32_t>(left) +
      static_cast<std::uint32_t>(right);
  std::int32_t result = 0;
  std::memcpy(&result, &bits, sizeof(result));
  return result;
}

}  // namespace

ActionDialogNavigationDependencies&
action_dialog_navigation_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_navigation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall scroll_action_dialog_selection_469adc(
    void* receiver, void*, std::int32_t delta) noexcept {
  auto& hooks = dependencies;
  void* const dialog = load_pointer(receiver, kDialogOffset);
  void* const list = hooks.get_dialog_item(dialog, 0x44A);
  const std::int32_t first = hooks.send_message(list, 0x147U, 0, 0);
  std::int32_t candidate = add_wrapping(first, delta);
  const std::int32_t count = hooks.send_message(list, 0x146U, 0, 0);
  if (candidate < 0) {
    candidate = 0;
  } else if (count <= candidate) {
    candidate = add_wrapping(count, -1);
  }
  if (candidate != first) {
    (void)hooks.send_message(
        list, 0x14EU, static_cast<std::uint32_t>(candidate), 0);
    hooks.notify_selection_469ecb(receiver, nullptr, 9, nullptr);
  }
}

}  // namespace caocao::native
