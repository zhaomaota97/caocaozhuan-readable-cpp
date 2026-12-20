#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogIsWindowEntry = std::int32_t (__stdcall*)(void*) noexcept;
using ActionDialogCreateEntry = std::intptr_t (__stdcall*)(
    void* instance, const char* template_name, void* parent,
    void* dialog_procedure, std::intptr_t parameter) noexcept;
using ActionDialogShowWindowEntry = std::int32_t (__stdcall*)(
    void* window, std::int32_t command) noexcept;
using ActionDialogNoArgEntry = void (__cdecl*)() noexcept;

struct ActionDialogLifecycleDependencies {
  ActionDialogIsWindowEntry is_window;
  ActionDialogCreateEntry create_dialog;
  ActionDialogShowWindowEntry show_window;
  ActionDialogNoArgEntry prepare_dialog_4607ff;
  ActionDialogNoArgEntry close_session_47645e;
  ActionDialogNoArgEntry reset_game_status_426c32;
};

ActionDialogLifecycleDependencies& action_dialog_lifecycle_dependencies() noexcept;
void reset_action_dialog_lifecycle_dependencies() noexcept;

// Native function 0x00479B59. Reset the selected action-list slot, reuse the
// secondary dialog when IsWindow succeeds, or create resource 0xA6, then hide
// the dialog and report one. A failed creation leaves the null handle and
// returns zero without calling ShowWindow.
std::uint32_t __cdecl open_action_dialog_479b59() noexcept;

// Native function 0x00479BBD. Prepare the secondary dialog only after the open
// path returns nonzero, preserving the native boolean result.
bool __cdecl initialize_action_dialog_479bbd() noexcept;

// Native function 0x00479BD9. Hide the secondary action dialog, then run the
// fixed session-close sequence through 0x0047645E.
void __cdecl close_action_dialog_479bd9() noexcept;

// Native function 0x00479BF1. Hide the popup, auxiliary and secondary windows
// in order, set the three menu reset dwords at 0x0048BAE0..E8 to 0xFFFF, and
// reset universal game-status state.
void __cdecl hide_action_dialog_479bf1() noexcept;

}  // namespace caocao::native
