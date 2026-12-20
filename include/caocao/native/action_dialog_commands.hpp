#pragma once

#include <cstdint>

namespace caocao::native {

using ActionDialogCommandLookupEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;
using ActionDialogCommandDrawEntry = void (__cdecl*)(
    void* window, std::uint32_t action_index, std::uint8_t first,
    std::uint8_t second) noexcept;
using ActionDialogCommandSoundEntry = void (__cdecl*)() noexcept;
using ActionDialogCommandAvailabilityEntry = std::uint32_t (__fastcall*)(
    void* object, void* unused_edx, std::int32_t action_index) noexcept;

struct ActionDialogCommandDependencies {
  ActionDialogCommandLookupEntry lookup_identity;
  ActionDialogCommandDrawEntry draw_action_image;
  ActionDialogCommandSoundEntry play_click_sound;
  ActionDialogCommandAvailabilityEntry availability;
};

ActionDialogCommandDependencies& action_dialog_command_dependencies() noexcept;
void reset_action_dialog_command_dependencies() noexcept;

// Native function 0x00467721. For a nonnegative action index, draw the image
// selected by bytes zero, two and three of the queried action record.
void __fastcall draw_action_dialog_image_467721(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x00467EF5. For a nonnegative action index, play the click
// sound, query the action record and close the dialog at +0x0C with the first
// record byte as its result.
void __fastcall close_action_dialog_by_identity_467ef5(
    void* object, void*, std::int32_t action_index) noexcept;

// Native function 0x00466340. For a nonnegative action index, require vtable
// method +0x20 to return nonzero, then play the click sound, query the action
// record and pass that complete 32-bit value to EndDialog.
void __fastcall close_available_action_dialog_466340(
    void* object, void*, std::int32_t action_index) noexcept;

}  // namespace caocao::native
