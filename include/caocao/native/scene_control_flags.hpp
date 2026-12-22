#pragma once

#include <cstdint>

namespace caocao::native {

using SceneCommandWordEntry = std::uint32_t (__fastcall*)(
    const void*, void*, std::uint32_t) noexcept;

struct SceneControlFlagDependencies {
  SceneCommandWordEntry read_command_word;
};

SceneControlFlagDependencies& scene_control_flag_dependencies() noexcept;
void reset_scene_control_flag_dependencies() noexcept;

// Native function 0x00416FD8. Read command selector 0x4A, return five for the
// low-word sentinel 0x8000, otherwise merge its low word into byte 0x11 of the
// fixed scene-control state while preserving the high nibble. A low byte of
// 0xFF clears bit 0x10 in the preserved nibble. Successful merges return one.
std::uint32_t __cdecl update_scene_control_flags(void* command_stream) noexcept;

}  // namespace caocao::native
