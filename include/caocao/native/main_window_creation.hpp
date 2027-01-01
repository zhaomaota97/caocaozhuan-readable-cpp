#pragma once

#include <cstdint>

namespace caocao::native {

using ApplicationWindowProcedure = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;

struct ApplicationWindowClass {
  std::uint32_t style;
  ApplicationWindowProcedure window_procedure;
  std::int32_t class_extra_bytes;
  std::int32_t window_extra_bytes;
  void* instance;
  void* icon;
  void* cursor;
  void* background_brush;
  const char* menu_name;
  const char* class_name;
};

struct ApplicationWindowRectangle {
  std::int32_t left;
  std::int32_t top;
  std::int32_t right;
  std::int32_t bottom;
};

struct ApplicationWindowState {
  void* application_instance;
  void* main_window;
  std::int32_t maximum_width;
  std::int32_t maximum_height;
};

using ApplicationFindWindowEntry = void*(__stdcall*)(
    const char* class_name, const char* window_name) noexcept;
using ApplicationWindowQueryEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ApplicationLastPopupEntry = void*(__stdcall*)(void*) noexcept;
using ApplicationBringWindowEntry = std::int32_t(__stdcall*)(void*) noexcept;
using ApplicationSendMessageEntry = std::intptr_t(__stdcall*)(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept;
using ApplicationDeviceContextEntry = void*(__stdcall*)(void*) noexcept;
using ApplicationDeviceCapsEntry = std::int32_t(__stdcall*)(void*, int) noexcept;
using ApplicationReleaseDeviceContextEntry = std::int32_t(__stdcall*)(
    void*, void*) noexcept;
using ApplicationErrorMessageEntry = void(__cdecl*)(const char*) noexcept;
using ApplicationLoadIconEntry = void*(__stdcall*)(void*, const char*) noexcept;
using ApplicationRegisterClassEntry = std::uint16_t(__stdcall*)(
    const ApplicationWindowClass*) noexcept;
using ApplicationQueryWorkAreaEntry = void(__cdecl*)(
    std::int32_t&, std::int32_t&) noexcept;
using ApplicationConstrainLayoutEntry = void(__cdecl*)(
    std::int32_t, std::int32_t) noexcept;
using ApplicationCreateWindowEntry = void*(__stdcall*)(
    std::uint32_t extended_style, const char* class_name,
    const char* window_name, std::uint32_t style, std::int32_t x,
    std::int32_t y, std::int32_t width, std::int32_t height,
    void* parent, void* menu, void* instance, void* parameter) noexcept;
using ApplicationSystemParametersEntry = std::int32_t(__stdcall*)(
    std::uint32_t action, std::uint32_t parameter,
    ApplicationWindowRectangle* output, std::uint32_t win_ini) noexcept;
using ApplicationRegisterSurfaceEntry = std::uint32_t(__cdecl*)(
    void*, std::int32_t, std::int32_t, std::uint32_t) noexcept;
using ApplicationLayoutOriginEntry = void(__cdecl*)(
    std::int32_t, std::int32_t) noexcept;
using ApplicationSelectSurfaceEntry = void(__cdecl*)(
    std::int32_t) noexcept;
using ApplicationResizeWindowEntry = void(__cdecl*)(
    std::int32_t, std::int32_t, std::uint32_t) noexcept;
using ApplicationLoadCursorsEntry = std::uint32_t(__fastcall*)(
    void*, void*) noexcept;
using ApplicationResourceSetupEntry = std::uint32_t(__cdecl*)(void*) noexcept;
using ApplicationInitializeSessionEntry = std::int32_t(__cdecl*)(void*) noexcept;
using ApplicationSetTimerEntry = std::uintptr_t(__stdcall*)(
    void*, std::uintptr_t, std::uint32_t, void*) noexcept;

struct MainWindowCreationDependencies {
  ApplicationFindWindowEntry find_window;
  ApplicationWindowQueryEntry is_iconic;
  ApplicationSendMessageEntry send_message;
  ApplicationLastPopupEntry get_last_active_popup;
  ApplicationBringWindowEntry bring_window_to_top;
  ApplicationDeviceContextEntry get_device_context;
  ApplicationDeviceCapsEntry get_device_caps;
  ApplicationReleaseDeviceContextEntry release_device_context;
  ApplicationErrorMessageEntry show_error;
  ApplicationLoadIconEntry load_icon;
  ApplicationRegisterClassEntry register_class;
  ApplicationWindowProcedure window_procedure;
  ApplicationQueryWorkAreaEntry query_work_area;
  ApplicationConstrainLayoutEntry constrain_layout;
  ApplicationCreateWindowEntry create_window;
  ApplicationSystemParametersEntry system_parameters;
  ApplicationRegisterSurfaceEntry register_surface;
  ApplicationLayoutOriginEntry set_layout_origin;
  ApplicationSelectSurfaceEntry select_surface;
  ApplicationResizeWindowEntry resize_window;
  ApplicationLoadCursorsEntry load_cursors;
  ApplicationResourceSetupEntry setup_resources;
  ApplicationInitializeSessionEntry initialize_session;
  ApplicationSetTimerEntry set_timer;
};

MainWindowCreationDependencies& main_window_creation_dependencies() noexcept;
void reset_main_window_creation_dependencies() noexcept;
ApplicationWindowState& application_window_state() noexcept;
void reset_application_window_state() noexcept;
void*& application_window_instance() noexcept;
void*& application_main_window() noexcept;
std::int32_t application_maximum_width() noexcept;
std::int32_t application_maximum_height() noexcept;

// Resolve and activate an existing fixed-class window, or create the original
// 640x480-capable game window. The function reads two stdcall arguments and
// returns one only after all cursor, resource and session initialization has
// completed and the fixed 999/500 timer is installed.
std::uint32_t __stdcall create_main_window(
    void* instance, std::uint32_t register_class) noexcept;

}  // namespace caocao::native
