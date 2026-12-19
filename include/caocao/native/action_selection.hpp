#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSelectionObjectByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionSelectionDependencies {
  ActionSelectionObjectByteEntry initial_branch_flag;
};

ActionSelectionDependencies& action_selection_dependencies() noexcept;
void reset_action_selection_dependencies() noexcept;

std::uint8_t __cdecl action_initial_branch_439522(
    std::uint8_t action) noexcept;

}  // namespace caocao::native
