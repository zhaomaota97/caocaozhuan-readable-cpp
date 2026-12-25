#include <caocao/native/main_window_creation.hpp>

#include <caocao/native/cursor_resource_loading.hpp>
#include <caocao/native/game_globals.hpp>
#include <caocao/native/game_window_procedure.hpp>
#include <caocao/native/native_message_dialog.hpp>
#include <caocao/native/window_initialization.hpp>
#include <caocao/native/window_module_state.hpp>
#include <caocao/native/window_resource_setup.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace caocao::native {
namespace {

constexpr std::uintptr_t kWindowClassName = 0x0048E848U;
constexpr std::uintptr_t kWindowMenuName = 0x0048E980U;
constexpr std::uintptr_t kCursorHolder = 0x00497FB0U;
constexpr std::uintptr_t kApplicationInstanceSlot = 0x004B6A60U;
constexpr std::uintptr_t kGameWindowSlot = 0x004B6A68U;
constexpr std::uintptr_t kAlreadyRunningMessage = 0x0048E958U;
constexpr std::uintptr_t kColorDepthMessage = 0x0048E964U;
constexpr std::uintptr_t kScreenSizeMessage = 0x0048E988U;
constexpr std::int32_t kMinimumClientWidth = 0x280;
constexpr std::int32_t kMinimumClientHeight = 0x188;
constexpr std::int32_t kMinimumRequestedHeight = 0x1E0;
constexpr std::uint32_t kWindowStyle = 0x023F0000U;
constexpr std::int32_t kUseDefault = static_cast<std::int32_t>(0x80000000U);

std::intptr_t __stdcall default_window_procedure(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return static_cast<std::intptr_t>(
      route_game_main_window_message(window, message, wparam, lparam));
}

void* __stdcall system_find_window(
    const char* class_name, const char* window_name) noexcept {
  return ::FindWindowA(class_name, window_name);
}

std::int32_t __stdcall system_is_iconic(void* window) noexcept {
  return ::IsIconic(static_cast<HWND>(window));
}

std::intptr_t __stdcall system_send_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return ::SendMessageA(
      static_cast<HWND>(window), message, wparam, lparam);
}

void* __stdcall system_get_last_active_popup(void* window) noexcept {
  return ::GetLastActivePopup(static_cast<HWND>(window));
}

std::int32_t __stdcall system_bring_window_to_top(void* window) noexcept {
  return ::BringWindowToTop(static_cast<HWND>(window));
}

void* __stdcall system_get_device_context(void* window) noexcept {
  return ::GetDC(static_cast<HWND>(window));
}

std::int32_t __stdcall system_get_device_caps(
    void* context, int index) noexcept {
  return ::GetDeviceCaps(static_cast<HDC>(context), index);
}

std::int32_t __stdcall system_release_device_context(
    void* window, void* context) noexcept {
  return ::ReleaseDC(static_cast<HWND>(window), static_cast<HDC>(context));
}

void __cdecl show_fixed_error(const char* message) noexcept {
  show_native_error_message(message);
}

void* __stdcall system_load_icon(void* instance, const char* icon) noexcept {
  return ::LoadIconA(static_cast<HINSTANCE>(instance), icon);
}

std::uint16_t __stdcall system_register_class(
    const ApplicationWindowClass* definition) noexcept {
  static_assert(sizeof(ApplicationWindowClass) == sizeof(WNDCLASSA));
  return ::RegisterClassA(
      reinterpret_cast<const WNDCLASSA*>(definition));
}

void* __stdcall system_create_window(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept {
  return ::CreateWindowExA(
      extended_style, class_name, window_name, style, x, y, width, height,
      static_cast<HWND>(parent), static_cast<HMENU>(menu),
      static_cast<HINSTANCE>(instance), parameter);
}

std::int32_t __stdcall system_parameters_info(
    std::uint32_t action, std::uint32_t parameter,
    ApplicationWindowRectangle* output, std::uint32_t win_ini) noexcept {
  return ::SystemParametersInfoA(action, parameter, output, win_ini);
}

std::uintptr_t __stdcall system_set_timer(
    void* window, std::uintptr_t identifier, std::uint32_t timeout,
    void* procedure) noexcept {
  return ::SetTimer(
      static_cast<HWND>(window), identifier, timeout,
      reinterpret_cast<TIMERPROC>(procedure));
}

ApplicationWindowState state = {nullptr, nullptr, 640, 480};

void store_native_handle(std::uintptr_t address, void* handle) noexcept {
  const auto value = static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(handle));
  std::memcpy(reinterpret_cast<void*>(address), &value, sizeof(value));
}

constexpr MainWindowCreationDependencies kDefaultDependencies = {
    &system_find_window,
    &system_is_iconic,
    &system_send_message,
    &system_get_last_active_popup,
    &system_bring_window_to_top,
    &system_get_device_context,
    &system_get_device_caps,
    &system_release_device_context,
    &show_fixed_error,
    &system_load_icon,
    &system_register_class,
    &default_window_procedure,
    &query_work_area,
    &constrain_window_layout,
    &system_create_window,
    &system_parameters_info,
    &register_renderer_surface,
    &set_window_layout_origin,
    &select_surface_draw_base,
    &resize_game_window,
    &load_cursor_resources,
    &initialize_window_resources,
    &initialize_session_window,
    &system_set_timer,
};

MainWindowCreationDependencies dependencies = kDefaultDependencies;

std::int32_t snap_up_to_grid(std::int32_t value) noexcept {
  return (value / 16 + 1) * 16;
}

