#pragma once

#include <cstdint>

namespace caocao::native {

using ActionSoundResultDispatchEntry = std::uint32_t(__fastcall*)(
    void* state, void* unused_edx, std::uint8_t sound,
    std::uint8_t unit, std::int32_t mode,
    std::int32_t configuration_restart) noexcept;
using ActionSoundResultBitsEntry = void(__fastcall*)(
    void* object, void* unused_edx, std::uint32_t bits) noexcept;

struct ActionSoundResultDependencies {
  ActionSoundResultDispatchEntry dispatch_action_sound_result_dependencies;
  ActionSoundResultBitsEntry set_bits_action_restore_unit_dependencies;
};

ActionSoundResultDependencies&
action_sound_result_dependencies() noexcept;
void reset_action_sound_result_dependencies() noexcept;

// Native function 0x0043DDA8. Dispatch the supplied sound for the object's unit
// and set record marker bit 6 when the dispatch reports success.
void __fastcall mark_action_sound_result(
    void* object, void* unused_edx, std::uint8_t sound) noexcept;

}  // namespace caocao::native
