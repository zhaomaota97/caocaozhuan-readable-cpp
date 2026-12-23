#pragma once

#include <cstdint>

namespace caocao::native {

using OwnerMessageLoadLibraryEntry =
    std::uintptr_t (__stdcall*)(const char*) noexcept;
using OwnerMessageGetProcAddressEntry = std::uintptr_t (__stdcall*)(
    std::uintptr_t module, const char* name) noexcept;
using OwnerMessageGetActiveEntry =
    std::uintptr_t (__stdcall*)(std::uintptr_t function) noexcept;
using OwnerMessageGetPopupEntry = std::uintptr_t (__stdcall*)(
    std::uintptr_t function, std::uintptr_t active_window) noexcept;
using OwnerMessageBoxEntry = std::int32_t (__stdcall*)(
    std::uintptr_t function, std::uintptr_t owner, const char* text,
    const char* caption, std::uint32_t type) noexcept;

struct OwnerMessageBoxDependencies {
  OwnerMessageLoadLibraryEntry load_library;
  OwnerMessageGetProcAddressEntry get_proc_address;
  OwnerMessageGetActiveEntry get_active_window;
  OwnerMessageGetPopupEntry get_last_active_popup;
  OwnerMessageBoxEntry message_box;
  std::uintptr_t* cached_message_box;
  std::uintptr_t* cached_get_active_window;
  std::uintptr_t* cached_get_last_active_popup;
};

OwnerMessageBoxDependencies& owner_message_box_dependencies() noexcept;
void reset_owner_message_box_dependencies() noexcept;

// Show a MessageBoxA using the active window, refined to its last active
// popup when available. The three user32 procedures are resolved lazily and
// cached independently. A failed library load or missing MessageBoxA returns
// zero without querying the owner procedures; missing owner procedures are
// skipped. The active-window result and popup result are forwarded exactly as
// native 32-bit window handles, and the MessageBox result is returned intact.
std::int32_t __cdecl show_owner_relative_message_box(
    const char* text, const char* caption, std::uint32_t type) noexcept;

}  // namespace caocao::native
