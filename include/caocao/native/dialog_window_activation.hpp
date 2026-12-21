#pragma once

#include <cstdint>

namespace caocao::native {

using DialogWindowIsEnabledEntry = int (__stdcall*)(void* window) noexcept;
using DialogWindowEnableEntry = int (__stdcall*)(
    void* window, int enable) noexcept;
using DialogWindowAttachEntry = void (__fastcall*)(
    void* receiver, void* unused_edx, void* window) noexcept;
using DialogWindowIsWindowEntry = int (__stdcall*)(void* window) noexcept;
using DialogWindowLookupEntry = std::uint32_t (*)(
    std::uint32_t key) noexcept;

struct DialogWindowActivationDependencies {
  DialogWindowIsEnabledEntry is_window_enabled;
  DialogWindowEnableEntry enable_window;
  DialogWindowAttachEntry attach_window;
  DialogWindowIsWindowEntry is_window;
  DialogWindowLookupEntry lookup_tracker;
};

DialogWindowActivationDependencies&
dialog_window_activation_dependencies() noexcept;
void reset_dialog_window_activation_dependencies() noexcept;

// Native function 0x0046E70C. If the supplied window is disabled, enable it
// and store one at receiver +0x14. Then attach the window through 0x0046280A.
void __fastcall prepare_embedded_window_46e70c(
    void* receiver, void* unused_edx, void* window) noexcept;

// Native function 0x0046E9F9. Return one only when the window exists, its
// tracker lookup succeeds and virtual slot +0x24 returns exactly one.
std::uint32_t __cdecl probe_tracked_window_46e9f9(void* window) noexcept;

}  // namespace caocao::native
