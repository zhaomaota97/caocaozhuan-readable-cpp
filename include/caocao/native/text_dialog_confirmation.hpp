#pragma once

#include <cstdint>

namespace caocao::native {

using TextDialogConfirmationGateEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using TextDialogConfirmationSoundEntry = void (__fastcall*)(
    void* object, void* unused_edx) noexcept;
using TextDialogConfirmationHandlerEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::uint32_t value) noexcept;
using TextDialogConfirmationEndDialogEntry = std::intptr_t (__stdcall*)(
    void* window, std::intptr_t result) noexcept;

struct TextDialogConfirmationDependencies {
  TextDialogConfirmationGateEntry gate_vtable_20;
  TextDialogConfirmationSoundEntry play_click_sound;
  TextDialogConfirmationHandlerEntry confirm_mode_zero;
  TextDialogConfirmationHandlerEntry confirm_mode_nonzero;
  TextDialogConfirmationEndDialogEntry end_dialog;
};

TextDialogConfirmationDependencies&
text_dialog_confirmation_dependencies() noexcept;
void reset_text_dialog_confirmation_dependencies() noexcept;

// Native function 0x0041AC86. Require virtual slot +0x20 to accept the value,
// play the fixed click sound, and dispatch through 0x0041AD06 or 0x0041B16A
// according to whether the signed dword at object +0x26C is zero. Only a
// nonzero confirmation result ends the dialog at object +0x0C with that value.
void __fastcall confirm_text_dialog_41ac86(
    void* object, void* unused_edx, std::uint32_t value) noexcept;

}  // namespace caocao::native
