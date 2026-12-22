#pragma once

#include <cstdint>

namespace caocao::native {

using StatusUiReadEntry = std::uint32_t (__fastcall*)(const void* object, void*);
using StatusUiBorderEntry = void (__cdecl*)(std::uint32_t enabled,
                                            std::uint32_t unused);
using StatusUiMenuEntry = void (__cdecl*)(std::uint32_t value);
using StatusUiStoreEntry = void (__fastcall*)(void* object, void*,
                                              std::uint32_t value);

struct StatusUiToggleDependencies {
  StatusUiReadEntry read_toggle_status_ui;
  StatusUiBorderEntry set_border;
  StatusUiMenuEntry set_menu;
  StatusUiStoreEntry store_toggle_status_ui;
};

StatusUiToggleDependencies& status_ui_toggle_dependencies() noexcept;
void reset_status_ui_toggle_dependencies() noexcept;

// Native function 0x00449DE6. Propagate the status configuration value to the
// window border, command menu and fixed +0x04 state, or clear all three when
// the caller's enable flag is zero. The nonzero path performs three fresh
// reads in native order.
void __cdecl toggle_status_ui(std::uint32_t enabled) noexcept;

}  // namespace caocao::native
