#include <caocao/native/koeicda_message_box.hpp>

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include <cstdint>

namespace caocao::native {
namespace {

std::uintptr_t cached_message_box = 0U;
std::uintptr_t cached_get_active_window = 0U;
std::uintptr_t cached_get_last_active_popup = 0U;
std::uintptr_t cached_get_process_window_station = 0U;
std::uintptr_t cached_get_user_object_information = 0U;

using NativeGetActiveWindow = std::uintptr_t(__stdcall*)() noexcept;
using NativeGetLastActivePopup =
    std::uintptr_t(__stdcall*)(std::uintptr_t) noexcept;
using NativeGetProcessWindowStation = std::uintptr_t(__stdcall*)() noexcept;
using NativeGetUserObjectInformation =
    int(__stdcall*)(std::uintptr_t, int, void*, std::uint32_t,
                    std::uint32_t*) noexcept;
using NativeMessageBox = std::int32_t(__stdcall*)(
    std::uintptr_t, const char*, const char*, std::uint32_t) noexcept;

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
  return reinterpret_cast<NativeGetActiveWindow>(function)();
}

std::uintptr_t __stdcall dispatch_get_last_active_popup(
    std::uintptr_t function, std::uintptr_t active_window) noexcept {
  return reinterpret_cast<NativeGetLastActivePopup>(function)(active_window);
}

std::uintptr_t __stdcall dispatch_get_process_window_station(
    std::uintptr_t function) noexcept {
  return reinterpret_cast<NativeGetProcessWindowStation>(function)();
}

int __stdcall dispatch_get_user_object_information(
    std::uintptr_t function, std::uintptr_t object, int information_class,
    void* information, std::uint32_t length,
    std::uint32_t* needed) noexcept {
  return reinterpret_cast<NativeGetUserObjectInformation>(function)(
      object, information_class, information, length, needed);
}

std::int32_t __stdcall dispatch_message_box(
    std::uintptr_t function, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept {
  return reinterpret_cast<NativeMessageBox>(function)(
      owner, text, caption, type);
}

const KoeicdaMessageBoxDependencies kDefaultDependencies = {
    &system_load_library,
    &system_get_proc_address,
    &dispatch_get_active_window,
    &dispatch_get_last_active_popup,
    &dispatch_get_process_window_station,
    &dispatch_get_user_object_information,
    &dispatch_message_box,
    &cached_message_box,
    &cached_get_active_window,
    &cached_get_last_active_popup,
    &cached_get_process_window_station,
    &cached_get_user_object_information,
};

KoeicdaMessageBoxDependencies dependencies = kDefaultDependencies;

struct UserObjectFlags {
  std::int32_t inherit;
  std::int32_t reserved;
  std::uint32_t flags;
};

static_assert(sizeof(UserObjectFlags) == 0x0C);

}  // namespace

KoeicdaMessageBoxDependencies& koeicda_message_box_dependencies() noexcept {
  return dependencies;
}

void reset_koeicda_message_box_dependencies() noexcept {
  cached_message_box = 0U;
  cached_get_active_window = 0U;
  cached_get_last_active_popup = 0U;
  cached_get_process_window_station = 0U;
  cached_get_user_object_information = 0U;
  dependencies = kDefaultDependencies;
}

std::int32_t __cdecl show_koeicda_crt_message_box(
    const char* text, const char* caption, std::uint32_t type,
    std::uint32_t heap_type, std::uint32_t version) noexcept {
  auto& hooks = dependencies;
  std::uintptr_t owner = 0U;

  if (*hooks.cached_message_box == 0U) {
    const auto module = hooks.load_library("user32.dll");
    if (module == 0U) return 0;

    *hooks.cached_message_box =
        hooks.get_proc_address(module, "MessageBoxA");
    if (*hooks.cached_message_box == 0U) return 0;

    *hooks.cached_get_active_window =
        hooks.get_proc_address(module, "GetActiveWindow");
    *hooks.cached_get_last_active_popup =
        hooks.get_proc_address(module, "GetLastActivePopup");
    if (heap_type == 2U) {
      *hooks.cached_get_user_object_information =
          hooks.get_proc_address(module, "GetUserObjectInformationA");
      if (*hooks.cached_get_user_object_information != 0U) {
        *hooks.cached_get_process_window_station =
            hooks.get_proc_address(module, "GetProcessWindowStation");
      }
    }
  }

  bool use_owner = true;
  if (*hooks.cached_get_process_window_station != 0U) {
    const auto station = hooks.get_process_window_station(
        *hooks.cached_get_process_window_station);
    UserObjectFlags flags{0, 0, 0};
    std::uint32_t needed = 0U;
    use_owner = station != 0U &&
        hooks.get_user_object_information(
            *hooks.cached_get_user_object_information, station, 1,
            &flags, sizeof(flags), &needed) != 0 &&
        (flags.flags & 1U) != 0U;
  }

  if (use_owner) {
    if (*hooks.cached_get_active_window != 0U) {
      owner = hooks.get_active_window(*hooks.cached_get_active_window);
      if (owner != 0U && *hooks.cached_get_last_active_popup != 0U) {
        owner = hooks.get_last_active_popup(
            *hooks.cached_get_last_active_popup, owner);
      }
    }
  } else {
    const std::uint32_t flag = version < 4U ? 0x00040000U : 0x00200000U;
    type |= flag;
  }

  return hooks.message_box(
      *hooks.cached_message_box, owner, text, caption, type);
}

}  // namespace caocao::native
