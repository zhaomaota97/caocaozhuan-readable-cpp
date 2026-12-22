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
  ActionSoundNotifyEntry notify_41dbbc;
  ActionSoundAttackEntry attack_41ccdf;
  ActionSoundStateEntry movement_41ce3d;
  ActionSoundStateEntry property_41cf61;
  ActionSoundStateEntry class_change_41d080;
  ActionSoundStateEntry slot_41d3d9;
  ActionSoundStateEntry item_41d4db;
  ActionSoundBindingEntry decrement_40d955;
  ActionSoundClassEntry class_45f670;
  ActionSoundToggleEntry toggle_479a01;
};

ActionSoundDispatchDependencies&
action_sound_dispatch_dependencies() noexcept;
void reset_action_sound_dispatch_dependencies() noexcept;

// Native function 0x0041DC43. Initialize the state object, dispatch the action
// family selected by byte one, then conditionally decrement the configuration
// binding and refresh both bound unit action classes.
std::uint32_t __fastcall dispatch_action_sound_41dc43(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t mode,
    std::int32_t configuration_restart) noexcept;

}  // namespace caocao::native
