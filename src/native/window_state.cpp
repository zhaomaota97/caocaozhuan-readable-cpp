#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {

namespace {

std::uintptr_t auxiliary_window_4b5fdc = 0;
std::uintptr_t popup_window_4b5fd8 = 0;
std::uintptr_t secondary_window_4b7508 = 0;

std::int32_t __stdcall system_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(w_param),
      static_cast<LPARAM>(l_param)));
}

IsWindowVisibleEntry is_window_visible_entry = &system_is_window_visible;
ShowWindowEntry show_window_entry = &system_show_window;
SendMessageEntry send_message_entry = &system_send_message;

}  // namespace

void set_is_window_visible_entry(IsWindowVisibleEntry entry) noexcept {
  is_window_visible_entry = entry;
}

IsWindowVisibleEntry get_is_window_visible_entry() noexcept {
  return is_window_visible_entry;
}

void set_show_window_entry(ShowWindowEntry entry) noexcept {
  show_window_entry = entry;
}

ShowWindowEntry get_show_window_entry() noexcept {
  return show_window_entry;
}

void set_send_message_entry(SendMessageEntry entry) noexcept {
  send_message_entry = entry;
}

SendMessageEntry get_send_message_entry() noexcept {
  return send_message_entry;
}

void set_auxiliary_window_handle_4b5fdc(std::uintptr_t handle) noexcept {
  auxiliary_window_4b5fdc = handle;
}

void set_popup_window_handle_4b5fd8(std::uintptr_t handle) noexcept {
  popup_window_4b5fd8 = handle;
}

void set_secondary_window_handle_4b7508(std::uintptr_t handle) noexcept {
  secondary_window_4b7508 = handle;
}

AuxiliaryWindowSnapshot auxiliary_window_snapshot() noexcept {
  return {auxiliary_window_4b5fdc, popup_window_4b5fd8,
          secondary_window_4b7508};
}

void hide_auxiliary_windows_47c0e9() noexcept {
  if (is_window_visible_entry(
          reinterpret_cast<void*>(auxiliary_window_4b5fdc)) != 0) {
    show_window_entry(
        reinterpret_cast<void*>(auxiliary_window_4b5fdc), 0);
  }
  if (is_window_visible_entry(
          reinterpret_cast<void*>(popup_window_4b5fd8)) != 0) {
    send_message_entry(reinterpret_cast<void*>(popup_window_4b5fd8),
                       0x111U, 0x9cbdU, 0);
  }
  if (is_window_visible_entry(
          reinterpret_cast<void*>(secondary_window_4b7508)) != 0) {
    show_window_entry(
        reinterpret_cast<void*>(secondary_window_4b7508), 0);
  }
}

}  // namespace caocao::native
