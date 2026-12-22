#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSoundStateByteEntry = std::uint8_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionSoundStateClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;

struct ActionSoundStateDependencies {
  ActionSoundStateByteEntry definition_code_409540;
  ActionSoundStateClassEntry class_45f670;
};

ActionSoundStateDependencies& action_sound_state_dependencies() noexcept;
void reset_action_sound_state_dependencies() noexcept;

// Native function 0x0041DBBC. Bind the sound definition, selected unit and its
// action class into the action-sound state object and initialize its control
// fields.
void __fastcall initialize_action_sound_state_41dbbc(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit) noexcept;

}  // namespace caocao::native
