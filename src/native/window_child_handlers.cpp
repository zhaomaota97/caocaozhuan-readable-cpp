#include <caocao/native/window_child_handlers.hpp>

#include <caocao/native/window_paint_forwarders.hpp>

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

void* load_pointer(const void* object, std::size_t offset) noexcept {
  void* value = nullptr;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

void store_pointer(void* object, std::size_t offset, void* value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

std::intptr_t __stdcall default_call_window_proc(
    void* previous_procedure, void* window, std::uint32_t message,
    std::uintptr_t wparam, std::intptr_t lparam) noexcept {
  return ::CallWindowProcA(static_cast<WNDPROC>(previous_procedure),
                           static_cast<HWND>(window), message, wparam, lparam);
}

void __cdecl default_paint_child(
    void* device_context, void* window, const void*,
    std::uint32_t, const void*) noexcept {
  draw_window_background_default(device_context, window, nullptr, 1, nullptr);
}

std::int32_t __stdcall default_show_window(
    void* window, std::int32_t command) noexcept {
  return ::ShowWindow(static_cast<HWND>(window), command);
}

void* __stdcall default_set_parent(void* child, void* parent) noexcept {
  return ::SetParent(static_cast<HWND>(child), static_cast<HWND>(parent));
}

std::uint32_t __fastcall default_virtual_dispatch(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  std::uintptr_t table = 0;
  std::memcpy(&table, object, sizeof(table));
  std::uintptr_t method = 0;
  std::memcpy(&method, reinterpret_cast<const void*>(table + 0x04U),
              sizeof(method));
  using Entry = std::uint32_t (__fastcall*)(
      void*, void*, std::uint32_t, std::uintptr_t, std::intptr_t);
  const auto entry = reinterpret_cast<Entry>(method);
  return entry(object, nullptr, message, wparam, lparam);
}

constexpr WindowChildHandlerDependencies kDefaultDependencies = {
    &default_call_window_proc,
    &default_paint_child,
    &default_show_window,
    &default_set_parent,
    &default_virtual_dispatch,
};

WindowChildHandlerDependencies dependencies = kDefaultDependencies;

}  // namespace

WindowChildHandlerDependencies&
window_child_handler_dependencies() noexcept {
  return dependencies;
}

void reset_window_child_handler_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::intptr_t __fastcall forward_child_window_message(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  auto& hooks = window_child_handler_dependencies();
  return hooks.call_window_proc(load_pointer(object, 0x04U),
                                load_pointer(object, 0x08U), message, wparam,
                                lparam);
}

void __fastcall paint_attached_child_window(
    void* object, void*, void* device_context) noexcept {
  auto& hooks = window_child_handler_dependencies();
  hooks.paint_child(device_context, load_pointer(object, 0x08U), nullptr, 1U,
                    nullptr);
}

void __fastcall detach_child_window(void* object, void*) noexcept {
  auto& hooks = window_child_handler_dependencies();
  void* const child = load_pointer(object, 0x0cU);
  (void)hooks.show_window(child, 0);
  (void)hooks.set_parent(child, nullptr);
  store_pointer(object, 0x0cU, nullptr);
}

std::uint32_t __fastcall handle_child_window_message(
    void* object, void*, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  if (message == 2U) detach_child_window(object, nullptr);
  auto& hooks = window_child_handler_dependencies();
  return hooks.dispatch_virtual(object, nullptr, message, wparam, lparam);
}

}  // namespace caocao::native
