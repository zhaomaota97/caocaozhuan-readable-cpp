#pragma once

#include <cstdint>

namespace caocao::native {

using WindowControlEndDialogEntry = std::intptr_t(__stdcall*)(
    void* window, std::intptr_t result) noexcept;

struct WindowControlDependencies {
  WindowControlEndDialogEntry end_dialog;
};

WindowControlDependencies& window_control_dependencies() noexcept;
void reset_window_control_dependencies() noexcept;

// Native function 0x0041B8AF. Query WM_QUERYENDSESSION and return true only
// when SendMessageA returns exactly one.
bool __cdecl query_window_session_end_41b8af(void* window) noexcept;

// Native function 0x0041B8CF. Send WM_ENDSESSION with a normalized 0/1 wparam.
void __cdecl set_window_session_end_41b8cf(
    void* window, std::int32_t ending) noexcept;

// Native function 0x0041C290. Destroy the embedded vtable object at +0x0C.
void __fastcall destroy_window_control_subobject_41c290(
    void* object) noexcept;

// Native function 0x0041C3C0. Send message 0x1004 to the window at +0x10 and
// return the SendMessageA result through EAX.
std::intptr_t __fastcall notify_window_control_1004_41c3c0(
    void* object) noexcept;

// Native function 0x0041C430. Send message 0x101D and the unmodified wparam to
// the window at +0x10.
void __fastcall notify_window_control_101d_41c430(
    void* object, void* unused_edx, std::uintptr_t wparam) noexcept;

// Native function 0x0041C4B0. End the dialog at +0x04 with result -1.
void __fastcall close_window_control_dialog_41c4b0(void* object) noexcept;

}  // namespace caocao::native
