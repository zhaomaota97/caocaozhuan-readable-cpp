#include <caocao/native/window_state.hpp>

#include <caocao/native/game_globals.hpp>
#include <caocao/native/native_object_lifecycle.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstring>

namespace caocao::native {

namespace {

std::uintptr_t auxiliary_window = 0;
std::uintptr_t popup_window_auxiliary_window_snapshot = 0;
std::uintptr_t secondary_window = 0;
std::uintptr_t repaint_window_set_repaint_window_handle_slot_1 = 0;
std::uintptr_t repaint_window_set_repaint_window_handle_slot_2 = 0;
std::uintptr_t game_window = 0;
std::uintptr_t active_window = 0;
std::uint32_t application_exit_state = 0;
std::uintptr_t program_instance = 0;
std::uintptr_t child_window = 0;
std::array<std::uint8_t, 0x40> cursor_tracker{};
bool recorded_input_cursor_valid = false;
NativeWindowPoint recorded_input_cursor{};
WindowModuleMetrics window_module_metrics_storage{};

constexpr std::uintptr_t kNativeGameWindow = 0x004B6A68U;
constexpr std::uintptr_t kNativeActiveWindow = 0x004B6A8CU;
constexpr std::uintptr_t kNativeCursorTracker = 0x00497FB0U;
constexpr std::uintptr_t kNativeProgramInstance = 0x004B6A60U;
constexpr std::uintptr_t kNativeAuxiliaryWindow = 0x004B5FDCU;
constexpr std::uintptr_t kNativePopupWindow = 0x004B5FD8U;
constexpr std::uintptr_t kNativeSecondaryWindow = 0x004B7508U;
constexpr std::uintptr_t kNativeRepaintWindowSlot1 = 0x004B6014U;
constexpr std::uintptr_t kNativeRepaintWindowSlot2 = 0x004B6018U;
constexpr std::uintptr_t kNativeChildWindow = 0x004B6020U;
constexpr std::uintptr_t kNativeProgramExitState = 0x004B6A6CU;
constexpr std::array<std::uintptr_t, 10> kNativeWindowModuleMetrics = {
    0x00486828U, 0x0048682CU,
    0x00486900U, 0x00486904U, 0x00486908U, 0x0048690CU,
    0x00486910U, 0x00486914U, 0x00486918U, 0x0048691CU,
};

std::uintptr_t& handle_storage(
    std::uintptr_t native_address, std::uintptr_t& fallback) noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uintptr_t*>(native_address);
  }
  return fallback;
}

std::int32_t __stdcall system_is_window_visible(void* window) noexcept {
  return ::IsWindowVisible(static_cast<HWND>(window));
}

std::int32_t __stdcall system_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

std::int32_t __stdcall system_is_iconic(void* window) noexcept {
  return ::IsIconic(static_cast<HWND>(window));
}

std::int32_t __stdcall system_is_zoomed(void* window) noexcept {
  return ::IsZoomed(static_cast<HWND>(window));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t w_param,
    std::intptr_t l_param) noexcept {
  return static_cast<std::intptr_t>(::SendMessageA(
      static_cast<HWND>(window), message, static_cast<WPARAM>(w_param),
      static_cast<LPARAM>(l_param)));
}

std::int32_t __stdcall system_get_window_long(
    void* window, std::int32_t index) noexcept {
  return static_cast<std::int32_t>(::GetWindowLongA(
      static_cast<HWND>(window), index));
}

std::int32_t __stdcall system_set_window_long(
    void* window, std::int32_t index, std::int32_t value) noexcept {
  return static_cast<std::int32_t>(::SetWindowLongA(
      static_cast<HWND>(window), index, value));
}

std::int32_t __stdcall system_adjust_window_rect(
    void* rectangle, std::uint32_t style, std::int32_t menu) noexcept {
  return ::AdjustWindowRect(static_cast<RECT*>(rectangle), style, menu);
}

std::int32_t __stdcall system_set_window_text(
    void* window, const char* text) noexcept {
  return ::SetWindowTextA(static_cast<HWND>(window), text);
}

