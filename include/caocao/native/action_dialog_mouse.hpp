#pragma once

#include <caocao/native/action_dialog_hit_test.hpp>

#include <cstdint>

namespace caocao::native {

using ActionDialogMouseOwnerEntry = void*(__cdecl*)(std::int32_t window) noexcept;
using ActionDialogMouseHitEntry = std::uint8_t(__fastcall*)(
    void* receiver, void* unused_edx) noexcept;
using ActionDialogMouseVirtualEntry = void(__fastcall*)(
    void* receiver, void* unused_edx, std::uint8_t selection) noexcept;
using ActionDialogMouseGetCaptureEntry = void*(__stdcall*)() noexcept;
using ActionDialogMouseSetCaptureEntry = void*(__stdcall*)(void* window) noexcept;
using ActionDialogMouseReleaseCaptureEntry = std::int32_t(__stdcall*)() noexcept;

struct ActionDialogMouseDependencies {
  ActionDialogHitWindowLongEntry get_window_long;
  ActionDialogHitParentEntry get_parent;
  ActionDialogMouseOwnerEntry find_dialog_owner;
  ActionDialogMouseHitEntry hit_test_controls;
  ActionDialogMouseVirtualEntry invoke_selection;
  ActionDialogMouseGetCaptureEntry get_capture;
  ActionDialogMouseSetCaptureEntry set_capture;
  ActionDialogMouseReleaseCaptureEntry release_capture;
};

ActionDialogMouseDependencies& action_dialog_mouse_dependencies() noexcept;
void reset_action_dialog_mouse_dependencies() noexcept;

// Native function 0x0046A77F. Resolve receiver +4 to its top-level window and
// return one only when receiver +0x2C is clear and 0x0046E7E6 finds no owner.
std::uint32_t __fastcall can_begin_action_dialog_mouse_46a77f(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046A7E8. The assembly masks the final argument to a word
// and then compares it with 0xFFFFFFFF, so the native gate is always taken.
std::uint32_t __fastcall begin_action_dialog_mouse_46a7e8(
    void* receiver, void* unused_edx, std::uint32_t argument,
    std::uint32_t parameter) noexcept;

// Native function 0x0046A852. While capture belongs to receiver +4, refresh the
// hovered control and release capture after a no-hit result.
std::uint32_t __fastcall update_action_dialog_mouse_46a852(
    void* receiver, void* unused_edx, std::uint32_t argument,
    std::uint32_t parameter) noexcept;

}  // namespace caocao::native
