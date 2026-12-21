#pragma once

#include <cstdint>

namespace caocao::native {

using DialogControlDeadlineEntry = void (__cdecl*)(std::uint32_t amount) noexcept;
using DialogControlWaitEntry = void (__cdecl*)() noexcept;
using DialogControlSoundEntry = void (__cdecl*)(
    std::int32_t sound, std::int32_t restart) noexcept;
using DialogControlEndDialogEntry = int (__stdcall*)(
    void* window, std::int32_t result) noexcept;
using DialogControlFinalizeEntry = std::uint32_t (__cdecl*)(
    void* object, std::uint32_t message, std::uint32_t wparam,
    std::uint32_t lparam) noexcept;

struct DialogControlDependencies {
  DialogControlDeadlineEntry set_deadline;
  DialogControlWaitEntry wait_for_deadline;
  DialogControlSoundEntry play_sound;
  DialogControlEndDialogEntry end_dialog;
  DialogControlFinalizeEntry finalize_message;
};

DialogControlDependencies& dialog_control_dependencies() noexcept;
void reset_dialog_control_dependencies() noexcept;

// Native function 0x0046DB13. On WM_COMMAND with low wparam word one, invoke
// virtual slot +0x28 and discard its result, then always invoke 0x004758A0
// with the complete message arguments and discard its result as well.
void __fastcall handle_secondary_dialog_message_46db13(
    void* receiver, void* unused_edx, std::uint32_t message,
    std::uint32_t wparam, std::uint32_t lparam) noexcept;

// Native function 0x0046DD05. Set a two-tick deadline, pump until it expires,
// select sound ten for mode zero or sound nine otherwise, then end the dialog
// at receiver +0x04 with result one.
void __fastcall close_secondary_dialog_46dd05(
    void* receiver, void* unused_edx) noexcept;

// Native function 0x0046E32E. In zero mode run the two-tick wait and sound-ten
// reset sequence, then always end the receiver dialog with the quantity byte at
// receiver +0x40 and discard the EndDialog result.
void __fastcall confirm_quantity_dialog_46e32e(
    void* receiver, void* unused_edx) noexcept;

}  // namespace caocao::native
