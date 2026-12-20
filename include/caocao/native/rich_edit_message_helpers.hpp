#pragma once

#include <cstdint>

namespace caocao::native {

using RichEditForcedSoundEntry = void (__fastcall*)(
    void* sound_state, void* unused, std::int32_t sound) noexcept;
using RichEditChoiceEntry = std::uint32_t (__cdecl*)(
    const void* object, std::int32_t index) noexcept;
using RichEditSendMessageEntry = std::int32_t (__stdcall*)(
    void* window, std::uint32_t message, std::uint32_t wparam,
    std::int32_t lparam) noexcept;

struct RichEditMessageDependencies {
  RichEditForcedSoundEntry play_forced_sound;
  RichEditChoiceEntry read_choice;
  RichEditSendMessageEntry send_message;
};

RichEditMessageDependencies& rich_edit_message_dependencies() noexcept;
void reset_rich_edit_message_dependencies() noexcept;

// Native function 0x00465392. Play sound zero through the forced direct-sound
// wrapper using the fixed native sound state at 0x004B69B0.
void __cdecl update_fixed_rich_edit_bold_465392() noexcept;

// Native function 0x00465453. Map a dword choice in the array at object offset
// 0x18 through RichEdit message 0x1011 and add the native per-choice bias.
std::int32_t __fastcall rich_edit_choice_bias_465453(
    const void* object, void* unused, std::int32_t index) noexcept;

}  // namespace caocao::native
