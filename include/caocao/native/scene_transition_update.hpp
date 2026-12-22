#pragma once

#include <cstdint>

namespace caocao::native {

using SceneTransitionWordReadEntry = std::uint16_t(__cdecl*)() noexcept;
using SceneTransitionStateReadEntry = std::uint32_t(__cdecl*)() noexcept;
using SceneTransitionStatusEntry = std::uint32_t(__fastcall*)(
    void*, void*, std::uint16_t) noexcept;

struct SceneTransitionUpdateDependencies {
  SceneTransitionWordReadEntry read_sentinel_word;
  SceneTransitionStateReadEntry read_transition_state;
  SceneTransitionStatusEntry process_status;
  SceneTransitionStatusEntry set_status_and_process;
};

SceneTransitionUpdateDependencies&
scene_transition_update_dependencies() noexcept;
void reset_scene_transition_update_dependencies() noexcept;

// Native function 0x00429733. While the sentinel word is clear and the complete
// transition state is not two, mode zero advances the fixed scene status and
// mode one writes the supplied low word before advancing; any other mode is a
// no-op. The function always returns zero.
std::uint32_t __cdecl dispatch_scene_transition_update(
    std::uint16_t mode, std::uint16_t value) noexcept;

}  // namespace caocao::native