std::int32_t __stdcall system_repaint_window(void* window) noexcept {
  return ::UpdateWindow(static_cast<HWND>(window));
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

std::int32_t __stdcall system_invalidate_rect(
    void* window, const void* rectangle, std::int32_t erase) noexcept {
  return ::InvalidateRect(static_cast<HWND>(window),
                          static_cast<const RECT*>(rectangle), erase);
}

void* __stdcall system_set_parent(void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

void __cdecl system_select_reparent_surface(std::int32_t value) noexcept {
  select_surface_draw_base(value);
}

void __cdecl system_set_reparent_surface_mode(std::uint32_t value) noexcept {
  set_selected_surface_mode(value);
}

void __cdecl system_plot_reparent_pixel(
    std::int32_t x, std::int32_t y) noexcept {
  plot_surface_pixel(x, y);
}

WindowReparentDependencies reparent_dependencies{
    &system_set_parent,
    &system_select_reparent_surface,
    &system_set_reparent_surface_mode,
    &system_plot_reparent_pixel,
};

IsWindowVisibleEntry is_window_visible_entry = &system_is_window_visible;
ShowWindowEntry show_window_entry = &system_show_window;
IsIconicEntry is_iconic_entry = &system_is_iconic;
IsZoomedEntry is_zoomed_entry = &system_is_zoomed;
SendMessageEntry send_message_entry = &system_send_message;
GetWindowLongEntry get_window_long_entry = &system_get_window_long;
SetWindowLongEntry set_window_long_entry = &system_set_window_long;
AdjustWindowRectEntry adjust_window_rect_entry = &system_adjust_window_rect;
SetWindowTextEntry set_window_text_entry = &system_set_window_text;
RepaintWindowEntry repaint_window_entry = &system_repaint_window;
InvalidateRectEntry invalidate_rect_entry = &system_invalidate_rect;
GetActiveWindowEntry get_active_window_entry = &system_get_active_window;
GetCursorPositionEntry get_cursor_position_callback =
    &system_get_cursor_position;
ScreenToClientEntry screen_to_client_entry = &system_screen_to_client;
ClientToScreenEntry client_to_screen_entry = &system_client_to_screen;
GetWindowRectangleEntry get_window_rectangle_entry =
    &system_get_window_rectangle;
CursorPositionEntry cursor_position_callback = &cursor_position;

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

void set_is_iconic_entry(IsIconicEntry entry) noexcept {
  is_iconic_entry = entry;
}

IsIconicEntry get_is_iconic_entry() noexcept {
  return is_iconic_entry;
}

void set_is_zoomed_entry(IsZoomedEntry entry) noexcept {
  is_zoomed_entry = entry;
}

IsZoomedEntry get_is_zoomed_entry() noexcept {
  return is_zoomed_entry;
}

void set_send_message_entry(SendMessageEntry entry) noexcept {
  send_message_entry = entry;
}

SendMessageEntry get_send_message_entry() noexcept {
  return send_message_entry;
}

void set_get_window_long_entry(GetWindowLongEntry entry) noexcept {
  get_window_long_entry = entry;
}

GetWindowLongEntry get_get_window_long_entry() noexcept {
  return get_window_long_entry;
}

void set_set_window_long_entry(SetWindowLongEntry entry) noexcept {
  set_window_long_entry = entry;
}

SetWindowLongEntry get_set_window_long_entry() noexcept {
  return set_window_long_entry;
}

void set_adjust_window_rect_entry(AdjustWindowRectEntry entry) noexcept {
  adjust_window_rect_entry = entry;
}

AdjustWindowRectEntry get_adjust_window_rect_entry() noexcept {
  return adjust_window_rect_entry;
}

void set_set_window_text_entry(SetWindowTextEntry entry) noexcept {
  set_window_text_entry = entry;
}

SetWindowTextEntry get_set_window_text_entry() noexcept {
  return set_window_text_entry;
}

void set_repaint_window_entry(RepaintWindowEntry entry) noexcept {
  repaint_window_entry = entry;
}

RepaintWindowEntry get_repaint_window_entry() noexcept {
  return repaint_window_entry;
}

void set_window_state_invalidate_rect_entry(InvalidateRectEntry entry) noexcept {
  invalidate_rect_entry = entry;
}

InvalidateRectEntry get_window_state_invalidate_rect_entry() noexcept {
  return invalidate_rect_entry;
}

void set_get_active_window_entry(GetActiveWindowEntry entry) noexcept {
  get_active_window_entry = entry;
}

GetActiveWindowEntry get_get_active_window_entry() noexcept {
  return get_active_window_entry;
}

void set_get_cursor_position_entry(GetCursorPositionEntry entry) noexcept {
  get_cursor_position_callback = entry;
}

GetCursorPositionEntry get_get_cursor_position_entry() noexcept {
  return get_cursor_position_callback;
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

void set_cursor_position_entry(CursorPositionEntry entry) noexcept {
  cursor_position_callback = entry;
}

CursorPositionEntry get_cursor_position_entry() noexcept {
  return cursor_position_callback;
}

WindowReparentDependencies& window_reparent_dependencies() noexcept {
  return reparent_dependencies;
}

void reset_window_reparent_dependencies() noexcept {
  reparent_dependencies = {
      &system_set_parent,
      &system_select_reparent_surface,
      &system_set_reparent_surface_mode,
      &system_plot_reparent_pixel,
  };
}

void set_auxiliary_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeAuxiliaryWindow, auxiliary_window) = handle;
}

std::uintptr_t auxiliary_window_handle() noexcept {
  return handle_storage(kNativeAuxiliaryWindow, auxiliary_window);
}

WindowModuleMetrics window_module_metrics() noexcept {
  if (native_image_is_mapped()) {
    std::array<std::uint32_t, 10> values{};
    for (std::size_t index = 0; index < values.size(); ++index) {
      std::memcpy(&values[index],
                  reinterpret_cast<const void*>(
                      kNativeWindowModuleMetrics[index]),
                  sizeof(values[index]));
    }
    WindowModuleMetrics metrics{};
    std::memcpy(&metrics, values.data(), sizeof(metrics));
    return metrics;
  }
  return window_module_metrics_storage;
}

void set_window_module_metrics(const WindowModuleMetrics& metrics) noexcept {
  if (native_image_is_mapped()) {
    std::array<std::uint32_t, 10> values{};
    std::memcpy(values.data(), &metrics, sizeof(metrics));
    for (std::size_t index = 0; index < values.size(); ++index) {
      std::memcpy(reinterpret_cast<void*>(
                      kNativeWindowModuleMetrics[index]),
                  &values[index], sizeof(values[index]));
    }
    return;
  }
  window_module_metrics_storage = metrics;
}

void set_popup_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativePopupWindow,
                 popup_window_auxiliary_window_snapshot) = handle;
}

