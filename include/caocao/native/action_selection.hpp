#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSelectionObjectByteEntry = std::uint8_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;
using ActionSelectionObjectWordEntry = std::uint32_t(__fastcall*)(
    const void* object, void* unused_edx) noexcept;

struct ActionSelectionDependencies {
  ActionSelectionObjectByteEntry initial_branch_flag;
  ActionSelectionObjectWordEntry projected_field;
  ActionSelectionObjectByteEntry action_class_byte;
  ActionSelectionObjectWordEntry class_from_state;
};

ActionSelectionDependencies& action_selection_dependencies() noexcept;
void reset_action_selection_dependencies() noexcept;

std::uint8_t __cdecl action_initial_branch_439522(
    std::uint8_t action) noexcept;
std::uint8_t __fastcall action_is_affordable_43a1f4(
    const std::uint32_t* unit_record, void* unused_edx) noexcept;

}  // namespace caocao::native
