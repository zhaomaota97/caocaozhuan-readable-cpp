#pragma once

#include <cstdint>

namespace caocao::native {

using ActionModeResetEntry = std::uint32_t*(__fastcall*)(
    void* object, void* unused_edx) noexcept;
using ActionModeTitleEntry = std::uint32_t(__cdecl*)(
    std::uint32_t mode, const std::uint32_t* arguments) noexcept;

struct ActionModeChoiceDependencies {
  ActionModeResetEntry reset_selected_record;
  ActionModeTitleEntry run_title_action;
};

ActionModeChoiceDependencies& action_mode_choice_dependencies() noexcept;
void reset_action_mode_choice_dependencies() noexcept;

// Native function 0x0043FBD0. Store byte modes zero through three at object
// offset five. Higher modes reset the selected action record through
// 0x004430E0 and invoke title action mode zero through 0x0042F699.
void __fastcall choose_action_mode_43fbd0(
    void* object, void* unused_edx, std::uint32_t mode) noexcept;

}  // namespace caocao::native
