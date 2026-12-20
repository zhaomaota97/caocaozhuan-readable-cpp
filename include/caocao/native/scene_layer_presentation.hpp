#pragma once

#include <cstdint>

namespace caocao::native {

using SceneSoundStopEntry = void(__fastcall*)(void* object, void* unused_edx) noexcept;
using SceneSoundPlayEntry = void(__cdecl*)(
    void* object, std::int32_t volume, std::int32_t flags) noexcept;
using SceneSurfaceStateEntry = void(__cdecl*)(
    std::uint32_t state, std::uint32_t first, std::uint32_t second) noexcept;
using SceneFrameEntry = void(__cdecl*)() noexcept;
using SceneBitmapEntry = void(__cdecl*)(
    std::int32_t x, std::int32_t y, std::uint32_t width,
    std::int32_t height, void* pixels) noexcept;

struct SceneLayerPresentationDependencies {
  SceneSoundStopEntry stop_fixed_sound;
  SceneSoundPlayEntry play_fixed_sound;
  SceneSurfaceStateEntry select_surface_state;
  SceneFrameEntry begin_frame;
  SceneBitmapEntry draw_bitmap;
  SceneFrameEntry end_frame;
  SceneBitmapEntry capture_bitmap;
};

// Native function 0x0040205E. Stop the fixed sound object, then restart it at
// volume scene[0x10] + 0x64 with restart flag one.
void __fastcall update_scene_sound_40205e(
    const void* scene,
    const SceneLayerPresentationDependencies& dependencies) noexcept;

// Native function 0x0040208B. Select surface state zero, decide whether all
// scene records move with the selected descriptor, draw or capture records in
// descending index order, apply descriptor-relative positions when moving,
// and frame the operation exactly once. The return value is the native move-all
// dword.
std::uint32_t present_scene_layer_40208b(
    void* scene, std::uint32_t layer, std::uint32_t capture_only,
    const SceneLayerPresentationDependencies& dependencies) noexcept;

// Native function 0x00402221. Capture one scene record using its translated
// top-left position, the scene dimensions and its allocated pixel pointer.
void capture_scene_record_402221(
    const void* scene, std::uint32_t index,
    const SceneLayerPresentationDependencies& dependencies) noexcept;

}  // namespace caocao::native
