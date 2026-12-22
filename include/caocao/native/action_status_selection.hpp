#pragma once

#include <cstdint>

namespace caocao::native {

using ActionStatusSelectionSelectorEntry = std::uint32_t (__fastcall*)(
    void* command_stream, void* unused_edx, std::uint32_t selector) noexcept;
using ActionStatusSelectionSetModeEntry = void (__cdecl*)(
    std::uint32_t first, std::uint32_t second) noexcept;

struct ActionStatusSelectionDependencies {
  ActionStatusSelectionSelectorEntry read_selector;
  ActionStatusSelectionSetModeEntry set_startup_mode;
};

ActionStatusSelectionDependencies&
action_status_selection_dependencies() noexcept;
void reset_action_status_selection_dependencies() noexcept;

// Native function 0x00413D13. Read selectors 0x2D, 0x0C, 0x1A, 0x1C and
// 0x15, rejecting any low-word 0x8000 with five. For selector-0x2D low words
// zero through three, apply the matching byte selector through 0x0040BBD0;
// selectors zero through two replace a 0xFFFF source with zero, while case
// three stores its byte at 0x004B3D08. Every surviving path sets transition
// bit two and returns two.
std::uint32_t __cdecl update_action_status_selection(
    void* command_stream) noexcept;

}  // namespace caocao::native
