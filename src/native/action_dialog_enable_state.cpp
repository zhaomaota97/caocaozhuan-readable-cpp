#include <caocao/native/action_dialog_enable_state.hpp>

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
constexpr std::uintptr_t kFixedWindowAddress = 0x004B600CU;
constexpr std::array<std::int32_t, 50> kControlTable = {
    0x44A, 0x44A, 0x495, 0x3F8, 0x496, 0x3F9, 0x49B, 0x49A, 0x49D, 0x498,
    0x49C, 0x499, 0x487, 0x3FB, 0x49E, 0x3F7, 0x49F, 0x3FA, 0x471, 0x590,
    0x56F, 0x582, 0x58A, 0x570, 0x58B, 0x58E, 0x579, 0x588, 0x591, 0x572,
    0x583, 0x58C, 0x573, 0x58D, 0x58F, 0x578, 0x589, 0x592, 0x575, 0x584,
    0x57A, 0x5B2, 0x5B3, 0x5B4, 0x5B5, 0x5B6, 0x5B7, 0x5B8, 0x5B9, 0x5BA,
};

void* __stdcall default_get_dialog_item(
    void* dialog, std::int32_t control) noexcept {
  return ::GetDlgItem(static_cast<HWND>(dialog), control);
}

std::int32_t __stdcall default_enable_window(
    void* window, std::int32_t enabled) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enabled);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void __fastcall default_refresh_rectangles(
    void* receiver, void*) noexcept {
  using Entry = void(__fastcall*)(void*, void*);
  reinterpret_cast<Entry>(static_cast<std::uintptr_t>(0x00469A5EU))(
      receiver, nullptr);
}

std::int32_t __stdcall default_send_message(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept {
  return static_cast<std::int32_t>(::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam));
}

void* __cdecl default_fixed_window() noexcept {
  void* window = nullptr;
  std::memcpy(&window,
              reinterpret_cast<const void*>(kFixedWindowAddress),
              sizeof(window));
  return window;
}

constexpr ActionDialogEnableStateDependencies kDefaultDependencies = {
    &default_get_dialog_item,
    &default_enable_window,
    &default_show_window,
    &default_refresh_rectangles,
    &default_send_message,
    &default_fixed_window,
};

ActionDialogEnableStateDependencies dependencies = kDefaultDependencies;

void* load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value,
              static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return reinterpret_cast<void*>(value);
}

}  // namespace

ActionDialogEnableStateDependencies&
action_dialog_enable_state_dependencies() noexcept {
  return dependencies;
}

void reset_action_dialog_enable_state_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall set_action_dialog_enabled_4698dd(
    void* receiver, void*, std::int32_t enabled) noexcept {
  auto& hooks = dependencies;
  void* const dialog = load_pointer(receiver, kDialogOffset);
  for (const auto control : kControlTable) {
    (void)hooks.enable_window(
        hooks.get_dialog_item(dialog, control), enabled);
  }

  if (enabled == 0) {
    (void)hooks.show_window(hooks.fixed_window(), 0);
    (void)hooks.enable_window(hooks.get_dialog_item(dialog, 0x403), 0);
    (void)hooks.enable_window(hooks.get_dialog_item(dialog, 0x404), 0);
    return;
  }

  (void)hooks.show_window(hooks.fixed_window(), 5);
  hooks.refresh_rectangles_469a5e(receiver, nullptr);
  void* const list = hooks.get_dialog_item(dialog, 0x44A);
  const auto first = hooks.send_message(list, 0x147, 0, 0);
  const auto second = hooks.send_message(list, 0x146, 0, 0);
  (void)hooks.enable_window(
      hooks.get_dialog_item(dialog, 0x403), first > 0 ? 1 : 0);
  (void)hooks.enable_window(
      hooks.get_dialog_item(dialog, 0x404),
      first < second - 1 ? 1 : 0);
}

}  // namespace caocao::native