void set_secondary_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeSecondaryWindow, secondary_window) = handle;
}

void set_repaint_window_handle_run_slot_1(std::uintptr_t handle) noexcept {
  handle_storage(kNativeRepaintWindowSlot1,
                 repaint_window_set_repaint_window_handle_slot_1) = handle;
}

std::uintptr_t repaint_window_handle_construct_session_window_slot_1() noexcept {
  return handle_storage(
      kNativeRepaintWindowSlot1,
      repaint_window_set_repaint_window_handle_slot_1);
}

void set_repaint_window_handle_run_slot_2(std::uintptr_t handle) noexcept {
  handle_storage(kNativeRepaintWindowSlot2,
                 repaint_window_set_repaint_window_handle_slot_2) = handle;
}

std::uintptr_t repaint_window_handle_construct_session_window_slot_2() noexcept {
  return handle_storage(
      kNativeRepaintWindowSlot2,
      repaint_window_set_repaint_window_handle_slot_2);
}

void set_game_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeGameWindow, game_window) = handle;
}

std::uintptr_t game_window_handle() noexcept {
  return handle_storage(kNativeGameWindow, game_window);
}

void set_active_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeActiveWindow, active_window) = handle;
}

std::uintptr_t active_window_handle() noexcept {
  return handle_storage(kNativeActiveWindow, active_window);
}

void set_program_exit_state(std::uint32_t value) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::uint32_t*>(kNativeProgramExitState) = value;
    return;
  }
  application_exit_state = value;
}

std::uint32_t program_exit_state() noexcept {
  if (native_image_is_mapped()) {
    return *reinterpret_cast<std::uint32_t*>(kNativeProgramExitState);
  }
  return application_exit_state;
}

void set_program_instance_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeProgramInstance, program_instance) = handle;
}

std::uintptr_t program_instance_handle() noexcept {
  return handle_storage(kNativeProgramInstance, program_instance);
}

void set_child_window_handle(std::uintptr_t handle) noexcept {
  handle_storage(kNativeChildWindow, child_window) = handle;
}

std::uintptr_t child_window_handle() noexcept {
  return handle_storage(kNativeChildWindow, child_window);
}

AuxiliaryWindowSnapshot auxiliary_window_snapshot() noexcept {
  return {
      handle_storage(kNativeAuxiliaryWindow, auxiliary_window),
      handle_storage(kNativePopupWindow,
                     popup_window_auxiliary_window_snapshot),
      handle_storage(kNativeSecondaryWindow, secondary_window),
  };
}

CursorTrackerSnapshot cursor_tracker_snapshot() noexcept {
  if (native_image_is_mapped()) {
    return {*reinterpret_cast<std::array<std::uint8_t, 0x40>*>(
        kNativeCursorTracker)};
  }
  return {cursor_tracker};
}

void set_cursor_tracker_state(const CursorTrackerSnapshot& state) noexcept {
  if (native_image_is_mapped()) {
    *reinterpret_cast<std::array<std::uint8_t, 0x40>*>(kNativeCursorTracker) =
        state.bytes;
    return;
  }
  cursor_tracker = state.bytes;
}

