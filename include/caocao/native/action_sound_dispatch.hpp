#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSoundNotifyEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit) noexcept;
using ActionSoundAttackEntry = void(__fastcall*)(
    void* state, void* unused_edx, std::int32_t mode) noexcept;
using ActionSoundStateEntry = void(__fastcall*)(
    void* state, void* unused_edx) noexcept;
using ActionSoundBindingEntry = void(__fastcall*)(
    std::uint8_t* configuration, void* unused_edx,
    std::uint32_t sound) noexcept;
using ActionSoundClassEntry = std::uint32_t(__fastcall*)(
    const void* record, void* unused_edx) noexcept;
using ActionSoundToggleEntry = void(__cdecl*)(
    std::uint32_t action_index) noexcept;

struct ActionSoundDispatchDependencies {
  ActionSoundNotifyEntry notify_action_sound_dispatch_dependencies;
  ActionSoundAttackEntry attack_action_sound_dispatch_dependencies;
  ActionSoundStateEntry movement_action_sound_dispatch_dependencies;
  ActionSoundStateEntry property;
  ActionSoundStateEntry class_change;
  ActionSoundStateEntry slot;
  ActionSoundStateEntry item;
  ActionSoundBindingEntry decrement_action_sound_dispatch_dependencies;
  ActionSoundClassEntry class_reader;
  ActionSoundToggleEntry toggle_dispatch_action_sound;
};

ActionSoundDispatchDependencies&
action_sound_dispatch_dependencies() noexcept;
void reset_action_sound_dispatch_dependencies() noexcept;

// Native function 0x0041DC43. Initialize the state object, dispatch the action
// family selected by byte one, then conditionally decrement the configuration
// binding and refresh both bound unit action classes.
std::uint32_t __fastcall dispatch_action_sound(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t mode,
    std::int32_t configuration_restart) noexcept;

}  // namespace caocao::native
