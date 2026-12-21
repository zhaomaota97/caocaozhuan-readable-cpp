#pragma once

#include <cstdint>

namespace caocao::native {

using ActionTileSoundCodeEntry = std::uint8_t(__cdecl*)(
    const std::uint8_t* coordinates) noexcept;
using ActionTileSoundPlayEntry = void(__fastcall*)(
    void* state, std::int32_t sound, std::int32_t restart) noexcept;
using ActionPointerSoundDispatchEntry = void(__cdecl*)(
    std::uint32_t selector, std::uint32_t packed_coordinates) noexcept;

struct ActionTileSoundDependencies {
  ActionTileSoundCodeEntry action_code_at_tile;
  ActionTileSoundPlayEntry play_sound_reset;
};

struct ActionPointerSoundDependencies {
  ActionPointerSoundDispatchEntry dispatch_action_sound;
};

ActionTileSoundDependencies& action_tile_sound_dependencies() noexcept;
void reset_action_tile_sound_dependencies() noexcept;
ActionPointerSoundDependencies& action_pointer_sound_dependencies() noexcept;
void reset_action_pointer_sound_dependencies() noexcept;

// Native function 0x0043F38B. Select the direct-sound identifier for an
// action at a packed tile coordinate. Selector values are compared after a
// byte mask; the coordinate pair 0xFFFF/0xFFFF maps directly to action code
// 0x1E, otherwise 0x00435991 supplies the code. Action codes 2, 7, 9, 10 and
// 13 have dedicated sounds, and the remaining sounds depend on the selector.
void __cdecl play_action_tile_sound_43f38b(
    std::uint32_t selector, std::uint32_t packed_coordinates) noexcept;

// Native function 0x0043F4D3. Build the cursor tile pair 0xFFFF/0xFFFF and
// dispatch the supplied selector through the action-tile sound selector.
void __cdecl play_action_sound_43f4d3(std::uint32_t selector) noexcept;

}  // namespace caocao::native