void set_recorded_input_cursor_position(
    std::int32_t x, std::int32_t y) noexcept {
  recorded_input_cursor.x = x;
  recorded_input_cursor.y = y;
  recorded_input_cursor_valid = true;
}

void clear_recorded_input_cursor_position() noexcept {
  recorded_input_cursor_valid = false;
}

void __cdecl reparent_child_window(void* parent) noexcept {
  auto& hooks = window_reparent_dependencies();
  auto* const child = reinterpret_cast<void*>(child_window_handle());
  (void)hooks.set_parent(child, parent);
  hooks.select_surface(0x15);
  hooks.set_surface_mode(7U);
  hooks.plot_pixel(0, 0);
  (void)hooks.set_parent(child, reinterpret_cast<void*>(game_window_handle()));
  hooks.select_surface(0);
}

void repaint_window_default_refresh_window(void* window) noexcept {
  (void)invalidate_rect_entry(window, nullptr, 1);
  (void)repaint_window_entry(window);
  if (window != reinterpret_cast<void*>(game_window_handle())) return;

  auto* const first = reinterpret_cast<void*>(
      repaint_window_handle_construct_session_window_slot_1());
  (void)invalidate_rect_entry(first, nullptr, 1);
  (void)repaint_window_entry(first);

  auto* const second = reinterpret_cast<void*>(
      repaint_window_handle_construct_session_window_slot_2());
  (void)invalidate_rect_entry(second, nullptr, 1);
  (void)repaint_window_entry(second);

  auto* const auxiliary = reinterpret_cast<void*>(auxiliary_window_handle());
  (void)invalidate_rect_entry(auxiliary, nullptr, 1);
  (void)repaint_window_entry(auxiliary);
}

void hide_auxiliary_windows() noexcept {
  const auto windows = auxiliary_window_snapshot();
  if (is_window_visible_entry(
          reinterpret_cast<void*>(windows.auxiliary_window)) != 0) {
    show_window_entry(
        reinterpret_cast<void*>(windows.auxiliary_window), 0);
  }
  if (is_window_visible_entry(
          reinterpret_cast<void*>(
              windows.popup_window_auxiliary_window_snapshot)) != 0) {
    send_message_entry(reinterpret_cast<void*>(
                           windows.popup_window_auxiliary_window_snapshot),
                       0x111U, 0x9cbdU, 0);
  }
  if (is_window_visible_entry(
          reinterpret_cast<void*>(windows.secondary_window)) != 0) {
    show_window_entry(
        reinterpret_cast<void*>(windows.secondary_window), 0);
  }
}

NativeWindowPoint* cursor_position(
    void* tracker, void* window) noexcept {
  auto* bytes = static_cast<std::uint8_t*>(tracker);
  auto* screen_position = reinterpret_cast<NativeWindowPoint*>(bytes + 0x10);
  auto* client_position = reinterpret_cast<NativeWindowPoint*>(bytes + 0x18);
  if (recorded_input_cursor_valid) {
    *client_position = recorded_input_cursor;
    *screen_position = recorded_input_cursor;
    get_client_to_screen_entry()(window, screen_position);
    return client_position;
  }
  if (window == get_active_window_entry()) {
    get_cursor_position_callback(screen_position);
    *client_position = *screen_position;
    screen_to_client_entry(window, client_position);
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

std::int32_t cursor_inside_game_windows() noexcept {
  auto* window = reinterpret_cast<void*>(game_window_handle());
  NativeWindowPoint point = *cursor_position_callback(
      native_image_is_mapped()
          ? reinterpret_cast<std::uint8_t*>(kNativeCursorTracker)
          : cursor_tracker.data(),
      window);
  client_to_screen_entry(window, &point);

  NativeWindowRectangle rectangle{};
  get_window_rectangle_entry(window, &rectangle);
  if (!point_inside_window(point, rectangle)) return 0;

  std::int32_t result = 0;
  const auto windows = auxiliary_window_snapshot();
  auto* popup = reinterpret_cast<void*>(
      windows.popup_window_auxiliary_window_snapshot);
  if (is_window_visible_entry(popup) != 0) {
    get_window_rectangle_entry(popup, &rectangle);
    if (point_inside_window(point, rectangle)) result = 1;
  }

  auto* secondary = reinterpret_cast<void*>(windows.secondary_window);
  if (is_window_visible_entry(secondary) != 0) {
    get_window_rectangle_entry(secondary, &rectangle);
    if (point_inside_window(point, rectangle)) result = 1;
  }
  return result;
}

}  // namespace caocao::native
