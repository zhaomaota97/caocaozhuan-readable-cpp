#pragma once

#include <cstdint>

namespace caocao::native {

using StartupActionSelectorEntry = std::uint32_t(__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using StartupActionCopyEntry = std::uint8_t*(*)(
    const void* unused_object, std::uint8_t* output,
    const std::uint8_t* source) noexcept;
using StartupActionSubtractEntry = std::uint8_t(__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;
using StartupActionStoreEntry = void(__fastcall*)(
    void* record, void* unused_edx, std::uint32_t value) noexcept;
using StartupActionSplashEntry = void(__cdecl*)(
    std::uint32_t selector, const char* text) noexcept;

struct StartupActionDependencies {
  StartupActionSelectorEntry select_value;
  StartupActionCopyEntry copy_text;
  StartupActionSubtractEntry subtract_byte;
  StartupActionStoreEntry store_configuration_byte;
  StartupActionSplashEntry show_splash;
};

StartupActionDependencies& startup_action_dependencies() noexcept;
void reset_startup_action_dependencies() noexcept;

// Native function 0x00413B3D. Parse selector 4, copy selector-5 text, derive
// the zero-saturating side minus one, store it at fixed state byte 0x06 and
// show the selected startup splash with the copied text.
std::uint32_t __cdecl show_selected_startup_action_text(
    void* command_stream) noexcept;

}  // namespace caocao::native
