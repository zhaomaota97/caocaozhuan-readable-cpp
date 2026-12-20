#include <caocao/native/window_control_helpers.hpp>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/window_state.hpp>

#include <cstdint>
#include <cstring>

namespace caocao::native {
namespace {

std::intptr_t __stdcall system_end_dialog(
    void* window, std::intptr_t result) noexcept {
  return ::EndDialog(static_cast<HWND>(window), result);
}

constexpr WindowControlDependencies kDefaultDependencies = {
    &system_end_dialog,
};

WindowControlDependencies dependencies = kDefaultDependencies;

std::uintptr_t load_pointer(const void* object, std::size_t offset) noexcept {
  std::uintptr_t value = 0;
  std::memcpy(&value, static_cast<const std::uint8_t*>(object) + offset,
              sizeof(value));
  return value;
}

std::intptr_t send_control_message(
    void* window, std::uint32_t message, std::uintptr_t wparam,
    std::intptr_t lparam) noexcept {
  return get_send_message_entry()(window, message, wparam, lparam);
}

}  // namespace

WindowControlDependencies& window_control_dependencies() noexcept {
  return dependencies;
}

void reset_window_control_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

bool __cdecl query_window_session_end_41b8af(void* window) noexcept {
  return get_send_message_entry()(window, 0x00f0U, 0U, 0) == 1;
}

void __cdecl set_window_session_end_41b8cf(
    void* window, std::int32_t ending) noexcept {
  send_control_message(window, 0x00f1U, ending != 0 ? 1U : 0U, 0);
}

void __fastcall destroy_window_control_subobject_41c290(
    void* object) noexcept {
  native_object_lifecycle_dependencies().destroy_vtable_object_475830(
      static_cast<std::uint8_t*>(object) + 0x0cU);
}

std::intptr_t __fastcall notify_window_control_1004_41c3c0(
    void* object) noexcept {
  return send_control_message(
      reinterpret_cast<void*>(load_pointer(object, 0x10U)),
      0x1004U, 0U, 0);
}

void __fastcall notify_window_control_101d_41c430(
    void* object, void*, std::uintptr_t wparam) noexcept {
  send_control_message(
      reinterpret_cast<void*>(load_pointer(object, 0x10U)),
      0x101dU, wparam, 0);
}

void __fastcall close_window_control_dialog_41c4b0(void* object) noexcept {
  (void)dependencies.end_dialog(
      reinterpret_cast<void*>(load_pointer(object, 0x04U)), -1);
}

}  // namespace caocao::native
