#include <caocao/native/dialog_window_activation.hpp>

#include <caocao/native/list_control_runtime.hpp>
#include <caocao/native/native_object_lifecycle.hpp>
#include <caocao/native/wrapper_helpers.hpp>

#include <cstddef>
#include <cstdint>
#include <cstring>

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace caocao::native {
namespace {

constexpr std::size_t kDialogWindowOffset = 0x04U;
constexpr std::size_t kWindowEnabledOffset = 0x14U;

int __stdcall system_is_window_enabled(void* window) noexcept {
  return ::IsWindowEnabled(static_cast<HWND>(window));
}

int __stdcall system_enable_window(void* window, int enable) noexcept {
  return ::EnableWindow(static_cast<HWND>(window), enable == 0 ? FALSE : TRUE);
}

void __fastcall default_attach_window(
    void* receiver, void* unused_edx, void* window) noexcept {
  install_window_tracker_46280a(
      receiver, unused_edx,
      static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(window)));
}

int __stdcall system_is_window(void* window) noexcept {
  return ::IsWindow(static_cast<HWND>(window));
}

std::uint32_t default_lookup_tracker(std::uint32_t key) noexcept {
  return list_control_lookup_46d1d5(key);
}

constexpr DialogWindowActivationDependencies kDefaultDependencies = {
    &system_is_window_enabled,
    &system_enable_window,
    &default_attach_window,
    &system_is_window,
    &default_lookup_tracker,
};

DialogWindowActivationDependencies dependencies = kDefaultDependencies;

void store_u32(void* object, std::size_t offset, std::uint32_t value) noexcept {
  std::memcpy(static_cast<std::uint8_t*>(object) + offset, &value,
              sizeof(value));
}

}  // namespace

DialogWindowActivationDependencies&
dialog_window_activation_dependencies() noexcept {
  return dependencies;
}

void reset_dialog_window_activation_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

void __fastcall prepare_embedded_window_46e70c(
    void* receiver, void* unused_edx, void* window) noexcept {
  (void)unused_edx;
  auto& hooks = dependencies;
  if (hooks.is_window_enabled(window) == 0) {
    (void)hooks.enable_window(window, 1);
    store_u32(receiver, kWindowEnabledOffset, 1U);
  }
  hooks.attach_window(receiver, nullptr, window);
}

std::uint32_t __cdecl probe_tracked_window_46e9f9(void* window) noexcept {
  auto& hooks = dependencies;
  if (hooks.is_window(window) == 0) return 0U;
  const auto tracked = hooks.lookup_tracker(static_cast<std::uint32_t>(
      reinterpret_cast<std::uintptr_t>(window)));
  if (tracked == 0U) return 0U;
  auto* const object = reinterpret_cast<void*>(
      static_cast<std::uintptr_t>(tracked));
  return dispatch_vtable_u32_noargs_return_at(object, 0x24U) == 1U
             ? 1U
             : 0U;
}

}  // namespace caocao::native
