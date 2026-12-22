#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusDispatchSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using ActionStatusDispatchModeEntry = bool (__cdecl*)() noexcept;
using ActionStatusDispatchCopyEntry = std::uint8_t* (*)(
    std::uint8_t* output, const std::uint8_t* source) noexcept;
using ActionStatusDispatchDisplayEntry = void (__cdecl*)(
    const std::uint16_t* text, std::uint32_t first,
    std::uint32_t second) noexcept;

struct ActionStatusDispatchDependencies {
  ActionStatusDispatchSelectorEntry read_selector;
  ActionStatusDispatchModeEntry mode_is_three;
  ActionStatusDispatchCopyEntry copy_text;
  ActionStatusDispatchDisplayEntry display_status_text;
};

ActionStatusDispatchDependencies&
action_status_dispatch_dependencies() noexcept;
void reset_action_status_dispatch_dependencies() noexcept;

// Read two selector-2 words and one selector-5
// text pointer, returning five for either low-word 0x8000 sentinel or the
// 0x80000000 source sentinel. Outside mode three, or for a second word of
// 0xFFFF, return one without touching text. Otherwise copy through 0x004179A5
// into a 0x404-byte buffer and dispatch it with both low words through the
// recovered low-word status-text dispatcher. Return one.
std::uint32_t __cdecl dispatch_action_status_text(
    void* command_stream) noexcept;

}  // namespace caocao::native
