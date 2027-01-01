#include <caocao/native/owner_message_box.hpp>

#include <caocao/native/native_object_lifecycle.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

using NativeGetActiveWindow = std::uintptr_t (__stdcall*)() noexcept;
using NativeGetLastActivePopup =
    std::uintptr_t (__stdcall*)(std::uintptr_t) noexcept;
using NativeMessageBox = std::int32_t (__stdcall*)(
    std::uintptr_t, const char*, const char*, std::uint32_t) noexcept;

std::uintptr_t cached_message_box = 0U;
std::uintptr_t cached_get_active_window = 0U;
std::uintptr_t cached_get_last_active_popup = 0U;

constexpr std::uintptr_t kNativeCachedMessageBox = 0x004BD024U;
constexpr std::uintptr_t kNativeCachedGetActiveWindow = 0x004BD028U;
constexpr std::uintptr_t kNativeCachedGetLastActivePopup = 0x004BD02CU;

std::uintptr_t* resolve_cache(
    std::uintptr_t* configured, std::uintptr_t* fallback,
    std::uintptr_t native_address) noexcept {
  if (configured == fallback && native_image_is_mapped()) {
    return reinterpret_cast<std::uintptr_t*>(native_address);
  }
  return configured;
}

std::uintptr_t __stdcall system_load_library(const char* path) noexcept {
  return reinterpret_cast<std::uintptr_t>(::LoadLibraryA(path));
}

std::uintptr_t __stdcall system_get_proc_address(
    std::uintptr_t module, const char* name) noexcept {
  return reinterpret_cast<std::uintptr_t>(::GetProcAddress(
      reinterpret_cast<HMODULE>(module), name));
}

std::uintptr_t __stdcall dispatch_get_active_window(
    std::uintptr_t function) noexcept {
  const auto call = reinterpret_cast<NativeGetActiveWindow>(function);
  return call();
}

std::uintptr_t __stdcall dispatch_get_last_active_popup(
    std::uintptr_t function, std::uintptr_t active_window) noexcept {
  const auto call = reinterpret_cast<NativeGetLastActivePopup>(function);
  return call(active_window);
}

std::int32_t __stdcall dispatch_message_box(
    std::uintptr_t function, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  const auto call = reinterpret_cast<NativeMessageBox>(function);
  return call(owner, text, caption, type);
}

constexpr OwnerMessageBoxDependencies kDefaultDependencies = {
    &system_load_library,
    &system_get_proc_address,
    &dispatch_get_active_window,
    &dispatch_get_last_active_popup,
    &dispatch_message_box,
    &cached_message_box,
    &cached_get_active_window,
    &cached_get_last_active_popup,
};

OwnerMessageBoxDependencies dependencies = kDefaultDependencies;

}  // namespace

OwnerMessageBoxDependencies& owner_message_box_dependencies() noexcept {
  return dependencies;
}

void reset_owner_message_box_dependencies() noexcept {
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl show_owner_relative_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept {
  auto& hooks = owner_message_box_dependencies();
  auto* const cached_box = resolve_cache(
      hooks.cached_message_box, &cached_message_box,
      kNativeCachedMessageBox);
  auto* const cached_active = resolve_cache(
      hooks.cached_get_active_window, &cached_get_active_window,
      kNativeCachedGetActiveWindow);
  auto* const cached_popup = resolve_cache(
      hooks.cached_get_last_active_popup, &cached_get_last_active_popup,
      kNativeCachedGetLastActivePopup);
  std::uintptr_t owner = 0U;

  if (*cached_box == 0U) {
    const auto module = hooks.load_library("user32.dll");
    if (module == 0U) return 0;

    *cached_box = hooks.get_proc_address(module, "MessageBoxA");
    if (*cached_box == 0U) return 0;

    *cached_active =
        hooks.get_proc_address(module, "GetActiveWindow");
    *cached_popup =
        hooks.get_proc_address(module, "GetLastActivePopup");
  }

  if (*cached_active != 0U) {
    owner = hooks.get_active_window(*cached_active);
  }
  if (owner != 0U && *cached_popup != 0U) {
    owner = hooks.get_last_active_popup(
        *cached_popup, owner);
  }

  return hooks.message_box(
      *cached_box, owner, text, caption, type);
}

}  // namespace caocao::native