void activate_existing_window(void* window) noexcept {
  auto& hooks = dependencies;
  if (hooks.is_iconic(window) != 0) {
    (void)hooks.send_message(window, 0x0112U, 0xF120U, 0);
  }
  void* const popup = hooks.get_last_active_popup(window);
  (void)hooks.bring_window_to_top(window);
  if (popup != window) (void)hooks.bring_window_to_top(popup);
  hooks.show_error(reinterpret_cast<const char*>(kAlreadyRunningMessage));
}

}  // namespace

MainWindowCreationDependencies& main_window_creation_dependencies() noexcept {
  return dependencies;
}

void reset_main_window_creation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

ApplicationWindowState& application_window_state() noexcept {
  return state;
}

void reset_application_window_state() noexcept {
  state = {nullptr, nullptr, 640, 480};
}

std::uint32_t __stdcall create_main_window(
    void* instance, std::uint32_t register_class) noexcept {
  auto& hooks = dependencies;
  const auto* const class_name =
      reinterpret_cast<const char*>(kWindowClassName);
  void* const existing = hooks.find_window(class_name, nullptr);
  std::fprintf(stderr, "readable-window existing=%p class=%p\n", existing,
               static_cast<const void*>(class_name));
  std::fflush(stderr);
  if (existing != nullptr) {
    activate_existing_window(existing);
    return 0;
  }

  state.application_instance = instance;
  set_program_instance_handle(
      reinterpret_cast<std::uintptr_t>(instance));
  store_native_handle(kApplicationInstanceSlot, instance);
  void* const context = hooks.get_device_context(nullptr);
  if (context != nullptr) {
    const auto bits = hooks.get_device_caps(context, 12);
    (void)hooks.release_device_context(nullptr, context);
    if (bits < 8) {
      std::fprintf(stderr, "readable-window color-bits=%ld\n",
                   static_cast<long>(bits));
      std::fflush(stderr);
      hooks.show_error(reinterpret_cast<const char*>(kColorDepthMessage));
      return 0;
    }
  }

  if (register_class == 0U) {
    const ApplicationWindowClass definition = {
        0x0000100BU,
        hooks.window_procedure,
        0,
        0,
        instance,
        hooks.load_icon(
            instance, reinterpret_cast<const char*>(0x89U)),
        nullptr,
        reinterpret_cast<void*>(static_cast<std::uintptr_t>(6U)),
        reinterpret_cast<const char*>(kWindowMenuName),
        class_name,
    };
    const auto class_result = hooks.register_class(&definition) & 0xFFFFU;
    std::fprintf(stderr, "readable-window register-class=%u error=%lu\n",
                 static_cast<unsigned>(class_result),
                 static_cast<unsigned long>(GetLastError()));
    std::fflush(stderr);
    if (class_result == 0U) return 0;
  }

  std::int32_t screen_width = 0;
  std::int32_t screen_height = 0;
  hooks.query_work_area(screen_width, screen_height);
  std::fprintf(stderr, "readable-window work-area=%ldx%ld\n",
               static_cast<long>(screen_width), static_cast<long>(screen_height));
  std::fflush(stderr);
  if (screen_width < kMinimumClientWidth ||
      screen_height < kMinimumClientHeight) {
    hooks.show_error(reinterpret_cast<const char*>(kScreenSizeMessage));
    return 0;
  }

  const auto requested_width = snap_up_to_grid(screen_width);
  auto requested_height = snap_up_to_grid(screen_height);
  if (requested_height < kMinimumRequestedHeight) {
    requested_height = kMinimumRequestedHeight;
  }
  hooks.constrain_layout(requested_width, requested_height);

  state.main_window = hooks.create_window(
      0U, class_name, class_name, kWindowStyle, kUseDefault, kUseDefault,
      kUseDefault, kUseDefault, nullptr, nullptr, instance, nullptr);
  store_native_handle(kGameWindowSlot, state.main_window);
  std::fprintf(stderr, "readable-window create=%p error=%lu\n", state.main_window,
               static_cast<unsigned long>(GetLastError()));
  std::fflush(stderr);
  if (state.main_window == nullptr) return 0;

  ApplicationWindowRectangle work_area{};
  (void)hooks.system_parameters(0x30U, 0U, &work_area, 0U);
  auto work_width = snap_up_to_grid(work_area.right - work_area.left);
  auto work_height = snap_up_to_grid(work_area.bottom - work_area.top);
  if (work_width < kMinimumClientWidth) work_width = kMinimumClientWidth;
  if (work_height < kMinimumRequestedHeight) {
    work_height = kMinimumRequestedHeight;
  }

  (void)hooks.register_surface(
      state.main_window, work_width, work_height, 1U);
  hooks.set_layout_origin(
      work_area.right - work_area.left,
      work_area.bottom - work_area.top);
  hooks.select_surface(0);

  const auto bounded_height = state.maximum_height < requested_height
      ? state.maximum_height : requested_height;
  hooks.resize_window(
      state.maximum_width, bounded_height - 0x28, 0U);

  if (hooks.load_cursors(
          reinterpret_cast<void*>(kCursorHolder), nullptr) == 0U) {
    std::fprintf(stderr, "readable-window load-cursors failed\n");
    std::fflush(stderr);
    return 0;
  }
  const auto resource_result = hooks.setup_resources(state.application_instance);
  std::fprintf(stderr, "readable-window setup-resources=%lu\n",
               static_cast<unsigned long>(resource_result));
  std::fflush(stderr);
  if (resource_result == 0U) return 0;
  const auto session_result = hooks.initialize_session(state.main_window);
  std::fprintf(stderr, "readable-window initialize-session=%ld\n",
               static_cast<long>(session_result));
  std::fflush(stderr);
  if (session_result != 0) return 0;
  (void)hooks.set_timer(state.main_window, 999U, 500U, nullptr);
  return 1U;
}

}  // namespace caocao::native
