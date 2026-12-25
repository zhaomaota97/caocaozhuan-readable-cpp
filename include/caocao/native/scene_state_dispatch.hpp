#pragma once

#include <cstdint>

namespace caocao::native {

using SceneModeQueryEntry = std::uint32_t(__cdecl*)() noexcept;
using ScenePreparationEntry = void(__cdecl*)() noexcept;
using SceneStateUpdateEntry = std::uint32_t(__cdecl*)() noexcept;
using SceneWindowEntry = std::uint32_t(__stdcall*)(
    std::uint32_t window, std::int32_t command) noexcept;

struct SceneStateDispatchDependencies {
  SceneModeQueryEntry query_mode;
  ScenePreparationEntry prepare_scene;
  SceneStateUpdateEntry update_scene;
  SceneWindowEntry show_window;
  std::uint32_t* scene_flags;
  std::uint32_t* window;
};

SceneStateDispatchDependencies& scene_state_dispatch_dependencies() noexcept;
void reset_scene_state_dispatch_dependencies() noexcept;

std::uint32_t __cdecl query_native_scene_state_mode() noexcept;
std::uint32_t __stdcall show_native_scene_state_window(
    std::uint32_t window, std::int32_t command) noexcept;

// When the low byte of the queried mode is two, prepare and update the scene,
// hide the native window when bit three of the low result word is set, and
// return that low word with the raw dependency EAX high word. Otherwise return
// the queried high word combined with the current low scene-flags word.
std::uint32_t __cdecl dispatch_scene_state() noexcept;

}  // namespace caocao::native
