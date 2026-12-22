#pragma once

#include <cstdint>

namespace caocao::native {

using DialogConfigurationSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using DialogConfigurationModeEntry = bool (__cdecl*)() noexcept;
using DialogConfigurationDispatchEntry = void (__fastcall*)(
    void* state, void* unused_edx) noexcept;

struct DialogConfigurationValueDependencies {
  DialogConfigurationSelectorEntry read_selector;
  DialogConfigurationModeEntry mode_is_three;
  DialogConfigurationDispatchEntry dispatch_configuration;
};

DialogConfigurationValueDependencies&
dialog_configuration_value_dependencies() noexcept;
void reset_dialog_configuration_value_dependencies() noexcept;

// Native function 0x00417068. Read selector 0x34 and selector 4. Reject the
// selector-0x34 low-word sentinel and selector-4 dword sentinel with five.
// Outside mode three, for selector 0xFFFF or 2, return zero. For selector zero,
// require the byte value to exceed fixed byte 0x004B3D0A + 1 before storing it
// at 0x004B3D0B; for selector one, add it to 0x004B3D0B with byte wrap. Every
// other valid selector bypasses the store but still dispatches fixed state
// 0x004B3D08 through 0x00449ECA and returns one.
std::uint32_t __cdecl update_dialog_configuration_value(
    void* command_stream) noexcept;

}  // namespace caocao::native
