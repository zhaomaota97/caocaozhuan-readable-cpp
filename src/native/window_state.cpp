#include <caocao/native/window_state.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {

namespace {

std::uintptr_t auxiliary_window_4b5fdc = 0;
std::uintptr_t popup_window_4b5fd8 = 0;
std::uintptr_t secondary_window_4b7508 = 0;
std::uintptr_t game_window_4b6a68 = 0;
std::array<std::uint8_t, 0x28> cursor_tracker_497fb0{};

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

void* __stdcall system_get_active_window() noexcept {
  return ::GetActiveWindow();
}

std::int32_t __stdcall system_get_cursor_position(void* point) noexcept {
  return ::GetCursorPos(static_cast<POINT*>(point));
}

std::int32_t __stdcall system_screen_to_client(
    void* window, void* point) noexcept {
  return ::ScreenToClient(static_cast<HWND>(window),
                          static_cast<POINT*>(point));
}

std::int32_t __stdcall system_client_to_screen(
    void* window, void* point) noexcept {
  return ::ClientToScreen(static_cast<HWND>(window),
                          static_cast<POINT*>(point));
}

std::int32_t __stdcall system_get_window_rectangle(
    void* window, void* rectangle) noexcept {
  return ::GetWindowRect(static_cast<HWND>(window),
                         static_cast<RECT*>(rectangle));
}

IsWindowVisibleEntry is_window_visible_entry = &system_is_window_visible;
ShowWindowEntry show_window_entry = &system_show_window;
SendMessageEntry send_message_entry = &system_send_message;
GetActiveWindowEntry get_active_window_entry = &system_get_active_window;
GetCursorPositionEntry get_cursor_position_entry = &system_get_cursor_position;
ScreenToClientEntry screen_to_client_entry = &system_screen_to_client;
ClientToScreenEntry client_to_screen_entry = &system_client_to_screen;
GetWindowRectangleEntry get_window_rectangle_entry =
    &system_get_window_rectangle;
CursorPositionEntry cursor_position_entry_4261dd = &cursor_position_4261dd;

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

void set_get_active_window_entry(GetActiveWindowEntry entry) noexcept {
  get_active_window_entry = entry;
}

GetActiveWindowEntry get_get_active_window_entry() noexcept {
  return get_active_window_entry;
}

void set_get_cursor_position_entry(GetCursorPositionEntry entry) noexcept {
  get_cursor_position_entry = entry;
}

GetCursorPositionEntry get_get_cursor_position_entry() noexcept {
  return get_cursor_position_entry;
}

void set_screen_to_client_entry(ScreenToClientEntry entry) noexcept {
  screen_to_client_entry = entry;
}

ScreenToClientEntry get_screen_to_client_entry() noexcept {
  return screen_to_client_entry;
}

void set_client_to_screen_entry(ClientToScreenEntry entry) noexcept {
  client_to_screen_entry = entry;
}

ClientToScreenEntry get_client_to_screen_entry() noexcept {
  return client_to_screen_entry;
}

void set_get_window_rectangle_entry(GetWindowRectangleEntry entry) noexcept {
  get_window_rectangle_entry = entry;
}

GetWindowRectangleEntry get_get_window_rectangle_entry() noexcept {
  return get_window_rectangle_entry;
}

void set_cursor_position_entry_4261dd(CursorPositionEntry entry) noexcept {
  cursor_position_entry_4261dd = entry;
}

CursorPositionEntry get_cursor_position_entry_4261dd() noexcept {
  return cursor_position_entry_4261dd;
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

void set_game_window_handle_4b6a68(std::uintptr_t handle) noexcept {
  game_window_4b6a68 = handle;
}

AuxiliaryWindowSnapshot auxiliary_window_snapshot() noexcept {
  return {auxiliary_window_4b5fdc, popup_window_4b5fd8,
          secondary_window_4b7508};
}

CursorTrackerSnapshot cursor_tracker_snapshot() noexcept {
  return {cursor_tracker_497fb0};
}

void set_cursor_tracker_state(const CursorTrackerSnapshot& state) noexcept {
  cursor_tracker_497fb0 = state.bytes_497fb0;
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

NativeWindowPoint* cursor_position_4261dd(
    void* tracker, void* active_window) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(tracker);
  auto* screen_position = reinterpret_cast<NativeWindowPoint*>(bytes + 0x10);
  auto* client_position = reinterpret_cast<NativeWindowPoint*>(bytes + 0x18);
  if (active_window == get_active_window_entry()) {
    get_cursor_position_entry(screen_position);
    *client_position = *screen_position;
    screen_to_client_entry(active_window, client_position);
    return client_position;
  }
  return reinterpret_cast<NativeWindowPoint*>(bytes + 0x20);
}

namespace {

bool point_inside_window(const NativeWindowPoint& point,
                         const NativeWindowRectangle& rectangle) noexcept {
  return rectangle.left <= point.x && point.x <= rectangle.right &&
         rectangle.top <= point.y && point.y <= rectangle.bottom;
}

}  // namespace

std::int32_t cursor_inside_game_windows_47c156() noexcept {
  auto* window = reinterpret_cast<void*>(game_window_4b6a68);
  NativeWindowPoint point = *cursor_position_entry_4261dd(
      cursor_tracker_497fb0.data(), window);
  client_to_screen_entry(window, &point);

  NativeWindowRectangle rectangle{};
  get_window_rectangle_entry(window, &rectangle);
  if (!point_inside_window(point, rectangle)) return 0;

  std::int32_t result = 0;
  auto* popup = reinterpret_cast<void*>(popup_window_4b5fd8);
  if (is_window_visible_entry(popup) != 0) {
    get_window_rectangle_entry(popup, &rectangle);
    if (point_inside_window(point, rectangle)) result = 1;
  }

  auto* secondary = reinterpret_cast<void*>(secondary_window_4b7508);
  if (is_window_visible_entry(secondary) != 0) {
    get_window_rectangle_entry(secondary, &rectangle);
    if (point_inside_window(point, rectangle)) result = 1;
  }
  return result;
}

}  // namespace caocao::native
