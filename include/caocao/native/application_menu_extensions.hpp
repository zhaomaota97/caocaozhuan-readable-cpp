#pragma once

#include <cstdint>

namespace caocao::native {

constexpr std::uint32_t kGameSpeedHalfCommand = 0xc100U;
constexpr std::uint32_t kGameSpeedNormalCommand = 0xc101U;
constexpr std::uint32_t kGameSpeedDoubleCommand = 0xc102U;
constexpr std::uint32_t kGameSpeedTripleCommand = 0xc103U;
constexpr std::uint32_t kGameSpeedQuintupleCommand = 0xc104U;
constexpr std::uint32_t kUnitClassEditorCommand = 0xc200U;

// Readable-host menu extensions are disabled by default so differential
// probes continue to observe the shipped menu exactly. The production host
// enables them before startup creates the native main window.
void set_application_menu_extensions_enabled(bool enabled) noexcept;
bool application_menu_extensions_enabled() noexcept;

// Append the readable-host additions to the loaded APPMENU. The original
// function submenu remains first, and the extension is a nested radio menu.
void append_application_menu_extensions(void* menu) noexcept;
void update_application_menu_extension_checks(void* menu) noexcept;

// Handle one extension command received through WM_COMMAND. Returns false for
// every native command so the recovered dispatcher keeps ownership.
bool dispatch_application_menu_extension(
    void* game_window, std::uint32_t command) noexcept;

}  // namespace caocao::native
